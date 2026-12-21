"""Build the Russian variant from a locally supplied GOG 2.28 resource. No game data is shipped."""
import hashlib
from pathlib import Path

RESOURCE_SHA256 = "7c42f8993902a06842ce4b5b5c6f7dd1c064e7b91620dc4a519ef284bd54ac02"


def resource(path: Path) -> bytes:
    if path.stat().st_size != 2592750:
        raise RuntimeError("Expected the Russian Sacred Gold 2.28 global.res")
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != RESOURCE_SHA256:
        raise RuntimeError("Unsupported Russian global.res (expected GOG 2.28)")
    return data


def conversion(pc: str, wide: bool) -> str:
    """Only the nine default-code-page string calls. Other arguments fall through to the normal API."""
    source = "rd16(src + 2*i)" if wide else "rd8(src + i)"
    write = "wr8(dst + i, ru_encode(rd16(src + 2*i)))" if wide else "wr16(dst + 2*i, ru_decode[rd8(src + i)])"
    extra = " && !rd32(r4_+24) && !rd32(r4_+28)" if wide else ""
    ret = f"{int(pc, 16) + 6:08x}"
    return f"""
{{
    const uint32_t src = rd32(r4_+8), dst = rd32(r4_+16), cap = rd32(r4_+20);
    uint32_t n = rd32(r4_+12);
    if (src && n && !rd32(r4_) && !rd32(r4_+4){extra}) {{
        if (n == 0xffffffffu) {{
            n = 0;
            while (n < 1048576u) {{
                const uint32_t i = n++;
                if (!{source}) break;
            }}
        }}
        if (n < 1048576u && (!cap || (dst && cap >= n))) {{
            if (cap) for (uint32_t i = 0; i < n; ++i) {write};
            r0_ = n;
            r4_ += {32 if wide else 24};
            c->eip = 0x{ret};
            goto L_{ret};
        }}
    }}
}}
"""


def apply(generated: Path, data: bytes) -> None:
    # Validate fixed call sites against the supported translation before altering any generated source.
    files = {i: generated / "sacred" / f"sacred_{i:04d}.c" for i in (827, 853, 1008, 1707, 1711)}
    code = {i: path.read_text() for i, path in files.items()}
    decoded = [ord(bytes([i]).decode("cp1251", "replace")) for i in range(256)]
    table = ",".join(map(str, decoded))
    cases = "".join(f"case {c}: return {i};" for i, c in enumerate(decoded)
                    if c >= 128 and c != 0xfffd and not 0x410 <= c <= 0x44f)
    helper = f"""static const unsigned short ru_decode[256] = {{{table}}};
static unsigned char ru_encode(unsigned short ch) {{
    if (ch < 128) return ch;
    if (ch >= 0x410 && ch <= 0x44f) return 192 + ch - 0x410;
    switch (ch) {{ {cases} default: return '?'; }}
}}
"""
    sites = ("005e62dd", "005e63f5", "005f9ae5", "0065858c", "006585c0", "006586fe", "0065872a",
             "00810e9e", "00810ed9")
    for pc in sites:
        wide = pc not in ("006586fe", "0065872a")
        needle = "{   /* " + pc + " CALL dword ptr [0xa23fa" + ("8" if wide else "4") + "] */"
        matches = [i for i, text in code.items() if needle in text]
        if len(matches) != 1 or code[matches[0]].count(needle) != 1:
            raise RuntimeError(f"Unexpected translation at Russian conversion site {pc}")
        i = matches[0]
        code[i] = code[i].replace(needle, conversion(pc, wide) + needle)

    # The English executable loads an embedded resource. Replace only the matching, larger allocation.
    label = "L_0080e73e: ;"
    if code[1707].count(label) != 1:
        raise RuntimeError("Unsupported translation of the global resource loader")
    literal = "".join('"' + "".join(f"\\x{b:02x}" for b in data[j:j+128]) + '"\n' for j in range(0, len(data), 128))
    header = f"static const unsigned char ru_table[{len(data)}] =\n{literal};\n"
    patch = """
{
    const uint32_t obj = 0x0182ed50u;
    if (r0_ && rd32(obj) == r0_ && rd32(obj+4) == 2760574u) {
        for (uint32_t j = 0; j < sizeof(ru_table); ++j) wr8(r0_+j, ru_table[j]);
        wr32(obj+4, (uint32_t)sizeof(ru_table));
    }
}
"""
    code[1707] = header + code[1707].replace(label, label + patch)
    for i, path in files.items():
        path.write_text(("" if i == 1707 else helper) + code[i])
