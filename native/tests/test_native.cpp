#include "nsl_native_engines.h"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>

int main() {
    NslTaffyNode nodes[] = {
        { 1, -1, 0, 0, 200.0f, 100.0f, 10.0f },
        { 2, 0, 0, 0, 50.0f, 20.0f, 0.0f },
        { 3, 0, 0, 0, 50.0f, 20.0f, 0.0f }
    };
    NslTaffyLayout layouts[3]{};
    const int32_t layout_status = nsl_taffy_compute(nodes, 3, 200.0f, 100.0f, layouts, 3);
    assert(layout_status == 0);
    assert(layouts[0].width == 200.0f && layouts[0].height == 100.0f);
    assert(layouts[2].x >= layouts[1].x + layouts[1].width);

    NslGlyph glyphs[128]{};
    size_t glyph_count = 0;
    const int32_t shape_status = nsl_harfbuzz_shape(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "office — ação",
        18.0f,
        glyphs,
        128,
        &glyph_count
    );
    assert(shape_status == 0 && glyph_count > 0);
    assert(glyphs[0].glyph_id != 0);

    constexpr uint32_t width = 32;
    constexpr uint32_t height = 24;
    std::vector<uint32_t> cpu_pixels(width * height, 0);
    const int32_t cpu_status = nsl_skia_render_rect(
        width, height, 0xffff0000u, 4, 3, 12, 10,
        cpu_pixels.data(), cpu_pixels.size()
    );
    assert(cpu_status == 0);
    assert(cpu_pixels[6 * width + 8] == 0xffff0000u);
    assert(cpu_pixels[0] == 0x00000000u);

    std::vector<uint32_t> gpu_pixels(width * height, 0);
    const int32_t gpu_status = nsl_skia_gpu_render_rect(
        width, height, 0xff00ff00u, 4, 3, 12, 10,
        gpu_pixels.data(), gpu_pixels.size()
    );
    assert(gpu_status == 0);
    assert(gpu_pixels[6 * width + 8] == 0xff00ff00u);
    assert(gpu_pixels[0] == 0x00000000u);

    std::puts("NSL_NATIVE_ENGINES_OK: Taffy + HarfBuzz + Skia CPU/GPU");
    return 0;
}
