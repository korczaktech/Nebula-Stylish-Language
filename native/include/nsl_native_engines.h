#ifndef NSL_NATIVE_ENGINES_H
#define NSL_NATIVE_ENGINES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NslTaffyNode {
    uint32_t id;
    int32_t parent_index;
    uint32_t display;       /* 0 = flex, 1 = grid */
    uint32_t direction;     /* 0 = row, 1 = column */
    float width;            /* negative = auto */
    float height;           /* negative = auto */
    float gap;
} NslTaffyNode;

typedef struct NslTaffyLayout {
    uint32_t id;
    float x;
    float y;
    float width;
    float height;
} NslTaffyLayout;

typedef struct NslGlyph {
    uint32_t glyph_id;
    uint32_t cluster;
    int32_t x_advance;
    int32_t y_advance;
    int32_t x_offset;
    int32_t y_offset;
} NslGlyph;

int32_t nsl_taffy_compute(
    const NslTaffyNode *nodes,
    size_t node_count,
    float available_width,
    float available_height,
    NslTaffyLayout *layouts,
    size_t layout_capacity
);

int32_t nsl_harfbuzz_shape(
    const char *font_path,
    const char *utf8_text,
    float pixel_size,
    NslGlyph *glyphs,
    size_t glyph_capacity,
    size_t *glyph_count
);

int32_t nsl_skia_render_rect(
    uint32_t width,
    uint32_t height,
    uint32_t argb,
    float left,
    float top,
    float rect_width,
    float rect_height,
    uint32_t *pixels,
    size_t pixel_capacity
);

int32_t nsl_skia_gpu_render_rect(
    uint32_t width,
    uint32_t height,
    uint32_t argb,
    float left,
    float top,
    float rect_width,
    float rect_height,
    uint32_t *pixels,
    size_t pixel_capacity
);

#ifdef __cplusplus
}
#endif

#endif
