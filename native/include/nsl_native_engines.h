#ifndef NSL_NATIVE_ENGINES_H
#define NSL_NATIVE_ENGINES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NslNebulaList {
    void *dados;
    size_t tamanho;
    size_t tamanho_elemento;
    size_t capacidade;
} NslNebulaList;

typedef struct NslTaffyNode {
    uint64_t id;
    int64_t parent_index;
    uint64_t display;
    uint64_t direction;
    double width;           /* negative = auto */
    double height;          /* negative = auto */
    double gap;
} NslTaffyNode;

typedef struct NslTaffyLayout {
    uint64_t id;
    double x;
    double y;
    double width;
    double height;
} NslTaffyLayout;

typedef struct NslGlyph {
    uint64_t glyph_id;
    uint64_t cluster;
    int64_t x_advance;
    int64_t y_advance;
    int64_t x_offset;
    int64_t y_offset;
} NslGlyph;

int32_t nsl_taffy_compute(
    const NslTaffyNode *nodes,
    size_t node_count,
    double available_width,
    double available_height,
    NslTaffyLayout *layouts,
    size_t layout_capacity
);

int32_t nsl_harfbuzz_shape(
    const char *font_path,
    const char *utf8_text,
    double pixel_size,
    NslGlyph *glyphs,
    size_t glyph_capacity,
    size_t *glyph_count
);

int32_t nsl_skia_render_rect(
    uint32_t width,
    uint32_t height,
    uint32_t argb,
    double left,
    double top,
    double rect_width,
    double rect_height,
    uint32_t *pixels,
    size_t pixel_capacity
);

int32_t nsl_skia_gpu_render_rect(
    uint32_t width,
    uint32_t height,
    uint32_t argb,
    double left,
    double top,
    double rect_width,
    double rect_height,
    uint32_t *pixels,
    size_t pixel_capacity
);

int32_t nsl_skia_render_glyphs(
    uint32_t width, uint32_t height, uint32_t argb,
    const char *font_path, double pixel_size,
    double origin_x, double origin_y,
    const NslGlyph *glyphs, size_t glyph_count,
    uint32_t *pixels, size_t pixel_capacity
);

int32_t nsl_skia_gpu_render_glyphs(
    uint32_t width, uint32_t height, uint32_t argb,
    const char *font_path, double pixel_size,
    double origin_x, double origin_y,
    const NslGlyph *glyphs, size_t glyph_count,
    uint32_t *pixels, size_t pixel_capacity
);

/* ABI adaptors used by Nebula's lista<T> (NebulaLista). */
int64_t nebula_nsl_taffy_compute(NslNebulaList nodes, double width, double height, NslNebulaList layouts);
int64_t nebula_nsl_harfbuzz_shape(NslNebulaList glyphs, const char *font_path, const char *utf8_text, double pixel_size);
int64_t nebula_nsl_skia_render_rect(NslNebulaList pixels, uint64_t width, uint64_t height, uint64_t argb, double left, double top, double rect_width, double rect_height);
int64_t nebula_nsl_skia_gpu_render_rect(NslNebulaList pixels, uint64_t width, uint64_t height, uint64_t argb, double left, double top, double rect_width, double rect_height);
int64_t nebula_nsl_skia_render_glyphs(NslNebulaList pixels, NslNebulaList glyphs, uint64_t width, uint64_t height, uint64_t argb, const char *font_path, double pixel_size, double origin_x, double origin_y);
int64_t nebula_nsl_skia_gpu_render_glyphs(NslNebulaList pixels, NslNebulaList glyphs, uint64_t width, uint64_t height, uint64_t argb, const char *font_path, double pixel_size, double origin_x, double origin_y);

#ifdef __cplusplus
}
#endif

#endif
