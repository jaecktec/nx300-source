/*
 * Copyright 2012-2013 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Flora License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://floralicense.org/license/
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mcfuibuilder.h"
#include "mcfdebug.h"
#include "mcfresourcecache.h"
#include "mcfcontext.h"
#include "mcfimageproxy.h"
#include "mcfactionstate.h"

//#include "mcfresource.h"

using namespace mcf;

//extern mcfboolean g_key_spacing_off;

CMCFUIBuilder* CMCFUIBuilder::sInstance = NULL; /* For singleton */

CMCFUIBuilder::CMCFUIBuilder()
{
    MCF_DEBUG();

    mGwes = NULL;
    mUtils = NULL;
}

CMCFUIBuilder::~CMCFUIBuilder()
{
    MCF_DEBUG();
    if (mGwes) delete mGwes;
    mGwes = NULL;
    if (mUtils) delete mUtils;
    mUtils = NULL;
}

CMCFUIBuilder*
CMCFUIBuilder::get_instance()
{
    if (!sInstance) {
        sInstance = new CMCFUIBuilder();
    }
    return (CMCFUIBuilder*)sInstance;
}

void
CMCFUIBuilder::init(mcfwindow parentWnd)
{
    MCF_DEBUG();

    mGwes = CMCFGwes::get_instance();
    mUtils = CMCFUtils::get_instance();
    /* It will create the base window */
    mcfbyte inputMode = mcf_default_configure.inputMode;
    MCFDisplay display = mcf_default_configure.display;
    mcfbyte defaultLayoutIdx = 0;

    if(mcf_check_arrindex(inputMode, MAX_INPUT_MODE) && mcf_check_arrindex(display, MCFDISPLAY_MAX)) {
        defaultLayoutIdx = mcf_input_mode_configure[inputMode].layoutId[display];
        if(mcf_check_arrindex(defaultLayoutIdx, MAX_LAYOUT)) {
            mGwes->init(parentWnd,
                        mUtils->get_scale_x(mcf_layout[defaultLayoutIdx].width),
                        mUtils->get_scale_y(mcf_layout[defaultLayoutIdx].height)
                       );
        }
    }

    CMCFContext *context = CMCFContext::get_instance();
    context->set_display(mcf_default_configure.display);
    context->set_input_mode(mcf_default_configure.inputMode);
    context->set_base_layout(mcf_input_mode_configure[mcf_default_configure.inputMode].layoutId[mcf_default_configure.display]);

    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    mcfwindow window = mGwes->mWnd->get_base_window();
    cache->recompute_layout(window);

    /* Creates the magnifier window */
    if (mcf_default_configure.fUseMagnifierWnd) {
#ifdef NO_SOCKETPLUG
        mcfwindow magnifierWnd = mGwes->mWnd->create_magnifier_window(parentWnd, 0, 0, 
            mcf_magnifier_configure.width, mcf_magnifier_configure.height);
#else
        mcfwindow magnifierWnd = mGwes->mWnd->create_magnifier_window(window, 0, 0, 
            mcf_magnifier_configure.width, mcf_magnifier_configure.height);
#endif
        mGwes->mEvt->connect_window_events(magnifierWnd, MCF_EVENT_EXPOSE | MCF_EVENT_MOUSE);
    }

    /* Creates the dim window */
    if(mcf_check_arrindex(defaultLayoutIdx, MAX_LAYOUT)) {
        mGwes->mWnd->create_dim_window(window, NULL, mcf_layout[defaultLayoutIdx].width, mcf_layout[defaultLayoutIdx].height);
    }

    /* mGwes->mEvt->set_touch_event_offset(mcf_default_configure.touchOffset);*/
    /*Moved to Show Layout*/

    /* For testing pre-image load */
    CMCFImageProxy *proxy = CMCFImageProxy::get_instance();
    mcfchar retPath[_POSIX_PATH_MAX] = {0,};
    for (mcfint loop = 0; loop < MAX_PRELOAD_IMG_CNT; loop++) {
        memset(retPath, 0x00, sizeof(mcfchar)*_POSIX_PATH_MAX);
        mUtils->get_composed_path(retPath, mcf_preload_image[loop]);
        proxy->get_image(retPath);
    }
}

/**
 * Shows the current layout and contexts
 * This function will be called by expose event and invalidate rect
 */
mcfboolean
CMCFUIBuilder::show_layout(const mcfwindow window, const mcf16 x, const mcf16 y, const mcf16 width, const mcf16 height)
{
    MCF_DEBUG();

    mcfboolean ret = FALSE;

    CMCFEvents *events = CMCFEvents::get_instance();
    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFGraphics *graphics = CMCFGraphics::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    CMCFContext *context = CMCFContext::get_instance();

    if(events && windows && graphics && cache && context) {
    /* FIXME : The drawCtx should be acquired from the base window also, if the target window is virtual
       However, for ease of developement, leave the drawctx to be acquired from the target window for now
       Should modify the EFLObject list management routine after fixing the issue described above
    */
        mcfdrawctx drawCtx = graphics->begin_paint(window);

        MCFDisplay currDisplay =  context->get_display();
        events->set_touch_event_offset(mcf_default_configure.touchOffset[currDisplay]);

        if (window == windows->get_magnifier_window()) {
            /* For the magnifier window */
            ret = show_magnifier(window, drawCtx);
        } else if (window == windows->get_dim_window()) {
            McfWindowContext *dimctx = windows->get_window_context(window);
            if(dimctx) {
                McfSize size;
                McfColor color;
                size.width = dimctx->width;
                size.height = dimctx->height;
                color = mcf_dim_window_configure.dimColor;
                draw_window_bg_by_sw(window, drawCtx, size, 0.0, color, color);
                /*mcfchar retPath[_POSIX_PATH_MAX] = {0,};
                const McfLayout* layout = cache->get_cur_layout(windows->get_base_window());
                mUtils->get_composed_path(retPath, layout->imgPath[BUTTON_STATE_NORMAL]);
                graphics->draw_image(window, drawCtx, retPath, 0, 0, layout->width, layout->height);*/
            }
        } else {
            /* For the base and popup window */
            const McfLayout* layout = cache->get_cur_layout(window);
            if (layout) {
                CMCFWindows *windows = CMCFWindows::get_instance();
                McfWindowContext *winctx = windows->get_window_context(window, FALSE);
                mcf_assert_return_false(layout);

                if (layout->fUseSWbg) {
                    if (winctx) {
                        McfSize size;
                        size.width = winctx->width;
                        size.height = winctx->height;
                        draw_window_bg_by_sw(window, drawCtx, size, layout->bgLineWidth, layout->bgLineColor, layout->bgColor);
                    }
                } else if (layout->imgPath[BUTTON_STATE_NORMAL]) {
                    /* If the target window is virtual window, let's draw it on the base window */
                    mcfint targetx = layout->x;
                    mcfint targety = layout->y;
                    mcfwindow targetwin = window;
                    McfWindowContext *winctx = windows->get_window_context(window, FALSE);
                    if(winctx->isVirtual) {
                        McfWindowContext *basectx = windows->get_window_context(windows->get_base_window(), FALSE);
                        if(basectx) {
                            targetwin = windows->get_base_window();
                            targetx += winctx->x - basectx->x;
                            targety += winctx->y - basectx->y;
                        }
                    }
                    if (strlen(layout->imgPath[BUTTON_STATE_NORMAL]) > 0) {
                        mcfchar retPath[_POSIX_PATH_MAX] = {0,};
                        mUtils->get_composed_path(retPath, layout->imgPath[BUTTON_STATE_NORMAL]);
                        // Temporary testing for EFL backend.. Otherwise the background image covers other buttons
                        if (winctx && (x + y + width + height == 0)) {
                            graphics->draw_image(targetwin, drawCtx, retPath, targetx, targety, layout->width, layout->height,
                                                    winctx->imgOffsetx, winctx->imgOffsety, -1, -1, layout->fExtractBG);
                        }
                    }
                }
                draw_button_all(window, drawCtx, x, y, width, height);
            }
        }
        graphics->end_paint(window, drawCtx);
    }

    return ret;
}

/**
 * Draws all of buttons
 */
mcfboolean
CMCFUIBuilder::draw_button_all(const mcfwindow window, const mcfdrawctx drawCtx, const mcf16 x /* = 0 */, const mcf16 y /* = 0 */, const mcf16 width /* = 0 */, const mcf16 height /* = 0 */)
{
    MCF_DEBUG();
    mcf_assert_return_false(window);

    mcfboolean drawall = FALSE;
    McfRectangle updatearea = {x, y, width, height};
    if (x + y + width + height == 0) {
        drawall = TRUE;
    }
    CMCFContext *context = CMCFContext::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    CMCFUtils *utils = CMCFUtils::get_instance();
    McfLayoutKeyCoordination* coordination = NULL;
    McfButtonContext* btncontext = NULL;

    if(context && cache && utils) {
        for (mcfint idx = 0; idx < MAX_KEY; idx++) {
            coordination = cache->get_cur_layout_key_coordinate(window, idx);
            btncontext = cache->get_cur_button_context(window, idx);
            if(coordination && btncontext) {
                if(coordination->fValid && 
                    (coordination->subLayoutID == SUBLAYOUTID_NONE || coordination->subLayoutID == context->get_cur_sublayout_id())) {
                    McfRectangle itemrect = {coordination->x, coordination->y, coordination->width, coordination->height};
                    if (drawall || utils->is_rect_overlap(itemrect, updatearea)) {
                        if (!draw_button(window, drawCtx, idx, btncontext->state)) {
                            break;
                        }
                    }
                }
            }
        }
    }
    return TRUE;
}

/**
 * Draws the button of the given key index by type of the button
 * @remark draw_button_all
 */
mcfboolean
CMCFUIBuilder::draw_button(const mcfwindow window, mcfdrawctx drawCtx, const mcf16 keyIdx, const MCFButtonState state, const mcfboolean fForceDrawBG /* = FALSE */)
{
    MCF_DEBUG();
    mcf_assert_return_false(window);
    mcf_assert_return_false(keyIdx > NOT_USED && keyIdx < MAX_KEY);
    mcf_assert_return_false(state >= BUTTON_STATE_NORMAL && state < MCF_BUTTON_STATE_MAX);

    CMCFContext *context = CMCFContext::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    CMCFGraphics *graphics = CMCFGraphics::get_instance();

    if(cache && context && graphics) {
        McfButtonContext* btncontext = cache->get_cur_button_context(window, keyIdx);

        if(btncontext) {
            if (!btncontext->used) {
                return FALSE;
            }

            /* creates a cairo surface if the value of the given drawCtx is NULL */
            mcfboolean fNeedEndPaint = FALSE;
            if (drawCtx == NULL) {
                drawCtx = graphics->begin_paint(window);
                fNeedEndPaint = TRUE;
            }

            /* FIXME : There is a case that begin_pain fails. Inspection on the root cause is needed */
            if (drawCtx) {
                MCFShiftState shiftidx = context->get_shift_state();
                if(shiftidx < 0 || shiftidx >= MCF_SHIFT_STATE_MAX) shiftidx = MCF_SHIFT_STATE_OFF;

                const McfLayout* layout = cache->get_cur_layout(window);
                const McfLayoutKeyProperties* properties = cache->get_cur_layout_key_properties(window, keyIdx);

                /* 1. drawing the background of the button */
                /* check it according to the following check-list */
                /* check it whether uses SW style button */
                if(layout && properties) {
                    if (layout->fUseSWBtn) {
                        /* case 1 (uses Software button) */
                        draw_button_bg_by_sw(window, drawCtx, keyIdx, state);
                    } else {
                        /* check it whether uses an individual images */
                        if (properties->bgImgPath[shiftidx][state]) {
                            if (strcmp(properties->bgImgPath[shiftidx][state], MCF_BACKGROUND_IMAGE_STRING) != 0) {
                                /* case 2 (uses an indivisual image) */
                                draw_button_bg_by_img(window, drawCtx, keyIdx, state, shiftidx);
                            } else {
                                /* case 3 (uses the layout background image) */
                                draw_button_bg_by_layoutimg(window, drawCtx, keyIdx, state, shiftidx);
                            }
                        } else if (fForceDrawBG) {
                            draw_button_bg_by_layoutimg(window, drawCtx, keyIdx, state, shiftidx);
                        }
                        /* case 4 (don't draw anything for button's background if imgPath is NULL) */
                    }

                    /* 2. displaying the label of the button */
                    draw_button_label(window, drawCtx, keyIdx, state, shiftidx);
                }
            }

            /* destrorys the cairo surface if the value of the given(parameter) drawCtx is NULL */
            if (fNeedEndPaint) {
                graphics->end_paint(window, drawCtx);
            }
        } else {
            return FALSE;
        }
    }
    return TRUE;
}

/**
 * Draws labels for the target button
 * @remark draw_button
 */
mcfboolean
CMCFUIBuilder::draw_button_label(const mcfwindow window, const mcfdrawctx drawCtx, const mcf16 keyIdx, const MCFButtonState state, const mcfboolean fShift)
{
    MCF_DEBUG();

    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFGraphics *graphics = CMCFGraphics::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    const McfLayoutKeyConfigure* configure = cache->get_cur_layout_key_configure(window, keyIdx);
    const McfLayoutKeyCoordination* coords = cache->get_cur_layout_key_coordinate(window, keyIdx);
    const McfLayoutKeyProperties* properties = cache->get_cur_layout_key_properties(window, keyIdx);

    mcf_assert_return_false(window);
    mcf_assert_return_false(drawCtx);
    mcf_assert_return_false(properties);
    mcf_assert_return_false(configure);

    if(windows && graphics && cache && configure && coords && properties) {
        if(properties->longKeyValue) {
            if(strlen(properties->longKeyValue) > 0) {
                if(strcmp(properties->longKeyValue, " ") != 0) {
                    //saved_longkey_str = properties->longKeyValue;
                }
            }
        }

        /* If the target window is virtual window, let's draw it on the base window */
        mcfint targetaddx = 0;
        mcfint targetaddy = 0;
        mcfwindow targetwin = window;
        McfWindowContext *winctx = windows->get_window_context(window, FALSE);
        if(winctx->isVirtual) {
            McfWindowContext *basectx = windows->get_window_context(windows->get_base_window(), FALSE);
            if(basectx) {
                targetwin = windows->get_base_window();
                targetaddx = winctx->x - basectx->x;
                targetaddy = winctx->y - basectx->y;
            }
        }

        /* for image label  */
        if (properties->labelImgPath[fShift][state]) {
            if (strlen(properties->labelImgPath[fShift][state]) > 0) {
                mcfchar retPath[_POSIX_PATH_MAX] = {0,};
                mUtils->get_composed_path(retPath, properties->labelImgPath[fShift][state]);

                McfSize imgSize = mGwes->mGrps->get_image_size(retPath);
                if (imgSize.width == 0 && imgSize.height == 0) {
                    /*if(g_key_spacing_off) {
                        imgSize.width = (mcfint)coords->width + (mcfint)coords->addHitLeft + (mcfint)coords->addHitRight;
                        imgSize.height = (mcfint)coords->height + (mcfint)coords->addHitTop + (mcfint)coords->addHitBottom;
                    } else {*/
                        imgSize.width = coords->width;
                        imgSize.height = coords->height;
                    //}
                }
                imgSize.width *= mUtils->get_smallest_scale_rate();
                imgSize.height *= mUtils->get_smallest_scale_rate();

                /* Make sure the image label is not bigger than the given coordination */
                /*if(g_key_spacing_off) {
                    if(imgSize.width > (mcfint)coords->width + (mcfint)coords->addHitLeft + (mcfint)coords->addHitRight) {
                        imgSize.width = (mcfint)coords->width + (mcfint)coords->addHitLeft + (mcfint)coords->addHitRight;
                    }
                    if(imgSize.height > (mcfint)coords->height + (mcfint)coords->addHitTop + (mcfint)coords->addHitBottom) {
                        imgSize.height = (mcfint)coords->height + (mcfint)coords->addHitTop + (mcfint)coords->addHitBottom;
                    }
                } else {*/
                    if(imgSize.width > coords->width) {
                        imgSize.width = coords->width;
                    }
                    if(imgSize.height > coords->height) {
                        imgSize.height = coords->height;
                    }
                //}

                McfPoint pos = {0,};
                /*if(g_key_spacing_off) {
                    pos.x = (mcfint)coords->x - (mcfint)coords->addHitLeft + 
                        (((mcfint)coords->width + 
                        (mcfint)coords->addHitLeft + (mcfint)coords->addHitRight - imgSize.width) / 2);
                    pos.y = (mcfint)coords->y - (mcfint)coords->addHitTop + 
                        (((mcfint)coords->height + 
                        (mcfint)coords->addHitTop + (mcfint)coords->addHitBottom - imgSize.height) / 2);
                } else {*/
                    pos.x = coords->x + ((coords->width - imgSize.width) / 2);
                    pos.y = coords->y + ((coords->height -imgSize.height) / 2);
                //}

                graphics->draw_image(
                    targetwin,
                    drawCtx,
                    retPath,
                    pos.x + targetaddx,
                    pos.y + targetaddy,
                    imgSize.width,
                    imgSize.height
                );
            }
        }

    /* for text */
        for (int idx = 0; idx < properties->labelCnt; idx++) {
            McfFontInfo info;
            CMCFResourceCache *cache = CMCFResourceCache::get_instance();
            const McfLabelProperties *labelproperties = cache->get_label_properties(properties->labelPropId, idx);
            if (labelproperties) {
                const mcfchar *label = properties->label[fShift][idx];
                /* If the button type is BUTTON_TYPE_ROTATION, display current keyvalue */
                if (idx == 0) {
                    if (configure->buttonType == BUTTON_TYPE_ROTATION) {
                        McfButtonContext* btncontext = cache->get_cur_button_context(window, keyIdx);
                        if (btncontext->multikeyIdx < MAX_SIZE_OF_MULTITAP_CHAR) {
                            label = properties->keyValue[fShift][btncontext->multikeyIdx];
                        }
                    }
                }
                if (labelproperties->fontName) {
                    strncpy(info.fontname, labelproperties->fontName, MAX_FONT_NAME_LEN - 1);
                    info.fontname[MAX_FONT_NAME_LEN - 1] = '\0';
                    info.fontsize = labelproperties->fontSize;
                    info.isBold = info.isItalic = true;

                    CMCFContext *context = CMCFContext::get_instance();
                    MCFShiftState shiftstate = context->get_shift_state();
                    if (labelproperties->shadowDistance > 0 && labelproperties->shadowColor[shiftstate][state].a != 0) {
                        mcfint deltax = 0;
                        mcfint deltay = 0;

                        if (labelproperties->shadowDirection == SHADOW_DIRECTION_LEFT_TOP ||
                                labelproperties->shadowDirection == SHADOW_DIRECTION_LEFT_MIDDLE ||
                                labelproperties->shadowDirection == SHADOW_DIRECTION_LEFT_BOTTOM) {
                            deltax -= labelproperties->shadowDistance;
                        } else if (labelproperties->shadowDirection == SHADOW_DIRECTION_RIGHT_TOP ||
                                   labelproperties->shadowDirection == SHADOW_DIRECTION_RIGHT_MIDDLE ||
                                   labelproperties->shadowDirection == SHADOW_DIRECTION_RIGHT_BOTTOM) {
                            deltax += labelproperties->shadowDistance;
                        }

                        if (labelproperties->shadowDirection == SHADOW_DIRECTION_LEFT_TOP ||
                                labelproperties->shadowDirection == SHADOW_DIRECTION_CENTER_TOP ||
                                labelproperties->shadowDirection == SHADOW_DIRECTION_RIGHT_TOP) {
                            deltay -= labelproperties->shadowDistance;
                        } else if (labelproperties->shadowDirection == SHADOW_DIRECTION_LEFT_BOTTOM ||
                                   labelproperties->shadowDirection == SHADOW_DIRECTION_CENTER_BOTTOM ||
                                   labelproperties->shadowDirection == SHADOW_DIRECTION_RIGHT_BOTTOM) {
                            deltay += labelproperties->shadowDistance;
                        }

                        graphics->draw_text(
                            targetwin,
                            drawCtx,
                            info,
                            labelproperties->shadowColor[shiftstate][state],
                            label,
                            (mcfint)coords->x + deltax + targetaddx,
                            (mcfint)coords->y + deltax + targetaddy,
                            (mcfint)coords->width,
                            (mcfint)coords->height,
                            labelproperties->alignment,
                            labelproperties->paddingX,
                            labelproperties->paddingY
                        );
                    }
                    graphics->draw_text(
                        targetwin,
                        drawCtx,
                        info,
                        labelproperties->fontColor[shiftstate][state],
                        label,
                        (mcfint)coords->x + targetaddx,
                        (mcfint)coords->y + targetaddy,
                        (mcfint)coords->width,
                        (mcfint)coords->height,
                        labelproperties->alignment,
                        labelproperties->paddingX,
                        labelproperties->paddingY
                    );
                }
            }
        }
    }

    return TRUE;
}

/**
* Draws window's background using software
* @remark
*/
mcfboolean
CMCFUIBuilder::draw_window_bg_by_sw(const mcfwindow window, const mcfdrawctx drawCtx, const McfSize size,
                                    const mcfdouble lineWidth, const McfColor lineColor, const McfColor fillColor)
{
    MCF_DEBUG();
    mcf_assert_return_false(window);
    mcf_assert_return_false(drawCtx);

    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFGraphics *graphics = CMCFGraphics::get_instance();

    if(graphics && windows) {
        /* If the target window is virtual window, let's draw it on the base window */
        mcfwindow targetwin = window;
        McfWindowContext *winctx = windows->get_window_context(window, FALSE);
        if(winctx->isVirtual) {
            targetwin = windows->get_base_window();
        }

        graphics->draw_rectangle(targetwin, drawCtx, 0, 0, size.width, size.height, lineWidth, lineColor, TRUE, fillColor);
    }

    return TRUE;
}

/**
 * Draws a button using software
 * @remark draw_button
 */
mcfboolean
CMCFUIBuilder::draw_button_bg_by_sw(const mcfwindow window, const mcfdrawctx drawCtx, const mcf16 keyIdx, const MCFButtonState state)
{
    MCF_DEBUG();

    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    const McfLayoutKeyCoordination* coords = cache->get_cur_layout_key_coordinate(window, keyIdx);

    mcf_assert_return_false(window);
    mcf_assert_return_false(drawCtx);
    mcf_assert_return_false(coords);

    mcf_assert_return_false(state >= BUTTON_STATE_NORMAL && state < MCF_BUTTON_STATE_MAX);

    mcfdouble lineWidth = mcf_swbutton_style[mcf_default_configure.swBtnStyleIdx].lineWidth[state];
    McfColor &lineColor = mcf_swbutton_style[mcf_default_configure.swBtnStyleIdx].lineColor[state];
    McfColor &bgColor = mcf_swbutton_style[mcf_default_configure.swBtnStyleIdx].bgColor[state];
    mcfdouble lineCurve = mcf_swbutton_style[mcf_default_configure.swBtnStyleIdx].lineCurve;
    mcffloat bgAlpha = mcf_swbutton_style[mcf_default_configure.swBtnStyleIdx].bgAlpha;

    /*if(g_key_spacing_off) {
        mGwes->mGrps->draw_rectangle(window,
            drawCtx,
            (mcfint)coords->x - (mcfint)coords->addHitLeft,
            (mcfint)coords->y - (mcfint)coords->addHitTop,
            (mcfint)coords->width + (mcfint)coords->addHitLeft + (mcfint)coords->addHitRight,
            (mcfint)coords->height + (mcfint)coords->addHitTop + (mcfint)coords->addHitBottom,
            lineWidth,
            lineColor,
            TRUE,
            bgColor,
            lineCurve,
            bgAlpha);
    } else {*/
        mGwes->mGrps->draw_rectangle(window,
                                     drawCtx,
                                     coords->x,
                                     coords->y,
                                     coords->width,
                                     coords->height,
                                     lineWidth,
                                     lineColor,
                                     TRUE,
                                     bgColor,
                                     lineCurve,
                                     bgAlpha);
    //}
    return TRUE;
}

/**
 * Draws a button using the set image
 * @remark draw_button
 */
mcfboolean
CMCFUIBuilder::draw_button_bg_by_img(const mcfwindow window, const mcfdrawctx drawCtx,const mcf16 keyIdx, const MCFButtonState state, const mcfboolean fShift)
{
    MCF_DEBUG();

    CMCFContext *context = CMCFContext::get_instance();
    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFGraphics *graphics = CMCFGraphics::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    const McfLayoutKeyCoordination* coordination = cache->get_cur_layout_key_coordinate(window, keyIdx);
    const McfLayoutKeyProperties* properties = cache->get_cur_layout_key_properties(window, keyIdx);

    mcf_assert_return_false(window);
    mcf_assert_return_false(drawCtx);

    mcf_assert_return_false(state >= BUTTON_STATE_NORMAL && state < MCF_BUTTON_STATE_MAX);

    mcfchar retPath[_POSIX_PATH_MAX] = {0,};

    if(context && graphics && cache && coordination && properties) {
        mcfboolean pathComposed = FALSE;
        /* Check if we need to decorate the button's drag state */
        //if(context->get_cur_drag_state(context->get_last_touch_device_id()) != MCF_DRAG_STATE_NONE &&
        if(context->get_cur_key_modifier(context->get_last_touch_device_id()) != KEY_MODIFIER_NONE &&
            context->get_cur_pressed_window(context->get_last_touch_device_id()) == window && 
            context->get_cur_pressed_key(context->get_last_touch_device_id()) == keyIdx &&
            properties->modifierDecorationId) {
                mcfchar *szDecorationBgImgPath = NULL;
                const McfModifierDecoration *decoration = NULL;
                if(mcf_check_arrindex(properties->modifierDecorationId, 
                    sizeof(mcf_modifier_decoration) / sizeof(McfModifierDecoration))) {
                    decoration = &(mcf_modifier_decoration[properties->modifierDecorationId]);
                }
                if(decoration) {
                    mcfshort display = context->get_display();
                    if(!mcf_check_arrindex(display, MCFDISPLAY_MAX)) display = 0;
                    MCFKeyModifier modifier = context->get_cur_key_modifier(context->get_last_touch_device_id());
                    if(!mcf_check_arrindex(modifier, KEY_MODIFIER_MAX)) modifier = KEY_MODIFIER_NONE;
                    szDecorationBgImgPath = decoration->bgImgPath[display][modifier];
                    /*mcfshort dragstate = context->get_cur_drag_state(context->get_last_touch_device_id());
                    if(!mcf_check_arrindex(dragstate, MCF_DRAG_STATE_MAX)) dragstate = 0;
                    szDecorationBgImgPath = decoration->bgImgPath[display][dragstate];*/
                }
                if(szDecorationBgImgPath) {
                    if(strlen(szDecorationBgImgPath) > 0) {
                        mUtils->get_composed_path(retPath, szDecorationBgImgPath);
                        pathComposed = TRUE;
                    }
                }
        }
        if(!pathComposed) {
            mUtils->get_composed_path(retPath, properties->bgImgPath[fShift][state]);
        }

        /* If the target window is virtual window, let's draw it on the base window */
        mcfint targetx = coordination->x;
        mcfint targety = coordination->y;
        mcfwindow targetwin = window;
        McfWindowContext *winctx = windows->get_window_context(window, FALSE);
        if(winctx->isVirtual) {
            McfWindowContext *basectx = windows->get_window_context(windows->get_base_window(), FALSE);
            if(basectx) {
                targetwin = windows->get_base_window();
                targetx += winctx->x - basectx->x;
                targety += winctx->y - basectx->y;
            }
        }

        /*if(g_key_spacing_off) {
            mGwes->mGrps->draw_image(
                window,
                drawCtx,
                retPath,
                (mcfint)coordination->x - (mcfint)coordination->addHitLeft,
                (mcfint)coordination->y - (mcfint)coordination->addHitTop,
                (mcfint)coordination->width + (mcfint)coordination->addHitLeft + (mcfint)coordination->addHitRight,
                (mcfint)coordination->height + (mcfint)coordination->addHitTop + (mcfint)coordination->addHitBottom
                );
        } else {*/
            graphics->draw_image(
                targetwin,
                drawCtx,
                retPath,
                (mcfint)targetx,
                (mcfint)targety,
                (mcfint)coordination->width,
                (mcfint)coordination->height
                );
        //}
    }

    return TRUE;
}

/**
 * Draws a button using the set layout image
 * @remark draw_button
 */
mcfboolean
CMCFUIBuilder::draw_button_bg_by_layoutimg(const mcfwindow window, const mcfdrawctx drawCtx, const mcf16 keyIdx, const MCFButtonState state, const mcfboolean fShift)
{
    MCF_DEBUG();

    CMCFContext *context = CMCFContext::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    const McfLayout* layout = cache->get_cur_layout(window);
    const McfLayoutKeyCoordination* coordination = cache->get_cur_layout_key_coordinate(window, keyIdx);
    const McfLayoutKeyProperties* properties = cache->get_cur_layout_key_properties(window, keyIdx);

    mcf_assert_return_false(window);
    mcf_assert_return_false(drawCtx);

    mcf_assert_return_false(state >= BUTTON_STATE_NORMAL && state < MCF_BUTTON_STATE_MAX);

    CMCFWindows *windows = CMCFWindows::get_instance();
    McfWindowContext *winctx = windows->get_window_context(window, FALSE);

    mcfchar retPath[_POSIX_PATH_MAX] = {0,};
    if(context && cache && coordination && properties && winctx) {
        mcfboolean pathComposed = FALSE;
        /* Check if we need to decorate the button's drag state */
        //if(context->get_cur_drag_state(context->get_last_touch_device_id()) != MCF_DRAG_STATE_NONE &&
        if(context->get_cur_key_modifier(context->get_last_touch_device_id()) != KEY_MODIFIER_NONE &&
            context->get_cur_pressed_window(context->get_last_touch_device_id()) == window && 
            context->get_cur_pressed_key(context->get_last_touch_device_id()) == keyIdx &&
            properties->modifierDecorationId) {
                mcfchar *szDecorationBgImgPath = NULL;
                const McfModifierDecoration *decoration = NULL;
                if(mcf_check_arrindex(properties->modifierDecorationId, 
                    sizeof(mcf_modifier_decoration) / sizeof(McfModifierDecoration ))) {
                        decoration = &(mcf_modifier_decoration[properties->modifierDecorationId]);
                }
                if(decoration) {
                    mcfshort display = context->get_display();
                    if(!mcf_check_arrindex(display, MCFDISPLAY_MAX)) display = 0;
                    MCFKeyModifier modifier = context->get_cur_key_modifier(context->get_last_touch_device_id());
                    if(!mcf_check_arrindex(modifier, KEY_MODIFIER_MAX)) modifier = KEY_MODIFIER_NONE;
                    szDecorationBgImgPath = decoration->bgImgPath[display][modifier];
                    /*mcfshort dragstate = context->get_cur_drag_state(context->get_last_touch_device_id());
                    if(!mcf_check_arrindex(dragstate, MCF_DRAG_STATE_MAX)) dragstate = 0;
                    szDecorationBgImgPath = decoration->bgImgPath[display][dragstate];*/
                }
                if(szDecorationBgImgPath) {
                    if(strlen(szDecorationBgImgPath) > 0) {
                        mUtils->get_composed_path(retPath, szDecorationBgImgPath);
                        pathComposed = TRUE;
                    }
                }
        }
        if(!pathComposed) {
            mUtils->get_composed_path(retPath, layout->imgPath[state]);
        }
        /*if(g_key_spacing_off) {
            mGwes->mGrps->draw_image(
                window,
                drawCtx,
                retPath,
                (mcfint)coordination->x - (mcfint)coordination->addHitLeft,
                (mcfint)coordination->y - (mcfint)coordination->addHitTop,
                (mcfint)coordination->width + (mcfint)coordination->addHitLeft + (mcfint)coordination->addHitRight,
                (mcfint)coordination->height + (mcfint)coordination->addHitTop + (mcfint)coordination->addHitBottom,
                winctx->imgOffsetx + (mcfint)coordination->x - (mcfint)coordination->addHitLeft,
                winctx->imgOffsety + (mcfint)coordination->y - (mcfint)coordination->addHitTop,
                (mcfint)coordination->width + (mcfint)coordination->addHitLeft + (mcfint)coordination->addHitRight,
                (mcfint)coordination->height + (mcfint)coordination->addHitTop + (mcfint)coordination->addHitBottom,
                TRUE
                );
        } else {*/
            mcfint destX = coordination->x;
            mcfint destY = coordination->y;
            if(winctx->isVirtual) {
                McfWindowContext *basectx = windows->get_window_context(windows->get_base_window());
                if(basectx) {
                    destX += (winctx->x - basectx->x);
                    destY += (winctx->y - basectx->y);
                }
            }

            mGwes->mGrps->draw_image(
                window,
                drawCtx,
                retPath,
                destX,
                destY,
                (mcfint)coordination->width,
                (mcfint)coordination->height,
                winctx->imgOffsetx + (mcfint)coordination->x,
                winctx->imgOffsety + (mcfint)coordination->y,
                (mcfint)coordination->width,
                (mcfint)coordination->height,
                TRUE
            );
        //}
    }
    return TRUE;
}

/**
 * Shows the magnifier window
 */
mcfboolean
CMCFUIBuilder::show_magnifier(const mcfwindow window, mcfdrawctx drawCtx)
{
    MCF_DEBUG();
    mcf_assert_return_false(window);

    CMCFUtils *utils = CMCFUtils::get_instance();
    CMCFContext *context = CMCFContext::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    mcfwindow pressedWnd = context->get_cur_pressed_window(context->get_last_touch_device_id());
    mcf8 pressedKey = context->get_cur_pressed_key(context->get_last_touch_device_id());

    /* Due to the explicit delay on hiding mangnifier window, there is a case pressed key has been already reset */
    if (pressedKey == NOT_USED) {
        pressedWnd = context->get_prev_pressed_window(context->get_last_touch_device_id());
        pressedKey = context->get_prev_pressed_key(context->get_last_touch_device_id());
    }

    if (pressedKey == NOT_USED || pressedKey > MAX_KEY) {
        //utils->log("show_magnifier pressedKey == NOT_USED || pressedKey > MAX_KEY \n");
        return TRUE;
    }

    CMCFActionState *state = CMCFActionState::get_instance();
    CMCFWindows *windows = CMCFWindows::get_instance();
    const McfLayout *layout = cache->get_cur_layout(windows->get_base_window());
    const McfLayoutKeyConfigure *configure = cache->get_cur_layout_key_configure(windows->get_base_window(), pressedKey);

    McfLayoutKeyProperties* properties = cache->get_cur_layout_key_properties(pressedWnd, pressedKey);
    McfButtonContext* btncontext = cache->get_cur_button_context(pressedWnd, pressedKey);
    MCFShiftState shiftidx = context->get_shift_state();
    if(shiftidx < 0 || shiftidx >= MCF_SHIFT_STATE_MAX) shiftidx = MCF_SHIFT_STATE_OFF;

    /* Do not show if current layout does not allow magnifier */
    if (!(layout->fUseMagnifierWnd)) {
        if(utils) {
            utils->log("show_magnifier !(layout->fUseMagnifierWnd \n");
        }
        return FALSE;
    }
    if (configure && properties) {
        /* Some key types do not use the magnifier window */
        if ((configure->keyType == KEY_TYPE_CONTROL && properties->keyEvent[0][0] != MVK_space  && properties->keyEvent[0][0] != MVK_BackSpace) ||
                (configure->keyType == KEY_TYPE_SYMBOL && strlen(properties->label[0][0]) == 0) || /* For the case of emoticons */
                configure->keyType == KEY_TYPE_MODECHANGE ||
                configure->keyType == KEY_TYPE_NONE ||
                configure->buttonType == BUTTON_TYPE_ROTATION) {
                    if(utils) {
                        utils->log("show_magnifier configure->keyType == KEY_TYPE_CONTROL \n");
                    }
            return FALSE;
        }
        /* FIXME : workaround for not showing magnifier for recent symbols */
        /* Do not show if there's nothing to show */
        const char *targetstr = properties->keyValue[shiftidx][btncontext->multikeyIdx];
        if(state->get_cur_action_state() == ACTION_STATE_BASE_LONGKEY || 
            state->get_cur_action_state() == ACTION_STATE_POPUP_LONGKEY ) {
                targetstr = properties->longKeyValue;
        }
        const mcfchar* customstr = NULL;
        for(mcfint labelIdx = 0;labelIdx < MAX_SIZE_OF_LABEL_FOR_ONE && !customstr;labelIdx++) {
            const mcfchar *tempstr = context->get_custom_magnifier_label(context->get_last_touch_device_id(), labelIdx);
            if(tempstr) {
                customstr = tempstr;
            }
        }
        if(customstr) {
            targetstr = customstr;
        }
        if (targetstr == NULL) {
            if(utils) {
                utils->log("show_magnifier properties->keyValue[fShift][btncontext->multikeyIdx] == NULL \n");
            }
            return FALSE;
        } else if (strlen(targetstr) == 0) {
            if(utils) {
                utils->log("show_magnifier properties->keyValue[fShift][btncontext->multikeyIdx]) == 0 \n");
            }
            return FALSE;
        }
    }

#if 0
    McfPoint pos = {0,};
    /* calculates x position to be set */
    pos.x = (coordination->x + (coordination->width / 2)) - (utils->get_scale_x(mcf_magnifier_configure.width) / 2);

    /* calculates y position to be set */
    mcfint scnWidth, scnHeight;
    utils->get_screen_resolution(&scnWidth, &scnHeight);
    pos.y = (scnHeight - layout->height) + coordination->y - utils->get_scale_y(mcf_magnifier_configure.height);
    windows->move_window(windows->get_magnifier_window(), pos.x, pos.y);
#endif

    mcfchar retPath[_POSIX_PATH_MAX] = {0,};
    mcffloat scale_rate_x, scale_rate_y;
    if(layout->displayType == MCFDISPLAY_PORTRAIT) {
        scale_rate_x = mUtils->get_scale_rate_x();
        scale_rate_y = mUtils->get_scale_rate_y();
    } else {
        scale_rate_x = mUtils->get_scale_rate_y();
        scale_rate_y = mUtils->get_scale_rate_x();
    }
    if(state->get_cur_action_state() == ACTION_STATE_BASE_LONGKEY) {
        mUtils->get_composed_path(retPath, mcf_magnifier_configure.bgLongkeyImgPath);
        mGwes->mGrps->draw_image(window, drawCtx, retPath, 0, 0, 
            mcf_magnifier_configure.width, mcf_magnifier_configure.height);
    } else {
        if(context->get_shift_state() == MCF_SHIFT_STATE_LOCK) {
            mUtils->get_composed_path(retPath, mcf_magnifier_configure.bgShiftLockImgPath);
            mGwes->mGrps->draw_image(window, drawCtx, retPath, 0, 0, 
                mcf_magnifier_configure.width, mcf_magnifier_configure.height);
        } else if(context->get_shift_state() == MCF_SHIFT_STATE_ON) {
            mUtils->get_composed_path(retPath, mcf_magnifier_configure.bgShiftImgPath);
            mGwes->mGrps->draw_image(window, drawCtx, retPath, 0, 0, 
                mcf_magnifier_configure.width, mcf_magnifier_configure.height);
        } else {
            mUtils->get_composed_path(retPath, mcf_magnifier_configure.bgImgPath);
            mGwes->mGrps->draw_image(window, drawCtx, retPath, 0, 0, 
                mcf_magnifier_configure.width, mcf_magnifier_configure.height);
        }
    }

    if (properties) {
        mcfboolean ended = FALSE;
        for(int loop = 0;loop < MAX_SIZE_OF_LABEL_FOR_ONE && !ended;loop++) {
            if(mcf_magnifier_configure.labelProp[loop].fValid) {
                MCFShiftState shiftidx = context->get_shift_state();
                if(shiftidx < 0 || shiftidx >= MCF_SHIFT_STATE_MAX) shiftidx = MCF_SHIFT_STATE_OFF;
                if(mcf_magnifier_configure.fShowShiftLabel) {
                    shiftidx = MCF_SHIFT_STATE_ON;
                }
                if(configure->fUseLongKeyMagnifier && state->get_cur_action_state() == ACTION_STATE_BASE_LONGKEY ||
                    state->get_cur_action_state() == ACTION_STATE_POPUP_LONGKEY) {
                        const mcfchar* targetstr = properties->longKeyValue;
                        const mcfchar* customstr = context->get_custom_magnifier_label(context->get_last_touch_device_id(), loop);
                        if(customstr) {
                            if(properties->longKeyValue == NULL) {
                                targetstr = customstr;
                            } else if(strlen(properties->longKeyValue) == 0) {
                                targetstr = customstr;
                            } else if(strcmp(properties->longKeyValue, " ") == 0) {
                                targetstr = customstr;
                            }
                            draw_magnifier_label(window, drawCtx, loop, targetstr);
                        } else if(loop == 0) {
                            draw_magnifier_label(window, drawCtx, 0, targetstr);
                        }
                } else {
                    const mcfchar* targetstr = NULL;
                    const mcfchar* customstr = context->get_custom_magnifier_label(context->get_last_touch_device_id(), loop);
                    if(customstr) {
                        targetstr = customstr;
                    } else if(properties->magnifierLabel[shiftidx][loop]) {
                        targetstr = properties->magnifierLabel[shiftidx][loop];
                    } else if(loop == 0) {
                        /* Don't display sublabels of each buttons in magnifier window - this policy can be changed, but for now */
                        targetstr = properties->label[shiftidx][btncontext->multikeyIdx];
                    }
                    if(targetstr) {
                        draw_magnifier_label(window, drawCtx, loop, targetstr);
                    }
                }
            } else {
                ended = TRUE;
            }
        }
    }

    return TRUE;

}


/**
 * Draws labels on the rectangle of the magnifier window
 * @remark show_magnifier
 */
mcfboolean
CMCFUIBuilder::draw_magnifier_label(const mcfwindow window, const mcfdrawctx drawCtx, const mcf16 labelIdx, const mcfchar* label)
{
    MCF_DEBUG();
    mcf_assert_return_false(window);
    mcf_assert_return_false(drawCtx);

    CMCFUtils *utils = CMCFUtils::get_instance();
    CMCFWindows *windows = CMCFWindows::get_instance();
    CMCFResourceCache *cache = CMCFResourceCache::get_instance();
    CMCFContext *context = CMCFContext::get_instance();
    CMCFGraphics *graphics = CMCFGraphics::get_instance();

    if(utils && windows && cache && context) {
        if(mcf_check_arrindex(labelIdx, MAX_SIZE_OF_LABEL_FOR_ONE)) {
            McfFontInfo info;
            strncpy(info.fontname, mcf_magnifier_configure.labelProp[labelIdx].fontName, MAX_FONT_NAME_LEN - 1);
            info.fontname[MAX_FONT_NAME_LEN - 1] = '\0';
            info.fontsize = mcf_magnifier_configure.labelProp[labelIdx].fontSize;
            info.isBold = info.isItalic = true;

            const McfLayout *layout = cache->get_cur_layout(windows->get_base_window());

            MCFShiftState shiftstate = context->get_shift_state();
            if(mcf_check_arrindex(shiftstate, MCF_SHIFT_STATE_MAX)) {
                graphics->draw_text(
                    window,
                    drawCtx,
                    info,
                    mcf_magnifier_configure.labelProp[labelIdx].fontColor[shiftstate][BUTTON_STATE_NORMAL],
                    label,
                    mcf_magnifier_configure.labelAreaRect.left,
                    mcf_magnifier_configure.labelAreaRect.top,
                    mcf_magnifier_configure.labelAreaRect.right,
                    mcf_magnifier_configure.labelAreaRect.bottom,
                    mcf_magnifier_configure.labelProp[labelIdx].alignment,
                    mcf_magnifier_configure.labelProp[labelIdx].paddingX,
                    mcf_magnifier_configure.labelProp[labelIdx].paddingY
                );
            }
        }
    }
    return TRUE;
}
