#include "platform/draw_run.h"
#include <cstdlib>
#include <cstdio>

int main() {
    using namespace sacred;
    DrawBatch batch;
    DrawItem quad;
    quad.primitive = 5;
    quad.vertex_count = 4;
    quad.transformed = true;
    batch.items.assign(300, quad);
    for (size_t i = 0; i < batch.items.size(); ++i) {
        batch.items[i].first_vertex = uint32_t(i * 4);
    }
    auto fit = [](const DrawItem&) { return true; };
    auto expect = [](size_t got, size_t want) {
        if (got != want) {
            std::fprintf(stderr, "expected %zu, got %zu\n", want, got);
            std::exit(1);
        }
    };
    expect(draw_run(batch, 0, fit), 128);
    expect(draw_run(batch, 256, fit), 44);
    expect(draw_run(batch, 299, fit), 1);
    expect(draw_run(batch, 0, [](const DrawItem& b) { return b.first_vertex < 12; }), 3);
    auto barrier = [&](auto change) {
        auto old = batch.items[3];
        change(batch.items[3]);
        expect(draw_run(batch, 0, fit), 3);
        expect(draw_run(batch, 3, fit), 1);
        batch.items[3] = old;
    };
    barrier([](DrawItem& b) { b.skin_mesh = 1; });
    barrier([](DrawItem& b) { b.skin_bones = 1; });
    barrier([](DrawItem& b) { b.mesh = 1; });
    barrier([](DrawItem& b) { b.target = 1; });
    barrier([](DrawItem& b) { b.primitive = 4; });
    barrier([](DrawItem& b) { b.state = 1; });
    barrier([](DrawItem& b) { b.diffuse = true; });
    barrier([](DrawItem& b) { b.specular = true; });
    barrier([](DrawItem& b) { b.transformed = false; });
    barrier([](DrawItem& b) { b.textures[0] = 4; });
    barrier([](DrawItem& b) { b.textures[1] = 4; });
    barrier([](DrawItem& b) { b.index_count = 6; });
    barrier([](DrawItem& b) { b.vertex_count = 0; });
    for (auto& b : batch.items) {
        b.index_count = 6;
        b.first_index = b.first_vertex / 4 * 6;
    }
    expect(draw_run(batch, 0, fit), 128);
    expect(draw_run(batch, 256, fit), 44);
    std::puts("draw_run: PASS");
}
