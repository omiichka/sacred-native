#pragma once
#include "renderer.h"
#include <cstddef>

namespace sacred {
// Multi-draw preserves primitive boundaries and blending order. Only consume
// neighbours that would reuse exactly the same uniforms and texture bindings.
template <class CheckFit>
size_t draw_run(const DrawBatch& batch, size_t first, CheckFit same_fit) {
    const auto& a = batch.items[first];
    if (a.mesh || a.skin_mesh || a.skin_bones || !a.vertex_count) {
        return 1;
    }
    size_t count = 1;
    while (count < 128 && first + count < batch.items.size()) {
        const auto& b = batch.items[first + count];
        if (b.mesh || b.skin_mesh || b.skin_bones || !b.vertex_count || a.state != b.state ||
            a.target != b.target || a.textures != b.textures || a.primitive != b.primitive ||
            a.transformed != b.transformed || a.diffuse != b.diffuse || a.specular != b.specular ||
            bool(a.index_count) != bool(b.index_count) || !same_fit(b)) {
            break;
        }
        ++count;
    }
    return count;
}
}
