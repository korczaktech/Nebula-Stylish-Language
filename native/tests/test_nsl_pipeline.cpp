#include "nsl_native_engines.h"

#include <cassert>
#include <cstdint>
#include <fstream>
#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

static std::vector<std::string> split(const std::string &value, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream stream(value);
    std::string field;
    while (std::getline(stream, field, delimiter)) fields.push_back(field);
    return fields;
}

static double parse_dimension(std::string value) {
    if (value.size() >= 2 && value.substr(value.size() - 2) == "dp") value.resize(value.size() - 2);
    return std::stod(value);
}

static uint32_t parse_argb(const std::string &hex) {
    const uint32_t rgb = static_cast<uint32_t>(std::stoul(hex.substr(1), nullptr, 16));
    return 0xff000000u | rgb;
}

int main(int argc, char **argv) {
    const char *fixture_path = argc > 1 ? argv[1] : "tests/fixtures/app.nslir.v2";
    std::ifstream input(fixture_path);
    assert(input.good());

    uint32_t element_id = 0;
    std::string element_type;
    uint32_t background = 0;
    double button_width = 0.0;
    double button_height = 0.0;
    std::string line;
    while (std::getline(input, line)) {
        const auto fields = split(line, '|');
        if (fields.empty()) continue;
        if (fields[0] == "N" && fields.size() >= 4) {
            element_id = static_cast<uint32_t>(std::stoul(fields[2]));
            element_type = fields[3];
        } else if (fields[0] == "P" && fields.size() >= 5 && fields[2] == "fundo") {
            background = parse_argb(fields[4]);
        } else if (fields[0] == "P" && fields.size() >= 5 && fields[2] == "largura") {
            button_width = parse_dimension(fields[4]);
        } else if (fields[0] == "P" && fields.size() >= 5 && fields[2] == "altura") {
            button_height = parse_dimension(fields[4]);
        }
    }
    assert(element_id == 42);
    assert(element_type == "botao");
    assert(background == 0xff3157d5u);
    assert(button_width == 120.0 && button_height == 48.0);

    NslTaffyNode nodes[] = {
        { 1, -1, 0, 0, 800.0f, 600.0f, 0.0f },
        { element_id, 0, 0, 0, button_width, button_height, 0.0 }
    };
    NslTaffyLayout layouts[2]{};
    assert(nsl_taffy_compute(nodes, 2, 800.0f, 600.0f, layouts, 2) == 0);
    assert(layouts[1].width == button_width && layouts[1].height == button_height);

    NslGlyph glyphs[128]{};
    size_t glyph_count = 0;
    assert(nsl_harfbuzz_shape(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "Botao NSL",
        16.0f,
        glyphs,
        128,
        &glyph_count
    ) == 0);
    assert(glyph_count > 0);

    constexpr uint32_t text_width = 220;
    constexpr uint32_t text_height = 64;
    std::vector<uint32_t> cpu_text_pixels(text_width * text_height, 0);
    assert(nsl_skia_render_glyphs(
        text_width, text_height, 0xffffffffu,
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        18.0, 4.0, 32.0, glyphs, glyph_count,
        cpu_text_pixels.data(), cpu_text_pixels.size()
    ) == 0);
    assert(std::any_of(cpu_text_pixels.begin(), cpu_text_pixels.end(), [](uint32_t p) { return p != 0; }));

    std::vector<uint32_t> gpu_text_pixels(text_width * text_height, 0);
    assert(nsl_skia_gpu_render_glyphs(
        text_width, text_height, 0xffffffffu,
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        18.0, 4.0, 32.0, glyphs, glyph_count,
        gpu_text_pixels.data(), gpu_text_pixels.size()
    ) == 0);
    assert(std::any_of(gpu_text_pixels.begin(), gpu_text_pixels.end(), [](uint32_t p) { return p != 0; }));

    constexpr uint32_t width = 800;
    constexpr uint32_t height = 600;
    std::vector<uint32_t> cpu_pixels(width * height, 0);
    assert(nsl_skia_render_rect(
        width, height, background,
        layouts[1].x, layouts[1].y, layouts[1].width, layouts[1].height,
        cpu_pixels.data(), cpu_pixels.size()
    ) == 0);
    const size_t sample = static_cast<size_t>(10) * width + 10;
    assert(cpu_pixels[sample] == background);

    std::vector<uint32_t> gpu_pixels(width * height, 0);
    assert(nsl_skia_gpu_render_rect(
        width, height, background,
        layouts[1].x, layouts[1].y, layouts[1].width, layouts[1].height,
        gpu_pixels.data(), gpu_pixels.size()
    ) == 0);
    assert(gpu_pixels[sample] == background);

    std::puts("NSL_NATIVE_PIPELINE_OK: Style-IR v2 -> Taffy -> HarfBuzz -> Skia CPU/GPU");
    return 0;
}
