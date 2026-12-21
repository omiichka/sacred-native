#include "../../platform/slot_hotkeys.h"
#include <cstdio>

int main() {
    sacred::SlotHotkeys slots;
    int failures = 0;
    auto check = [&](bool ok, const char* message) {
        if (!ok) {
            std::fprintf(stderr, "FAIL: %s\n", message);
            ++failures;
        }
    };
    for (bool world : {false, true}) {
        for (int i = 0; i < 10; ++i) {
            const char key = "1234567890"[i], mapped = world ? "6789012345"[i] : key;
            for (int repeat = 0; repeat < 2; ++repeat) {
                check(slots.key(key, true, world) == mapped, "press or repeat");
                std::string text(1, key);
                slots.text(text, world);
                check(text[0] == mapped, "matching text");
            }
            check(slots.key(key, false, !world) == mapped, "release after a context change");
        }
    }
    check(slots.key(97, true, true) == 97, "numeric keypad");
    std::string digit = "1";
    slots.text(digit, true);
    check(digit == "1", "numeric keypad text");
    slots.key('1', true, true);
    slots.text(digit, false);
    check(digit == "1", "typing after chat opens");
    slots.key('2', true, true);
    std::string paste = "23";
    slots.text(paste, true);
    check(paste == "23", "paste");
    slots.reset();
    check(slots.key('1', true, false) == '1', "focus loss clears held keys");
    return failures != 0;
}
