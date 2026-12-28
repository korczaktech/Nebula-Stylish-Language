#include "nsl_native_engines.h"

#include <algorithm>
#include <cmath>
#include <dlfcn.h>
#include <cstring>
#include <vector>

#include <hb.h>
#include <hb-ot.h>

#include "core/SkCanvas.h"
#include "core/SkColor.h"
#include "core/SkImageInfo.h"
#include "core/SkFont.h"
#include "core/SkFontMgr.h"
#include "core/SkTextBlob.h"
#include "core/SkTypeface.h"
#include "ports/SkFontMgr_fontconfig.h"
#include "ports/SkFontScanner_FreeType.h"
#include "core/SkPaint.h"
#include "core/SkSurface.h"
#include "gpu/ganesh/GrDirectContext.h"
#include "gpu/ganesh/gl/GrGLDirectContext.h"
#include "gpu/ganesh/gl/GrGLInterface.h"
#include "gpu/ganesh/gl/GrGLAssembleInterface.h"
#include "gpu/ganesh/SkSurfaceGanesh.h"

#define EGL_EGLEXT_PROTOTYPES 1
#include <EGL/egl.h>
#include <EGL/eglext.h>

static GrGLFuncPtr nsl_egl_get_proc(void *, const char name[]) {
    auto proc = eglGetProcAddress(name);
    if (proc) return reinterpret_cast<GrGLFuncPtr>(proc);
    return reinterpret_cast<GrGLFuncPtr>(dlsym(RTLD_DEFAULT, name));
}

static SkColor to_sk_color(uint32_t argb) {
    return SkColorSetARGB(
        static_cast<U8CPU>((argb >> 24) & 0xff),
        static_cast<U8CPU>((argb >> 16) & 0xff),
        static_cast<U8CPU>((argb >> 8) & 0xff),
        static_cast<U8CPU>(argb & 0xff)
    );
}

extern "C" int32_t nsl_harfbuzz_shape(
    const char *font_path,
    const char *utf8_text,
    double pixel_size,
    NslGlyph *glyphs,
    size_t glyph_capacity,
    size_t *glyph_count
) {
    if (!font_path || !utf8_text || !glyph_count || !std::isfinite(pixel_size) || pixel_size <= 0.0f) {
        return -1;
    }
    *glyph_count = 0;
    hb_blob_t *blob = hb_blob_create_from_file_or_fail(font_path);
    if (!blob || hb_blob_get_length(blob) == 0) {
        if (blob) hb_blob_destroy(blob);
        return -2;
    }
    hb_face_t *face = hb_face_create(blob, 0);
    hb_font_t *font = hb_font_create(face);
    if (!face || !font) {
        if (font) hb_font_destroy(font);
        if (face) hb_face_destroy(face);
        hb_blob_destroy(blob);
        return -3;
    }
    hb_ot_font_set_funcs(font);
    const int scale = static_cast<int>(std::lround(pixel_size * 64.0));
    hb_font_set_scale(font, scale, scale);
    hb_buffer_t *buffer = hb_buffer_create();
    if (!buffer || !hb_buffer_allocation_successful(buffer)) {
        if (buffer) hb_buffer_destroy(buffer);
        hb_font_destroy(font);
        hb_face_destroy(face);
        hb_blob_destroy(blob);
        return -4;
    }
    hb_buffer_add_utf8(buffer, utf8_text, -1, 0, -1);
    hb_buffer_guess_segment_properties(buffer);
    hb_shape(font, buffer, nullptr, 0);
    unsigned int count = 0;
    hb_glyph_info_t *infos = hb_buffer_get_glyph_infos(buffer, &count);
    hb_glyph_position_t *positions = hb_buffer_get_glyph_positions(buffer, &count);
    *glyph_count = count;
    int32_t result = 0;
    if (count > glyph_capacity || (count > 0 && !glyphs)) {
        result = -5;
    } else {
        for (unsigned int i = 0; i < count; ++i) {
            glyphs[i] = NslGlyph{
                infos[i].codepoint,
                infos[i].cluster,
                positions[i].x_advance,
                positions[i].y_advance,
                positions[i].x_offset,
                positions[i].y_offset
            };
        }
    }
    hb_buffer_destroy(buffer);
    hb_font_destroy(font);
    hb_face_destroy(face);
    hb_blob_destroy(blob);
    return result;
}

extern "C" int32_t nsl_skia_render_rect(
    uint32_t width,
    uint32_t height,
    uint32_t argb,
    double left,
    double top,
    double rect_width,
    double rect_height,
    uint32_t *pixels,
    size_t pixel_capacity
) {
    if (width == 0 || height == 0 || !pixels ||
        pixel_capacity < static_cast<size_t>(width) * height ||
        !std::isfinite(left) || !std::isfinite(top) ||
        !std::isfinite(rect_width) || !std::isfinite(rect_height)) {
        return -1;
    }
    const SkImageInfo info = SkImageInfo::MakeN32Premul(
        static_cast<int>(width), static_cast<int>(height)
    );
    sk_sp<SkSurface> surface = SkSurfaces::Raster(info);
    if (!surface) return -2;
    SkCanvas *canvas = surface->getCanvas();
    canvas->clear(SK_ColorTRANSPARENT);
    SkPaint paint;
    paint.setAntiAlias(true);
    paint.setColor(to_sk_color(argb));
    canvas->drawRect(SkRect::MakeXYWH(static_cast<SkScalar>(left), static_cast<SkScalar>(top), static_cast<SkScalar>(rect_width), static_cast<SkScalar>(rect_height)), paint);
    if (!surface->readPixels(info, pixels, info.minRowBytes(), 0, 0)) return -3;
    return 0;
}

extern "C" int32_t nsl_skia_gpu_render_rect(
    uint32_t width,
    uint32_t height,
    uint32_t argb,
    double left,
    double top,
    double rect_width,
    double rect_height,
    uint32_t *pixels,
    size_t pixel_capacity
) {
    if (width == 0 || height == 0 || !pixels ||
        pixel_capacity < static_cast<size_t>(width) * height) {
        return -1;
    }
    EGLDisplay display = eglGetPlatformDisplay(
        EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr
    );
    if (display == EGL_NO_DISPLAY) display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) return -2;
    EGLint major = 0, minor = 0;
    if (eglInitialize(display, &major, &minor) != EGL_TRUE) return -3;
    if (eglBindAPI(EGL_OPENGL_API) != EGL_TRUE) {
        eglTerminate(display);
        return -4;
    }
    const EGLint config_attributes[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_NONE
    };
    EGLConfig config = nullptr;
    EGLint config_count = 0;
    if (eglChooseConfig(display, config_attributes, &config, 1, &config_count) != EGL_TRUE || config_count == 0) {
        eglTerminate(display);
        return -5;
    }
    const EGLint context_attributes[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3,
        EGL_CONTEXT_MINOR_VERSION, 3,
        EGL_NONE
    };
    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, context_attributes);
    if (context == EGL_NO_CONTEXT) {
        const EGLint fallback_attributes[] = { EGL_NONE };
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, fallback_attributes);
    }
    if (context == EGL_NO_CONTEXT) {
        eglTerminate(display);
        return -6;
    }
    const EGLint surface_attributes[] = {
        EGL_WIDTH, static_cast<EGLint>(width),
        EGL_HEIGHT, static_cast<EGLint>(height),
        EGL_NONE
    };
    EGLSurface egl_surface = eglCreatePbufferSurface(display, config, surface_attributes);
    if (egl_surface == EGL_NO_SURFACE ||
        eglMakeCurrent(display, egl_surface, egl_surface, context) != EGL_TRUE) {
        if (egl_surface != EGL_NO_SURFACE) eglDestroySurface(display, egl_surface);
        eglDestroyContext(display, context);
        eglTerminate(display);
        return -7;
    }

    int32_t result = 0;
    {
        sk_sp<GrDirectContext> gr_context = GrDirectContexts::MakeGL(GrGLMakeAssembledInterface(nullptr, nsl_egl_get_proc));
        if (!gr_context) {
            result = -8;
        } else {
            const SkImageInfo info = SkImageInfo::MakeN32Premul(
                static_cast<int>(width), static_cast<int>(height)
            );
            sk_sp<SkSurface> surface = SkSurfaces::RenderTarget(
                gr_context.get(), skgpu::Budgeted::kNo, info
            );
            if (!surface) {
                result = -9;
            } else {
                SkCanvas *canvas = surface->getCanvas();
                canvas->clear(SK_ColorTRANSPARENT);
                SkPaint paint;
                paint.setAntiAlias(true);
                paint.setColor(to_sk_color(argb));
                canvas->drawRect(SkRect::MakeXYWH(left, top, rect_width, rect_height), paint);
                gr_context->flushAndSubmit(surface.get());
                if (!surface->readPixels(info, pixels, info.minRowBytes(), 0, 0)) result = -10;
            }
            gr_context->releaseResourcesAndAbandonContext();
        }
    }

    eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroySurface(display, egl_surface);
    eglDestroyContext(display, context);
    eglTerminate(display);
    eglReleaseThread();
    return result;
}


extern "C" int64_t nebula_nsl_taffy_compute(
    NslNebulaList nodes,
    double width,
    double height,
    NslNebulaList layouts
) {
    if (!nodes.dados || !layouts.dados || nodes.tamanho == 0 ||
        nodes.tamanho_elemento != sizeof(NslTaffyNode) ||
        layouts.tamanho_elemento != sizeof(NslTaffyLayout) ||
        layouts.tamanho < nodes.tamanho || nodes.tamanho > 4096) {
        return -20;
    }
    return nsl_taffy_compute(
        static_cast<const NslTaffyNode *>(nodes.dados),
        nodes.tamanho,
        width,
        height,
        static_cast<NslTaffyLayout *>(layouts.dados),
        layouts.tamanho
    );
}

extern "C" int64_t nebula_nsl_harfbuzz_shape(
    NslNebulaList glyphs,
    const char *font_path,
    const char *utf8_text,
    double pixel_size
) {
    if (!glyphs.dados || glyphs.tamanho_elemento != sizeof(NslGlyph) ||
        glyphs.tamanho == 0 || glyphs.tamanho > 65536) {
        return -20;
    }
    size_t count = 0;
    const int32_t status = nsl_harfbuzz_shape(
        font_path, utf8_text, pixel_size,
        static_cast<NslGlyph *>(glyphs.dados), glyphs.tamanho, &count
    );
    return status == 0 ? static_cast<int64_t>(count) : status;
}

static int64_t nebula_nsl_skia_render_common(
    bool gpu,
    NslNebulaList pixels,
    uint64_t width,
    uint64_t height,
    uint64_t argb,
    double left,
    double top,
    double rect_width,
    double rect_height
) {
    if (!pixels.dados || pixels.tamanho_elemento != sizeof(uint64_t) ||
        width == 0 || height == 0 || width > 8192 || height > 8192 ||
        width > UINT64_MAX / height || pixels.tamanho < width * height ||
        argb > UINT32_MAX) {
        return -20;
    }
    const size_t count = static_cast<size_t>(width * height);
    std::vector<uint32_t> buffer(count, 0);
    const int32_t status = gpu
        ? nsl_skia_gpu_render_rect(static_cast<uint32_t>(width), static_cast<uint32_t>(height),
            static_cast<uint32_t>(argb), left, top, rect_width, rect_height, buffer.data(), buffer.size())
        : nsl_skia_render_rect(static_cast<uint32_t>(width), static_cast<uint32_t>(height),
            static_cast<uint32_t>(argb), left, top, rect_width, rect_height, buffer.data(), buffer.size());
    if (status != 0) return status;
    auto *destination = static_cast<uint64_t *>(pixels.dados);
    for (size_t i = 0; i < count; ++i) destination[i] = buffer[i];
    return 0;
}

extern "C" int64_t nebula_nsl_skia_render_rect(
    NslNebulaList pixels, uint64_t width, uint64_t height, uint64_t argb,
    double left, double top, double rect_width, double rect_height
) {
    return nebula_nsl_skia_render_common(
        false, pixels, width, height, argb, left, top, rect_width, rect_height
    );
}

extern "C" int64_t nebula_nsl_skia_gpu_render_rect(
    NslNebulaList pixels, uint64_t width, uint64_t height, uint64_t argb,
    double left, double top, double rect_width, double rect_height
) {
    return nebula_nsl_skia_render_common(
        true, pixels, width, height, argb, left, top, rect_width, rect_height
    );
}


static int32_t draw_glyph_run(
    SkCanvas *canvas,
    uint32_t argb,
    const char *font_path,
    double pixel_size,
    double origin_x,
    double origin_y,
    const NslGlyph *glyphs,
    size_t glyph_count
) {
    if (!canvas || !font_path || !std::isfinite(pixel_size) || pixel_size <= 0.0 ||
        !std::isfinite(origin_x) || !std::isfinite(origin_y) ||
        (glyph_count > 0 && !glyphs) || glyph_count > 65536) {
        return -1;
    }
    if (glyph_count == 0) return 0;
    sk_sp<SkFontMgr> font_manager = SkFontMgr_New_FontConfig(nullptr, SkFontScanner_Make_FreeType());
    sk_sp<SkTypeface> typeface = font_manager ? font_manager->makeFromFile(font_path) : nullptr;
    if (!typeface) return -2;
    SkFont font(typeface, static_cast<SkScalar>(pixel_size));
    SkTextBlobBuilder builder;
    const auto &run = builder.allocRunPos(font, static_cast<int>(glyph_count));
    double cursor_x = 0.0;
    double cursor_y = 0.0;
    for (size_t i = 0; i < glyph_count; ++i) {
        if (glyphs[i].glyph_id > 65535) return -3;
        run.glyphs[i] = static_cast<SkGlyphID>(glyphs[i].glyph_id);
        const double x = cursor_x + static_cast<double>(glyphs[i].x_offset) / 64.0;
        const double y = cursor_y - static_cast<double>(glyphs[i].y_offset) / 64.0;
        run.points()[i] = SkPoint::Make(static_cast<SkScalar>(x), static_cast<SkScalar>(y));
        cursor_x += static_cast<double>(glyphs[i].x_advance) / 64.0;
        cursor_y -= static_cast<double>(glyphs[i].y_advance) / 64.0;
    }
    sk_sp<SkTextBlob> blob = builder.make();
    if (!blob) return -4;
    SkPaint paint;
    paint.setAntiAlias(true);
    paint.setColor(to_sk_color(argb));
    canvas->drawTextBlob(blob.get(), static_cast<SkScalar>(origin_x), static_cast<SkScalar>(origin_y), paint);
    return 0;
}

extern "C" int32_t nsl_skia_render_glyphs(
    uint32_t width, uint32_t height, uint32_t argb,
    const char *font_path, double pixel_size,
    double origin_x, double origin_y,
    const NslGlyph *glyphs, size_t glyph_count,
    uint32_t *pixels, size_t pixel_capacity
) {
    if (width == 0 || height == 0 || !pixels ||
        pixel_capacity < static_cast<size_t>(width) * height) return -1;
    const SkImageInfo info = SkImageInfo::MakeN32Premul(
        static_cast<int>(width), static_cast<int>(height)
    );
    sk_sp<SkSurface> surface = SkSurfaces::Raster(info);
    if (!surface) return -2;
    surface->getCanvas()->clear(SK_ColorTRANSPARENT);
    const int32_t status = draw_glyph_run(
        surface->getCanvas(), argb, font_path, pixel_size, origin_x, origin_y,
        glyphs, glyph_count
    );
    if (status != 0) return status;
    if (!surface->readPixels(info, pixels, info.minRowBytes(), 0, 0)) return -5;
    return 0;
}

extern "C" int32_t nsl_skia_gpu_render_glyphs(
    uint32_t width, uint32_t height, uint32_t argb,
    const char *font_path, double pixel_size,
    double origin_x, double origin_y,
    const NslGlyph *glyphs, size_t glyph_count,
    uint32_t *pixels, size_t pixel_capacity
) {
    if (width == 0 || height == 0 || !pixels ||
        pixel_capacity < static_cast<size_t>(width) * height) return -1;
    EGLDisplay display = eglGetPlatformDisplay(
        EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr
    );
    if (display == EGL_NO_DISPLAY) display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) return -2;
    EGLint major = 0, minor = 0;
    if (eglInitialize(display, &major, &minor) != EGL_TRUE) return -3;
    if (eglBindAPI(EGL_OPENGL_API) != EGL_TRUE) { eglTerminate(display); return -4; }
    const EGLint config_attributes[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_NONE
    };
    EGLConfig config = nullptr;
    EGLint config_count = 0;
    if (eglChooseConfig(display, config_attributes, &config, 1, &config_count) != EGL_TRUE || config_count == 0) {
        eglTerminate(display); return -5;
    }
    const EGLint context_attributes[] = { EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 3, EGL_NONE };
    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, context_attributes);
    if (context == EGL_NO_CONTEXT) {
        const EGLint fallback_attributes[] = { EGL_NONE };
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, fallback_attributes);
    }
    if (context == EGL_NO_CONTEXT) { eglTerminate(display); return -6; }
    const EGLint surface_attributes[] = {
        EGL_WIDTH, static_cast<EGLint>(width), EGL_HEIGHT, static_cast<EGLint>(height), EGL_NONE
    };
    EGLSurface egl_surface = eglCreatePbufferSurface(display, config, surface_attributes);
    if (egl_surface == EGL_NO_SURFACE ||
        eglMakeCurrent(display, egl_surface, egl_surface, context) != EGL_TRUE) {
        if (egl_surface != EGL_NO_SURFACE) eglDestroySurface(display, egl_surface);
        eglDestroyContext(display, context); eglTerminate(display); return -7;
    }
    int32_t result = 0;
    {
        sk_sp<GrDirectContext> gr_context = GrDirectContexts::MakeGL(GrGLMakeAssembledInterface(nullptr, nsl_egl_get_proc));
        if (!gr_context) result = -8;
        else {
            const SkImageInfo info = SkImageInfo::MakeN32Premul(
                static_cast<int>(width), static_cast<int>(height)
            );
            sk_sp<SkSurface> surface = SkSurfaces::RenderTarget(
                gr_context.get(), skgpu::Budgeted::kNo, info
            );
            if (!surface) result = -9;
            else {
                surface->getCanvas()->clear(SK_ColorTRANSPARENT);
                result = draw_glyph_run(
                    surface->getCanvas(), argb, font_path, pixel_size, origin_x, origin_y,
                    glyphs, glyph_count
                );
                gr_context->flushAndSubmit(surface.get());
                if (result == 0 && !surface->readPixels(info, pixels, info.minRowBytes(), 0, 0)) result = -10;
            }
            gr_context->releaseResourcesAndAbandonContext();
        }
    }
    eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroySurface(display, egl_surface);
    eglDestroyContext(display, context);
    eglTerminate(display);
    eglReleaseThread();
    return result;
}

static int64_t nebula_nsl_skia_glyphs_common(
    bool gpu, NslNebulaList pixels, NslNebulaList glyphs,
    uint64_t width, uint64_t height, uint64_t argb,
    const char *font_path, double pixel_size, double origin_x, double origin_y
) {
    if (!pixels.dados || !glyphs.dados ||
        pixels.tamanho_elemento != sizeof(uint64_t) ||
        glyphs.tamanho_elemento != sizeof(NslGlyph) ||
        width == 0 || height == 0 || width > 8192 || height > 8192 ||
        width > UINT64_MAX / height || pixels.tamanho < width * height ||
        glyphs.tamanho > 65536 || argb > UINT32_MAX) return -20;
    const size_t count = static_cast<size_t>(width * height);
    std::vector<uint32_t> buffer(count, 0);
    const auto *glyph_data = static_cast<const NslGlyph *>(glyphs.dados);
    const int32_t status = gpu
        ? nsl_skia_gpu_render_glyphs(
            static_cast<uint32_t>(width), static_cast<uint32_t>(height), static_cast<uint32_t>(argb),
            font_path, pixel_size, origin_x, origin_y, glyph_data, glyphs.tamanho,
            buffer.data(), buffer.size()
        )
        : nsl_skia_render_glyphs(
            static_cast<uint32_t>(width), static_cast<uint32_t>(height), static_cast<uint32_t>(argb),
            font_path, pixel_size, origin_x, origin_y, glyph_data, glyphs.tamanho,
            buffer.data(), buffer.size()
        );
    if (status != 0) return status;
    auto *destination = static_cast<uint64_t *>(pixels.dados);
    for (size_t i = 0; i < count; ++i) destination[i] = buffer[i];
    return 0;
}

extern "C" int64_t nebula_nsl_skia_render_glyphs(
    NslNebulaList pixels, NslNebulaList glyphs, uint64_t width, uint64_t height,
    uint64_t argb, const char *font_path, double pixel_size, double origin_x, double origin_y
) {
    return nebula_nsl_skia_glyphs_common(
        false, pixels, glyphs, width, height, argb, font_path, pixel_size, origin_x, origin_y
    );
}

extern "C" int64_t nebula_nsl_skia_gpu_render_glyphs(
    NslNebulaList pixels, NslNebulaList glyphs, uint64_t width, uint64_t height,
    uint64_t argb, const char *font_path, double pixel_size, double origin_x, double origin_y
) {
    return nebula_nsl_skia_glyphs_common(
        true, pixels, glyphs, width, height, argb, font_path, pixel_size, origin_x, origin_y
    );
}
