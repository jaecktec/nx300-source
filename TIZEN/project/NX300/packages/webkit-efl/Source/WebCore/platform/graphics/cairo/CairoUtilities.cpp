/*
 * Copyright (C) 2010 Igalia S.L.
 * Copyright (C) 2011 ProFUSION embedded systems
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE COMPUTER, INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE COMPUTER, INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "CairoUtilities.h"

#include "AffineTransform.h"
#include "Color.h"
#include "FloatPoint.h"
#include "FloatRect.h"
#include "IntRect.h"
#include "OwnPtrCairo.h"
#include "Path.h"
#include "PlatformPathCairo.h"
#include "RefPtrCairo.h"
#include <wtf/Vector.h>

#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
#include <cairo-gl.h>
#endif

namespace WebCore {

void copyContextProperties(cairo_t* srcCr, cairo_t* dstCr)
{
    cairo_set_antialias(dstCr, cairo_get_antialias(srcCr));

    size_t dashCount = cairo_get_dash_count(srcCr);
    Vector<double> dashes(dashCount);

    double offset;
    cairo_get_dash(srcCr, dashes.data(), &offset);
    cairo_set_dash(dstCr, dashes.data(), dashCount, offset);
    cairo_set_line_cap(dstCr, cairo_get_line_cap(srcCr));
    cairo_set_line_join(dstCr, cairo_get_line_join(srcCr));
    cairo_set_line_width(dstCr, cairo_get_line_width(srcCr));
    cairo_set_miter_limit(dstCr, cairo_get_miter_limit(srcCr));
    cairo_set_fill_rule(dstCr, cairo_get_fill_rule(srcCr));
}

void setSourceRGBAFromColor(cairo_t* context, const Color& color)
{
    float red, green, blue, alpha;
    color.getRGBA(red, green, blue, alpha);
    cairo_set_source_rgba(context, red, green, blue, alpha);
}

void appendPathToCairoContext(cairo_t* to, cairo_t* from)
{
    OwnPtr<cairo_path_t> cairoPath = adoptPtr(cairo_copy_path(from));
    cairo_append_path(to, cairoPath.get());
}

void setPathOnCairoContext(cairo_t* to, cairo_t* from)
{
    cairo_new_path(to);
    appendPathToCairoContext(to, from);
}

void appendWebCorePathToCairoContext(cairo_t* context, const Path& path)
{
    appendPathToCairoContext(context, path.platformPath()->context());
}

void appendRegionToCairoContext(cairo_t* to, const cairo_region_t* region)
{
    if (!region)
        return;

    const int rectCount = cairo_region_num_rectangles(region);
    for (int i = 0; i < rectCount; ++i) {
        cairo_rectangle_int_t rect;
        cairo_region_get_rectangle(region, i, &rect);
        cairo_rectangle(to, rect.x, rect.y, rect.width, rect.height);
    }
}

cairo_operator_t toCairoOperator(CompositeOperator op)
{
    switch (op) {
    case CompositeClear:
        return CAIRO_OPERATOR_CLEAR;
    case CompositeCopy:
        return CAIRO_OPERATOR_SOURCE;
    case CompositeSourceOver:
        return CAIRO_OPERATOR_OVER;
    case CompositeSourceIn:
        return CAIRO_OPERATOR_IN;
    case CompositeSourceOut:
        return CAIRO_OPERATOR_OUT;
    case CompositeSourceAtop:
        return CAIRO_OPERATOR_ATOP;
    case CompositeDestinationOver:
        return CAIRO_OPERATOR_DEST_OVER;
    case CompositeDestinationIn:
        return CAIRO_OPERATOR_DEST_IN;
    case CompositeDestinationOut:
        return CAIRO_OPERATOR_DEST_OUT;
    case CompositeDestinationAtop:
        return CAIRO_OPERATOR_DEST_ATOP;
    case CompositeXOR:
        return CAIRO_OPERATOR_XOR;
    case CompositePlusDarker:
#if CAIRO_VERSION >= CAIRO_VERSION_ENCODE(1, 10, 0)
        return CAIRO_OPERATOR_DARKEN;
#else
        return CAIRO_OPERATOR_SATURATE;
#endif
    case CompositePlusLighter:
        return CAIRO_OPERATOR_ADD;
    default:
        return CAIRO_OPERATOR_SOURCE;
    }
}

#if ENABLE(TIZEN_ADJUST_PATTERN_MATRIX)
// from cairo's round-down function(_cairo_fixed_round_down)
static inline double roundDown(double val)
{
    union {
        double d;
        int32_t i[2];
    } u;
    int fixed;

    u.d = val + ((1LL << (52 - 8/*from CAIRO_FIXED_FRAC_BITS*/)) * 1.5) /*from CAIRO_MAGIC_NUMBER_FIXED*/;
    fixed = u.i[0];
    fixed += 0x7F;
    fixed = fixed & ~0xFF;

    return (double)fixed / 256.0;
}

// calculate a matrix that maps (x1, y1) -> (nx1, ny1) and (x2, y2) -> (nx2, ny2) and invert it
static inline void calculateAdjustMatrix(cairo_matrix_t *matrix, double x1, double y1, double x2, double y2, double nx1, double ny1, double nx2, double ny2)
{
    matrix->xx = (nx2 - nx1) / (x2 - x1);
    matrix->xy = 0.0;
    matrix->yx = 0.0;
    matrix->yy = (ny2 - ny1) / (y2 - y1);
    matrix->x0 = nx1 - matrix->xx * x1;
    matrix->y0 = ny1 - matrix->yy * y1;
}
void adjustPatternMatrixForPixelAlign(cairo_t* cr, cairo_pattern_t* pattern, cairo_matrix_t* patternMatrix, double x, double y, double w, double h)
{
    double x1, y1, x2, y2; // original rectangle
    double nx1, ny1, nx2, ny2; // rounded or inflated rectangle
    cairo_matrix_t adjustMatrix = {1, 0, 0, 1, 0, 0};
    cairo_matrix_t ctm;

    cairo_antialias_t antialias;
    cairo_extend_t extend;
    cairo_filter_t filter;

    cairo_get_matrix(cr, &ctm);

    // don't adjust when rotate or zoom level 1.0
    if (ctm.xy || ctm.yx || (ctm.xx == 1 && ctm.yy == 1))
        return;

    // Validity check - w,h must bigger than 1
    if (w <= 1 || h <= 1)
        return;

    antialias = cairo_get_antialias(cr);
    extend = cairo_pattern_get_extend(pattern);
    filter = cairo_pattern_get_filter(pattern);

    // original rectangle points
    nx1 = x;
    ny1 = y;
    nx2 = x + w;
    ny2 = y + h;

    // transform to destination coordinate space
    cairo_matrix_transform_point(&ctm, &nx1, &ny1);
    cairo_matrix_transform_point(&ctm, &nx2, &ny2);

    // find destination sampling rectangle
    if (antialias == CAIRO_ANTIALIAS_NONE) {
        nx1 = roundDown(nx1);
        ny1 = roundDown(ny1);
        nx2 = roundDown(nx2);
        ny2 = roundDown(ny2);
    } else {
        nx1 = floor(nx1);
        ny1 = floor(ny1);
        nx2 = ceil(nx2);
        ny2 = ceil(ny2);
    }

    if ((ctm.xx > 1 || ctm.yy > 1) && (filter == CAIRO_FILTER_GOOD || filter == CAIRO_FILTER_BILINEAR) && extend != CAIRO_EXTEND_PAD) {
        /* If we can't assume continuity at the marginal area of source pattern, we may
         * get unexpected colors in that area which cannot be seen with zoom level 1.0.
         * So we have to align start and end sampling points to make it look consistent
         * with zoom level 1.0. Any source pixel which is invisible at zoom level 1.0,
         * also should be invisible at other zoom levels.*/
        nx1 += 0.5;
        ny1 += 0.5;
        nx2 -= 0.5;
        ny2 -= 0.5;

        // find sampling points at zoom level 1.0 (mid-point sampling)
        x1 = x + 0.5;
        y1 = y + 0.5;
        x2 = x + w - 0.5;
        y2 = y + h - 0.5;
    } else {
        // original sampling rectangle
        x1 = x;
        y1 = y;
        x2 = x + w;
        y2 = y + h;
    }

    // Validity check - nx2,ny2 must bigger than nx1,ny1
    if (nx1 >= nx2 || ny1 >= ny2)
        return;

    // find corresponding user-space points of the destination rectangle points
    cairo_matrix_invert(&ctm);
    cairo_matrix_transform_point(&ctm, &nx1, &ny1);
    cairo_matrix_transform_point(&ctm, &nx2, &ny2);

    // Validity check - nx2,ny2 must bigger than nx1,ny1
    if (nx1 >= nx2 || ny1 >= ny2)
        return;

    // now we have to find a matrix which maps original points to the grid-points,
    calculateAdjustMatrix(&adjustMatrix, x1, y1, x2, y2, nx1, ny1, nx2, ny2);

    // pattern matrix is a mapping between user to pattern space, so we have to invert it
    cairo_matrix_invert(&adjustMatrix);

    cairo_matrix_multiply(patternMatrix, &adjustMatrix, patternMatrix);
}
#endif

void drawPatternToCairoContext(cairo_t* cr, cairo_surface_t* image, const IntSize& imageSize, const FloatRect& tileRect,
                               const AffineTransform& patternTransform, const FloatPoint& phase, cairo_operator_t op, const FloatRect& destRect)
{
    // Avoid NaN
    if (!isfinite(phase.x()) || !isfinite(phase.y()))
       return;

    cairo_save(cr);

#if ENABLE(TIZEN_CAIROGLES_IMAGE_CACHE)
    RefPtr<cairo_surface_t> sourceImageSurface = NULL;

    if (cairo_surface_get_type(cairo_get_target (cr)) == CAIRO_SURFACE_TYPE_IMAGE && cairo_surface_get_type(image) != CAIRO_SURFACE_TYPE_IMAGE) {
        sourceImageSurface = adoptRef(cairo_surface_map_to_image (image, NULL));
        if (cairo_surface_status(sourceImageSurface.get()) != CAIRO_STATUS_SUCCESS)
            return;
        image = sourceImageSurface.get();
    }
    else if (cairo_surface_get_type(cairo_get_target(cr)) == CAIRO_SURFACE_TYPE_GL && cairo_surface_get_type(image) == CAIRO_SURFACE_TYPE_IMAGE) {
        RefPtr<cairo_surface_t> snapshot = adoptRef((cairo_surface_t *) cairo_surface_get_user_data(image, (const cairo_user_data_key_t *)image));
        if (snapshot && cairo_surface_get_type(snapshot.get()) != CAIRO_SURFACE_TYPE_GL) {
            cairo_surface_set_user_data(image, (const cairo_user_data_key_t *)image, NULL, NULL);
            snapshot = 0;
        }

        if (!snapshot) {
            int w = cairo_image_surface_get_width(image);
            int h = cairo_image_surface_get_height(image);
            cairo_content_t content = cairo_surface_get_content(image);
            snapshot = adoptRef(cairo_surface_create_similar(cairo_get_target(cr), content, w, h));
            if (cairo_surface_status(snapshot.get()) != CAIRO_STATUS_SUCCESS)
                return;
            if (cairo_surface_get_type(snapshot.get()) == CAIRO_SURFACE_TYPE_GL) {
                RefPtr<cairo_t> snapshotContext = adoptRef(cairo_create(snapshot.get()));
                cairo_set_source_surface(snapshotContext.get(), image, 0, 0);
                cairo_paint(snapshotContext.get());
                cairo_surface_set_user_data(image, (const cairo_user_data_key_t *)image,
                                    (void *)snapshot.get(), destroyCachedCairoSurface);
            } else {
                snapshot = 0;
                // re-consider : this can be image-surface for oversized buffer.
            }
        }

        if(snapshot)
            image = cairo_surface_reference(snapshot.get());
    }
#endif

    RefPtr<cairo_surface_t> clippedImageSurface = 0;
    if (tileRect.size() != imageSize) {
        IntRect imageRect = enclosingIntRect(tileRect);
#if ENABLE(TIZEN_CAIROGLES_IMAGE_CACHE)
        if (cairo_surface_get_type(image) == CAIRO_SURFACE_TYPE_GL)
            clippedImageSurface = adoptRef(cairo_surface_create_similar(image, CAIRO_CONTENT_COLOR_ALPHA, imageRect.width(), imageRect.height()));
        else
            clippedImageSurface = adoptRef(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, imageRect.width(), imageRect.height()));
#else
        clippedImageSurface = adoptRef(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, imageRect.width(), imageRect.height()));
#endif
        RefPtr<cairo_t> clippedImageContext = adoptRef(cairo_create(clippedImageSurface.get()));
        cairo_set_source_surface(clippedImageContext.get(), image, -tileRect.x(), -tileRect.y());
        cairo_paint(clippedImageContext.get());
        image = clippedImageSurface.get();
    }

    cairo_pattern_t* pattern = cairo_pattern_create_for_surface(image);
    cairo_pattern_set_extend(pattern, CAIRO_EXTEND_REPEAT);

    cairo_matrix_t patternMatrix = cairo_matrix_t(patternTransform);
    cairo_matrix_t phaseMatrix = {1, 0, 0, 1, phase.x() + tileRect.x() * patternTransform.a(), phase.y() + tileRect.y() * patternTransform.d()};
    cairo_matrix_t combined;
    cairo_matrix_multiply(&combined, &patternMatrix, &phaseMatrix);
    cairo_matrix_invert(&combined);

#if ENABLE(TIZEN_ADJUST_PATTERN_MATRIX)
    adjustPatternMatrixForPixelAlign(cr, pattern, &combined,  destRect.x(), destRect.y(), destRect.width(), destRect.height());
#endif
    cairo_pattern_set_matrix(pattern, &combined);

    cairo_set_operator(cr, op);
    cairo_set_source(cr, pattern);
    cairo_pattern_destroy(pattern);
    cairo_rectangle(cr, destRect.x(), destRect.y(), destRect.width(), destRect.height());
    cairo_fill(cr);

    cairo_restore(cr);
}

PassRefPtr<cairo_surface_t> copyCairoImageSurface(cairo_surface_t* originalSurface)
{
    // Cairo doesn't provide a way to copy a cairo_surface_t.
    // See http://lists.cairographics.org/archives/cairo/2007-June/010877.html
    // Once cairo provides the way, use the function instead of this.
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
#if ENABLE(TIZEN_CAIROGLES_IMAGE_CACHE)
    RefPtr<cairo_surface_t> newSurface = 0;
    if (cairo_surface_get_type(originalSurface) == CAIRO_SURFACE_TYPE_GL) {
        cairo_surface_t *glSurface = (cairo_surface_t *)originalSurface;
        int h = cairo_gl_surface_get_height(glSurface);
        int w = cairo_gl_surface_get_width(glSurface);
        cairo_content_t content = cairo_surface_get_content(originalSurface);
        newSurface = adoptRef(cairo_image_surface_create(CAIRO_FORMAT_ARGB32, w, h));
    }
    else {
        newSurface = adoptRef(cairo_image_surface_create(cairo_image_surface_get_format(originalSurface),
                                                                                cairo_image_surface_get_width(originalSurface),
                                                                                cairo_image_surface_get_height(originalSurface)));
    }

    RefPtr<cairo_t> cr = adoptRef(cairo_create(newSurface.get()));
    cairo_set_source_surface(cr.get(), originalSurface, 0, 0);
    cairo_set_operator(cr.get(), CAIRO_OPERATOR_SOURCE);
    cairo_paint(cr.get());
    return newSurface.release();
#else
    if (cairo_surface_get_type(originalSurface) == CAIRO_SURFACE_TYPE_IMAGE) {
        RefPtr<cairo_surface_t> newSurface = adoptRef(cairo_image_surface_create(cairo_image_surface_get_format(originalSurface),
                                                                                 cairo_image_surface_get_width(originalSurface),
                                                                                 cairo_image_surface_get_height(originalSurface)));

        RefPtr<cairo_t> cr = adoptRef(cairo_create(newSurface.get()));
        cairo_set_source_surface(cr.get(), originalSurface, 0, 0);
        cairo_set_operator(cr.get(), CAIRO_OPERATOR_SOURCE);
        cairo_paint(cr.get());
        return newSurface.release();
    }
    else if (cairo_surface_get_type(originalSurface) == CAIRO_SURFACE_TYPE_GL) {
        RefPtr<cairo_surface_t> newSurface = adoptRef(cairo_surface_map_to_image(originalSurface, NULL));
        RefPtr<cairo_t> cr = adoptRef(cairo_create(newSurface.get()));
        cairo_set_source_surface(cr.get(), originalSurface, 0, 0);
        cairo_set_operator(cr.get(), CAIRO_OPERATOR_SOURCE);
        cairo_paint(cr.get());
        return newSurface.release();
    }
#endif
#else
    RefPtr<cairo_surface_t> newSurface = adoptRef(cairo_image_surface_create(cairo_image_surface_get_format(originalSurface), 
                                                                             cairo_image_surface_get_width(originalSurface),
                                                                             cairo_image_surface_get_height(originalSurface)));

    RefPtr<cairo_t> cr = adoptRef(cairo_create(newSurface.get()));
    cairo_set_source_surface(cr.get(), originalSurface, 0, 0);
    cairo_set_operator(cr.get(), CAIRO_OPERATOR_SOURCE);
    cairo_paint(cr.get());
    return newSurface.release();
#endif
}

void copyRectFromCairoSurfaceToContext(cairo_surface_t* from, cairo_t* to, const IntSize& offset, const IntRect& rect)
{
    cairo_set_source_surface(to, from, offset.width(), offset.height());
    cairo_rectangle(to, rect.x(), rect.y(), rect.width(), rect.height());
    cairo_fill(to);
}

void copyRectFromOneSurfaceToAnother(cairo_surface_t* from, cairo_surface_t* to, const IntSize& offset, const IntRect& rect)
{
    RefPtr<cairo_t> context = adoptRef(cairo_create(to));
    copyRectFromCairoSurfaceToContext(from, context.get(), offset, rect);
}

#if ENABLE(TIZEN_CAIROGLES_IMAGE_CACHE)
void destroyCachedCairoSurface(void *data)
{
    cairo_surface_t *surface = (cairo_surface_t *)data;
    cairo_surface_destroy(surface);
}
#endif

} // namespace WebCore
