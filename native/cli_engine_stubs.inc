/*
 * Stubs exclusivos da CLI do compilador NSL.
 * O compilador produz Style-IR e não executa os motores gráficos.
 * O runtime visual NML/NSL liga os adaptadores reais de Taffy, HarfBuzz e Skia.
 * Retornar erro explícito impede que a CLI simule renderização se uma API for
 * chamada acidentalmente.
 */
int64_t nebula_nsl_taffy_compute(NebulaLista nodes, double width, double height, NebulaLista layouts) {
    (void)nodes; (void)width; (void)height; (void)layouts; return -127;
}
int64_t nebula_nsl_harfbuzz_shape(NebulaLista glyphs, const char *font_path, const char *utf8_text, double pixel_size) {
    (void)glyphs; (void)font_path; (void)utf8_text; (void)pixel_size; return -127;
}
int64_t nebula_nsl_skia_render_rect(NebulaLista pixels, uint64_t width, uint64_t height, uint64_t argb,
                                    double left, double top, double rect_width, double rect_height) {
    (void)pixels; (void)width; (void)height; (void)argb; (void)left; (void)top; (void)rect_width; (void)rect_height; return -127;
}
int64_t nebula_nsl_skia_gpu_render_rect(NebulaLista pixels, uint64_t width, uint64_t height, uint64_t argb,
                                        double left, double top, double rect_width, double rect_height) {
    (void)pixels; (void)width; (void)height; (void)argb; (void)left; (void)top; (void)rect_width; (void)rect_height; return -127;
}
int64_t nebula_nsl_skia_render_glyphs(NebulaLista pixels, NebulaLista glyphs, uint64_t width, uint64_t height,
                                      uint64_t argb, const char *font_path, double pixel_size, double origin_x, double origin_y) {
    (void)pixels; (void)glyphs; (void)width; (void)height; (void)argb; (void)font_path;
    (void)pixel_size; (void)origin_x; (void)origin_y; return -127;
}
int64_t nebula_nsl_skia_gpu_render_glyphs(NebulaLista pixels, NebulaLista glyphs, uint64_t width, uint64_t height,
                                          uint64_t argb, const char *font_path, double pixel_size, double origin_x, double origin_y) {
    (void)pixels; (void)glyphs; (void)width; (void)height; (void)argb; (void)font_path;
    (void)pixel_size; (void)origin_x; (void)origin_y; return -127;
}
