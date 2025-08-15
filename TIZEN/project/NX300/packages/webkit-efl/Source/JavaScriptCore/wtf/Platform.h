/*
 * Copyright (C) 2006, 2007, 2008, 2009 Apple Inc. All rights reserved.
 * Copyright (C) 2007-2009 Torch Mobile, Inc.
 * Copyright (C) 2010, 2011 Research In Motion Limited. All rights reserved.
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

#ifndef WTF_Platform_h
#define WTF_Platform_h

/* Include compiler specific macros */
#include "Compiler.h"

/* ==== PLATFORM handles OS, operating environment, graphics API, and
   CPU. This macro will be phased out in favor of platform adaptation
   macros, policy decision macros, and top-level port definitions. ==== */
#define PLATFORM(WTF_FEATURE) (defined WTF_PLATFORM_##WTF_FEATURE  && WTF_PLATFORM_##WTF_FEATURE)


/* ==== Platform adaptation macros: these describe properties of the target environment. ==== */

/* CPU() - the target CPU architecture */
#define CPU(WTF_FEATURE) (defined WTF_CPU_##WTF_FEATURE  && WTF_CPU_##WTF_FEATURE)
/* HAVE() - specific system features (headers, functions or similar) that are present or not */
#define HAVE(WTF_FEATURE) (defined HAVE_##WTF_FEATURE  && HAVE_##WTF_FEATURE)
/* OS() - underlying operating system; only to be used for mandated low-level services like 
   virtual memory, not to choose a GUI toolkit */
#define OS(WTF_FEATURE) (defined WTF_OS_##WTF_FEATURE  && WTF_OS_##WTF_FEATURE)


/* ==== Policy decision macros: these define policy choices for a particular port. ==== */

/* USE() - use a particular third-party library or optional OS service */
#define USE(WTF_FEATURE) (defined WTF_USE_##WTF_FEATURE  && WTF_USE_##WTF_FEATURE)
/* ENABLE() - turn on a specific feature of WebKit */
#define ENABLE(WTF_FEATURE) (defined ENABLE_##WTF_FEATURE  && ENABLE_##WTF_FEATURE)

/* Samsung Platforms */
#if OS(TIZEN)

/* API extensions */
#define ENABLE_TIZEN_EFL_EXT_API 1 /* Gyuyoung Kim : Add new APIs for EFL Port */
#define ENABLE_TIZEN_JS_EXT_API 1 /* Gyuyoung Kim: Add new APIs for JS */
#define ENABLE_TIZEN_JS_PERMISSION_CHECKER 1 /* Bartlomiej Grzelewski : */
#define ENABLE_TIZEN_XMLHTTPREQUEST_SECURITY 1 /* Bartlomiej Grzelewski : Enable control of xmlhttprequest call.*/

/* EWK patches */
#define ENABLE_TIZEN_DEVICE_ORIENTATION 1 /* Ryuan Choi : feature for device orientation */
#define ENABLE_TIZEN_ISF_PORT 1 /* Michal Pakula : feature for integrating the EditorClient Port with TIZEN2.0 ISF */
#define ENABLE_TIZEN_TEXT_SELECTION 1 /* Enumi Lee : */
#define ENABLE_TIZEN_SELECT_TEXT_FROM_RECTANGLE 1 /* Piotr Roguski : selecting text from rectangle for eBook reader */
#define ENABLE_TIZEN_PARAGRAPH_SELECTION 1 /* Grzegorz Czajkowski, Kamil Blank : Paragraph selection API, it doesn't draw anything on WebKit's context just returns needed information */
#define ENABLE_TIZEN_PASSWORD_MANAGER 1 /* Grzegorz Czajkowski : */
#define ENABLE_TIZEN_SMART_ZOOM 1 /* Jeongah Park : */
#define ENABLE_TIZEN_FIRST_PAINT_NOTI 1 /* JungJik Lee : */
#define ENABLE_TIZEN_SMART_FOCUSING 1 /* Changhyup Jwa : */
#define ENABLE_TIZEN_SMART_FOCUSING_FOR_HIT_TEST 1 /* Grzegorz Czajkowski: */
#define ENABLE_TIZEN_EDITOR_COMMAND 1 /* taesik cho : feature for supporting Composer using webkit*/
#if ENABLE(TIZEN_SMART_FOCUSING_FOR_HIT_TEST) && !ENABLE(TIZEN_SMART_FOCUSING)
#error "TIZEN_SMART_FOCUSING_FOR_HIT_TEST requires TIZEN_SMART_FOCUSING"
#endif
#define ENABLE_TIZEN_WEBKIT_PASTEBOARD 1 /* Michał Pakuła, Eunmi Lee : Pasteboard implementation for WK1 and WK2. */
#define ENABLE_TIZEN_CSS_OVERFLOW_SCROLL 0 /* Jaehun Lim : div scroll support for WRT */
#define ENABLE_TIZEN_MEMORY_CONTROLLER 1 /* Krzysztof Czech : */
#define ENABLE_TIZEN_SUPPORT_RSS_LINK_PARSING 1 /* Jaesick Chang, Ryuan Choi (WebKit1), KueHwan Sihn, Eunmi Lee (WebKit2): RSS Link Parsing patches */
#define ENABLE_TIZEN_EDITABLE_LINK_ACTIVE_SET 1 /* Who is owner ? */
#define ENABLE_TIZEN_READER 1 /* Changhyup Jwa : Reader feature */
#define ENABLE_TIZEN_TEXT_ENCODING 1 /* Łukasz Ślachciak : */
#define ENABLE_TIZEN_DROPDOWN_SUPPORT 1 /* Gyuyoung Kim : */
#define ENABLE_TIZEN_GLES_ZERO_COPY 1 /* KwangHyuk : */
#define ENABLE_TIZEN_WEAK_ZOOM_VIEWPORT 1 /* JungJik Lee */
#define ENABLE_TIZEN_TEXT_CARET_HANDLING 1 /* Michał Pakuła : enables two methods for getting and setting text caret position in editable fields */
#define ENABLE_TIZEN_TEXT_CARET_HANDLING_WK2 1 /* Piotr Roguski : enables two methods for getting and setting text caret position in editable fields */
#define ENABLE_TIZEN_SUPPORT_INNERFRAME_FOR_HIT_TEST 1 /* Who is owner ? */
#define ENABLE_TIZEN_SCROLL_SCALED_POS_GET 1 /* Kamil Blank : */
#define ENABLE_TIZEN_CTBS_ZOOMING_FIX 1 /* Łukasz Ślachciak : */
#define ENABLE_TIZEN_CUSTOM_HEADERS 1 /* Who is owner ? */
#define ENABLE_TIZEN_CSS_FIXED_AS_ABSOLUTE 1 /* Kamil Blank : treat Fixed elements as Absolute ones */
#define ENABLE_TIZEN_WINDOW_CLOSE 1 /* Who is owner ? : send window,close event when JS window.close() gets called (by WebRuntime) */
#define ENABLE_TIZEN_PRE_RENDERING_FIX 1 /* JungJik Lee : recalculate amount of cols and rows on the matrix and pre-render optimization*/
#define ENABLE_TIZEN_PRE_RENDERING_ACTIVATED 1 /* Krzysztof Czech : activates pre rendering only when page loading has been finished*/
#define ENABLE_TIZEN_PRE_RENDERING_ENABLE 1 /* Krzysztof Czech, JungJik Lee :enable pre-rendering as a whole*/
#define ENABLE_TIZEN_NO_TILE_CREATION_OVER_THE_LIMIT 1 /* JungJik Lee : Prevent tile creation while zooming */
#define ENABLE_TIZEN_IMAGE_PASTE 1 /* Michał Pakuła : feature allowing paste images from file system into content editable via data uri scheme */
#define ENABLE_TIZEN_VIEW_ACTIVE_SET 1 /* KwangHyuk : Enables calling ewk_view_active_set in the _ewk_view_smart_show/hide */
#define ENABLE_TIZEN_TILED_GLOBAL_CACHE_MANAGEMENT 1 /* Tomasz Morawski : Allows to controll size of allocated memory by all tailed view caches. */
#define ENABLE_TIZEN_TILED_CACHE_NEWIMP 1 /* JungJik Lee : Tiled unused cache new implementation */
#define ENABLE_TIZEN_CONTEXT_MENU 1 /* Gyuyoung Kim : Support Context Menu for WebKit1 EFL port. Current WebKit mainline doesn't support ENABLE_CONTEXT_MENU for EFL port */
#define ENABLE_TIZEN_BG_RECT_SUPPORT 1 /* JungJik Lee : To support background rectangle for the ewk_view */
#define ENABLE_TIZEN_HIT_TEST 1 /* Changhyup Jwa : Patch for TIZEN hit test. Kangil Han : Add attribute hash, image buffer and tag name to Ewk_Hit_Test data structure on hit test. */
#define ENABLE_TIZEN_NONEMPTY_LAYOUT 1 /* Ryuan Choi : Controls non empty layout */
#define EBABLE_TIZEN_TILE_SIZE_GET 1 /* JungJik Lee : Patch to support changable tile size */
#define ENABLE_TIZEN_ADD_DEFAULT_CACHE_SIZE_DEFINITION 1 /* Tomasz : add definition for default tile cache size */
#define ENABLE_TIZEN_DEFAULT_TILE_SIZE 1 /* JungJik Lee : Configure default tile size */
#define ENABLE_TIZEN_TILE_MATRIX_LIST 1 /* KwangHyuk : Tile matrix for each different zoom level */
#define ENABLE_TIZEN_ZOOM_CHECK_BEFORE_PAINTING 1 /* JungJik Lee : background color set for tiled view */
#define ENABLE_TIZEN_TILE_REUSE_ALREADY_CREATED 1 /* JungJik Lee : To reuse tiles already created without free operation */
#define ENABLE_TIZEN_ERROR_PAGE 1 /* Dongjae Kim : Not use webview's error page.*/
#define ENABLE_TIZEN_CREATE_FRAME_VIEW_ALWAYS 1 /* Kamil Blank DongJae Kim : Create FrameView Always*/
#define ENABLE_TIZEN_FIX_EMAIL_ONE_TILE_DISPLAY 1 /* Jungjik : Fixed email display only one tile area*/
#define ENABLE_TIZEN_CAIRO_USAGE_ON_DEMAND 0 /* KwangHyuk : Ewk_Tile doesn't keep cairo related field, This would be 0 for the time being */
#define ENABLE_TIZEN_REUSE_BIGGER_ZOOM_FIRST 1 /* JungJik Lee : To keep tiles for smallest zoom level as long as possible */
#define ENABLE_TIZEN_TILE_ADD_PAINTED_STATE 1 /* Eunsol Park : Add tile painted state */
#define ENABLE_TIZEN_PRE_RENDER_TILES_CREATED_AFTER_SCROLL 1 /* JungJik Lee : patch to pre-render empty tiles created by selective render */
#define ENABLE_TIZEN_ADD_VIEW_CLEAR 1 /* Eunsol Park : Patch to clear view when non empty layout*/
#define ENABLE_TIZEN_DBSPACE_PATH 1 /* Jaehun Lim : Set the TIZEN's default database directory */
#define ENABLE_TIZEN_POLICY_DECISION 1 /* Gyuyoung Kim : decide policy for content download */
#define ENABLE_TIZEN_ENCODING_DETECTOR_TRUE 1 /* Ryuan Choi : we want to use encoding detector as default */
#define ENABLE_TIZEN_FIX_MESH_TILE_ISSUE 1 /* JungJik Lee : tile mesh issue fix */
#define ENABLE_TIZEN_WEAK_SCROLL 1 /* Kamil Blank : Weak scroll */
#define ENABLE_TIZEN_ORIGIN_DEL_FOR_APPCACHE 1 /* Donggwan Kim : Delete origin for ApplicationCache */
#define ENABLE_TIZEN_ORIGIN_DEL_FOR_WEBSTORAGE 1 /* Donggwan Kim : Delete origin for WebStorage */
#define ENABLE_TIZEN_REMOVE_ONE_REMAIN_TILE 1 /* JungJik Lee : Remove warning on one tile remained */
#define ENABLE_TIZEN_DOM_TIMER_MIN_INTERVAL_SET 1 /* Gyuyoung Kim : Set minimum interval for DOMTimer */
#define ENABLE_TIZEN_VIEW_TYPE_CHECK 1 /* JungJik Lee : Prevent single_view from accessing ewk_tiled_backing_store */
#define ENABLE_TIZEN_RECORDING_SURFACE 0 /* Hyeonji Kim : enable recording surface */
#define ENABLE_TIZEN_SKIP_MOVING_WHILE_WEAK_ZOOMING 1 /* JungJik Lee : Skipping reposition of tiles while weak zooming */
#define ENABLE_TIZEN_SINGLE_BACKINGSTORE_ISSUE_WITH_ZOOM 1 /*Krzysztof Czech: making sure x,y dimensions are not less the 0, prevents dirty rect's appearing */
#define ENABLE_TIZEN_PAGE_CACHE 1 /* DongJae KIM : Enable EFL Page Cache */
#define ENABLE_TIZEN_LOADING_STATE_CHECK 1  /* Sungman Kim :  Check loading state  */
#define ENABLE_TIZEN_CONTENTS_SET 1  /* Sungman Kim : Add  contents set api */
#define ENABLE_TIZEN_PRE_RENDERING_ADVANCE 1 /* JungJik Lee : Calculate drawing time per tile and adopt the value while pre-rendering */
#define ENABLE_TIZEN_REMOVE_CHILD_AFTER_FRAME_INIT_FAIL 1 /* Sungman Kim : fixed crash issue occurred after subframe init fail */
#define ENABLE_TIZEN_VIEWPORT_POLICY 1 /* Gyuyoung Kim : Adjust Tizen layout viewport policy */
#define ENABLE_TIZEN_TILE_BASECODE 1 /* JungJik Lee : Tiled Backing Store Base Code */
#define ENABLE_TIZEN_LABEL_OVER_INPUTFIELD_FIX 1 /* KwangHyuk : For the case when both label and input field is overapping */
#define ENABLE_TIZEN_WEAK_ZOOM_POSITION 1 /* JungJik Lee : Make use of rounded zoom value in weak zoom and zoom over */
#define ENABLE_TIZEN_ON_LOADING_REQUESTED 1 /*Sungman Kim : Callback call for signal navigation_policy,decision,requested with navigation type*/
#define ENABLE_TIZEN_CACHE_CONTROL 1 /*Sungman Kim : Control cache enable or disable mode*/
/* ewk_frame_script_execute should return the string even even if the result is the object.
     because the object can be converted to the string using toString function.
     ex) When the result is DIV Element, it is converted "[object HTMLDivElement]" by toString function.
 */
#define ENABLE_TIZEN_RETURN_OBJECT_RESULT_FROM_EXECUTE_SCRIPT 1 /* Jongseok Yang */
#define ENABLE_TIZEN_REDUCES_REPAINTS_ON_ZOOM_SETTING 1 /* Krzysztof Czech : it reduces number of new repaints*/
#define ENABLE_TIZEN_BACKING_STORE_ROTATION_WITH_ZOOM_CHANGED_ISSUE 1 /* Krzysztof Czech : when zoom was less than one, repaint's values were wrong calculated*/
#define ENABLE_TIZEN_FIX_CREATE_DUPLICATE_MATRIX 1 /* JungJik Lee : Fix not to create duplicated matrix */
#define ENABLE_TIZEN_VIEWPORT_FAST_RENDERING 1 /* JungJik Lee : the backing store renders only viewport area first so it looks fast */
#define ENABLE_TIZEN_CONTENTS_SIZE_SET_ON_FLUSH 1 /* Byeongha Cho : prevent loss of content size after backing store flush. */
#define ENABLE_TIZEN_JS_API_FIX 1 /* Michał Pakuła : fixes for JS API functions which allow them to pass TETware tests. */

/* WebCore's patches */
#define ENABLE_TIZEN_SUPPORT_VIEWPORT 1 /* Gyuyoung Kim : */
#define ENABLE_TIZEN_VIEWPORT_ORIENTATION 1 /* Ryuan Choi : implement viewport orientation */
#define ENABLE_TIZEN_YOUTUBE_HD 1 /* Jaehun Lim : */
#define ENABLE_TIZEN_FOCUS_RING 1 /* Gyuyoung Kim, Grzegorz Czajkowski: tizen specific focus ring and to fill an area of focus ring */
#define ENABLE_TIZEN_CAIRO_SCALE_PATCH 1 /* This will be repalced with page scale */
#define ENABLE_TIZEN_MEMORY_SQUEEZE 0 /* Sangseok Lim : to reduce memory footprint */
#define ENABLE_TIZEN_MEDIA_QUERY 1 /* Gyuyoung Kim : to support resolution spec in media query*/
#define ENABLE_TIZEN_CERTIFICATE_HANDLING 1 /* Krzysztof Czech : support for certificate callback function set by UI */ /* DongJae KIM : Enable Patch*/
#define ENABLE_TIZEN_CSS_FIXED_FAST_PATH 1 /* Kamil Blank : to support CSS Fixed elements, checked only with disabled rendering suspendion*/
#define ENABLE_TIZEN_ELEMENT_CREATED_BY_PARSER_INFO_STORE 1 /* Who is owner ? : support storing info about element's creation: from parser or JS */
#define ENABLE_TIZEN_LOCAL_STORAGE_READ_ONLY_EXTENSION 1 /* Grzegorz Czajkowski : read-only extension to WebCore's local storage */
#define ENABLE_TIZEN_INSTALL_CONTENT 1 /* Gyuyoung Kim : Install image to file manager */
#define ENABLE_TIZEN_COPY_IMAGE_LOCATION 0 /* Grzegorz Czajkowski : TO REMOVE, committed in r104924, keeping for API and ABI compatibility */
#define ENABLE_TIZEN_DOWNLOAD_LINK_FILTER 1 /* Jaehun Lim : show download context menus for only http(s) and ftp(s) link */
#define ENABLE_TIZEN_EDITABLE_COPY_IMAGE 1 /* Michał Pakuła : added context menu items which allows to handle images in richly editable fields */
#define ENABLE_TIZEN_ROOT_INLINE_BOX_SELECTION_TOP 1 /* Kamil Blank : Fix for too high selection on bbc.co.uk, https://bugs.webkit.org/show_bug.cgi?id=65307 */

#define ENABLE_TIZEN_PREVENT_CRASH_OF_TOUCH_EVENTS 1 /* Who is owner ? : https://bugs.webkit.org/show_bug.cgi?id=40163 */
#define ENABLE_TIZEN_DECODER_AUTODETECTION_FAIL_DEFENCE 1 /* Jaesick Chang : */
#define ENABLE_TIZEN_PASSWORD_SHOW_PATCH 1 /* Michał Pakuła : patch that enables showing last entered character in password input field */
#define ENABLE_TIZEN_FIX_NULL_DOCUMENT 1 /* Krzysztof Czech : Patch that prevents using document's null pointer */
#define ENABLE_TIZEN_INPUT_TAG_SUPPORT 1 /* Eunjoong Jeon : Support input tag type - 1. Hint the input tag type to apps 2. Define appearence of each input tag type */
#define ENABLE_TIZEN_INPUT_TAG_EXTENSION 1 /* Yuni Jeong : For setting & getting focused input element value */
#define ENABLE_TIZEN_CONTEXT_MENU_TEMPORARY_FIX 1 /* Michał Pakuła : Temporary hack to prevent from crash when calling context menu on editable fiedld */
#define ENABLE_TIZEN_FORM_SUBMIT_SUPPORT 1 /* Gyuyoung Kim : fix a problem when form submits data to specific window */
#define ENABLE_TIZEN_SCROLL_ADDING_FIX 1 /* Kamil Blank : Fix for _ewk_view_scroll_add (pending repaints were wrongly updated) */
#define ENABLE_TIZEN_CONTEXT_MENU_SELECT 1 /* Michał Pakuła : Adds Select All and Select options to context menu */

#define ENABLE_TIZEN_DAILY_UPVERSIONING 1 /* Krzysztof Czech : Used for fixing building errors while doing daily upversioning, should be deleted before merging to master*/

#define ENABLE_TIZEN_GRAPHICSCONTEXT_COLLECT_REGION 1 /*KyungTae Kim : Collect clip regions in GraphicsContext for clipping in endTransparencyLayer */
#define ENABLE_TIZEN_FONTCACHE_DEPRECATED 1 /* JungJik Lee : Deprecate FontCachePurgePreventer Temporarily*/
#define ENABLE_TIZEN_SEARCH_FIELD_STYLE 1 /* Jaehun Lim : making search fields style-able */
#define ENABLE_TIZEN_RELOAD_CACHE_POLICY_PATCH 1 /*Sungman Kim : Set cache policy of initialRequest to ReloadIgnoringCacheData from browser reload*/
#define ENABLE_TIZEN_FIX_ABNORMAL_CAIRO_SURFACE 1 /* JungJik Lee : Too big size cairo surface created m.daum.net issue */
#define ENABLE_TIZEN_NOTIFICATION 1 /* Kihong Kwon : Temp patch for notification score in the html5test.com */
#define ENABLE_TIZEN_OFFSET_UPDATE 1 /* Tomasz Morawski : fix for scroll issue when slow path is used */
#define ENABLE_TIZEN_ADJUST_PATTERN_MATRIX 1 /*KyungTae Kim : Adjust pattern matrix of repeated images to align to dest pixel grid for fixing seam issues */
#define ENABLE_TIZEN_SUPPORT_WEBAPP_META_TAG 1 /* Jinwoo Song : Support Apple-Specific Meta Tags */

#if ENABLE(INDEXED_DATABASE)
#define ENABLE_TIZEN_INDEXED_DATABASE 1 /* DongGwan Kim : Support IndexedDB for JS bindings */
#endif

#if ENABLE(MEDIA_STREAM)
#define ENABLE_TIZEN_MEDIA_STREAM 1 /* DongGwan Kim : Support Media Stream */
#endif

#define ENABLE_TIZEN_ATLAS_IMAGE_BUG_FIX 1 /*KyungTae Kim : For fixing atlas image bug(when draw part of image, surrounding pixels were shown), using subSurface when draw part of image*/

#define ENABLE_TIZEN_SMART_CLASS_TYPE_STR 1 /* Jaehun Lim : Fix UG crash */
#define ENABLE_TIZEN_SET_RECT_ANTIALIAS_NONE 1 /*KyungTae Kim : Off the antialias of clip and fill for rect for fixing whiteline bug on unaligned rect*/
#define ENABLE_TIZEN_INFLATE_NONE_BLUR_SHADOW_AREA 1 /*KyungTae Kim : Enlarge the clipping area 1 pixel so that the fill does not bleed (due to antialiasing) if the context is transformed*/
#if USE(FREETYPE)
#define ENABLE_TIZEN_FT_EMBOLDEN_FOR_SYNTHETIC_BOLD 0 /*Younghwan Cho : Use freetype's 'embolden' instead of drawing twice for synthetic bold*/
#endif
#define ENABLE_TIZEN_NOT_CHECK_ROUNDED_BORDER_ALL_CLIPPED_OUT 1 /*KyungTae Kim : For fixing rounded rect border bug(borders on different tiles looks different), remove code for checking rounded rect border all clipped out and setting round to 0*/
#define ENABLE_TIZEN_ROUNDED_BORDER_CLIP_ANTIALIAS_ON 1 /*KyungTae Kim : On the antialias setting for a  convex polygon clip for a rounded rect. The antialias setting for rounded rects' borders must be ON because rounded rects painted with antialias on*/
#define ENABLE_TIZEN_NAVIGATOR_LANGUAGE_STR 1 /* Kihong Kwon : Modify return value from like a "ko-KR.UTF8" to "ko-KR" for "navigator.language". */
#define ENABLE_TIZEN_ALLOW_TEXT_ENCODING_DETECTION_ONLY_ONCE 1 /*Kangil Han : To fix text broken issue when reads local html file created by email application*/
#define ENABLE_TIZEN_FIX_SHOULD_AA_LINES_CONDITION 1 /*Younghwan Cho : Add some conditions for AA to draw box-lines */

/* EWK and WebCore's patches */
#define ENABLE_TIZEN_SELECTIVE_RENDERING 1 /* Tomasz Morawski : feature that allows to render tiles durring panning and zooming */
#define ENABLE_TIZEN_WEBCORE_SELECTIVE_RENDERING 1 /* Tomasz Morawski : feature that allows to delays decompression of images durring panning */
#if ENABLE(TIZEN_WEBCORE_SELECTIVE_RENDERING) && !ENABLE(TIZEN_SELECTIVE_RENDERING)
#error "TIZEN_WEBCORE_SELECTIVE_RENDERING requires TIZEN_SELECTIVE_RENDERING"
#endif

#define ENABLE_TIZEN_SHOULD_ALLOW_OPEN_URL 1 /* Tomasz Morawski : feature that allows application to decide if url sould be opened or not */


#define ENABLE_TIZEN_FIX_RSS_IMAGE_DISPLAY 1/* KwangHyuk : Image display error in RSS*/

#define ENABLE_TIZEN_ONSCROLL_EVENT_SUPPRESSION 1 /* SangSeok Lim: a feature that prevents DOM scroll events from firing during panning. instead if needed, at the end of panning, DOM scroll event will fire once for web site compatibility by ewk_frame_onscroll_event_generate */

#define ENABLE_TIZEN_AUTOFOCUS_BLOCK 1 /* Michał Pakuła : Feature that allows to block showing virtual keyboard when web page automatically focuses input field */

#define ENABLE_TIZEN_SCALEPAGE_SUPPORT 1 /* use scalePage instead of cairo scaling; Ryuan Choi <ryuan.choi@samsung.com> */
#define ENABLE_TIZEN_CONTEXTSHADOW_BLUR_NEON 0 /* use neon shadowblur function in ContextShadow.cpp <hyunki.baik@samsung.com> */
#define ENABLE_TIZEN_ON_AUTHENTICATION_REQUESTED 1 /* Sungman Kim : Implement to requested authentication signal handling method */
#define ENABLE_TIZEN_ON_WEB_DATA_RECEIVED 1 /* Sungman Kim : Feature that offer the received http header and mimetype data by callback set function */
#if !ENABLE(TIZEN_WEBKIT2)
#define ENABLE_TIZEN_ON_REDIRECTION_REQUESTED 1 /* Sungman Kim : Feature that offer the redirection header by callback set function */
#endif

/* Download Patches */
#define ENABLE_TIZEN_DOWNLOAD 1 /* Keunsoon Lee : */
#define ENABLE_TIZEN_DOWNLOAD_SUPPORT_SSL 1 /* Keunsoon Lee : */


/* Geolocation's patches */
#if ENABLE(GEOLOCATION)
#define ENABLE_TIZEN_GEOLOCATION 1 /* Gyuyoung Kim : */
#define ENABLE_TIZEN_GEOLOCATION_TIMEOUT_INCREASE 1 /* Gyuyoung Kim : Need to increase timeout time because slp gps's connection needs to wait about 45 sec */
#endif

#if ENABLE(FILE_SYSTEM)
#define ENABLE_TIZEN_FILE_SYSTEM 1 /* Dongwoo Im : */
#endif

/* Visibility's patches */
#if ENABLE(PAGE_VISIBILITY_API)
#define ENABLE_TIZEN_PAGE_VISIBILITY_API 1 /* Dongwoo Im : */
#endif

/* WebAudio API */
#if ENABLE(WEB_AUDIO)
#define ENABLE_TIZEN_WEB_AUDIO 1 /* Dongwoo Im : Enable or Disable Tizen WebAudio feature.*/
#endif

/* Fullscreen API patch*/
#if ENABLE(FULLSCREEN_API)
#define ENABLE_TIZEN_FULLSCREEN_API 1 /* Jinwoo Song: Enable Fullscreen API */
#endif

/* Search Provider API */
#define ENABLE_TIZEN_SEARCH_PROVIDER 0 /* Sanghyun Park: Enable Search Provider API */

/* Plugin Patches */
#define ENABLE_TIZEN_SUPPORT_PLUGINS 1 /* Mariusz Grzegorczyk : */
#define ENABLE_TIZEN_EVAS_OBJECT_PLUGIN 1 /* Mariusz Grzegorczyk : */
#define ENABLE_TIZEN_EVAS_OBJECT_PLUGIN_ORDER 0 /* Grzegorz Czajkowski: allow to set right order of evas objects based on z-order */
#define ENABLE_TIZEN_PLUGIN_PARENT_WINDOW 1 /* Mariusz Grzegorczyk : */
#define ENABLE_TIZEN_PLUGIN_WAITING_FOR_UPSTREAM 1 /* Keunsoon Lee: codes which are waiting for landed on upstream */
#if !ENABLE(TIZEN_WEBKIT2)
#define ENABLE_TIZEN_KEYGEN 1 /* Dongwoo Im : */
#define ENABLE_TIZEN_DYNAMIC_LOADED_PLUGINS 1 /* Grzegorz Czajkowski : */
#define ENABLE_TIZEN_ON_OFF_SPECIFIED_PLUGINS 1 /* Mariusz Grzegorczyk : */
#define ENABLE_TIZEN_RUN_PLUGINS_WITH_WRONG_OR_EMPTY_TYPE 1 /* Mariusz Grzegorczyk : */
#define ENABLE_TIZEN_PLUGIN_EXT 1 /* Mariusz Grzegorczyk : */
#define ENABLE_TIZEN_JSBRIDGE_PLUGIN 1 /* Bang Kwang Min */
#define ENABLE_TIZEN_SUPPORT_XEMBED 1 /* Bang Kwang Min */
/* Support for TIZEN WAC2.0 camera module */
#if ENABLE(TIZEN_WAC_CAMERA)
#define ENABLE_TIZEN_WAC_CAMERA_SUPPORT 1
#endif
#define ENABLE_TIZEN_PLUGIN_LOADING_FLOW 1 /* Grzegorz Czajkowski: new flow of loading plugins when requested library doesn't exist
                                            - missing plugin indicator is shown when plugins are enabled,
                                            - empty content is shown when plugins are disabled. */
#define ENABLE_TIZEN_REGISTER_CONTENT_HANDLER 1 /* Dongwoo Im : */
#endif

#if ENABLE(REGISTER_PROTOCOL_HANDLER)
#define ENABLE_TIZEN_REGISTER_PROTOCOL_HANDLER 1 /* Dongwoo Im : */
#endif

/* This macro is for block panning over plugins that returns true from NPP_HandleEvent,
    which means that all mouse events should go to plugin */
#define ENABLE_TIZEN_DONT_PAN_OVER_SOME_PLUGINS 1 /* Mariusz Grzegorczyk : */
#define ENABLE_TIZEN_MARK_PLUGIN_HANDLING_EVENTS 1 /* Mariusz Grzegorczyk : */

/*
 * Extend standard npapi NPNVariable.
 * Replace XEvents with XTNPEvents for tizen platform needs.
 */
#define ENABLE_TIZEN_NPAPI 1 /* Mariusz Grzegorczyk : */

/* Debugging Patch */
#define ENABLE_TIZEN_LOG 1 /* Gyuyoung Kim : */
#if ENABLE(TIZEN_LOG)
#define ENABLE_TIZEN_EWK_ERROR_LOG 1 /* JungJik Lee : Add log message for the error trace */
#define ERROR_DISABLED 0
#define LOG_DISABLED 0
#endif
#define ENABLE_TIZEN_DISPLAY_MESSAGE_TO_CONSOLE 1 /* SeokJu Kwon : Display console-messages for WebApps, Browser ... */

/* change MAX_CONNECTIONS_PER_HOST value 6 -> 12 */
/* enhanced network loading speed */
/* apply tunning value */
#define ENABLE_TIZEN_SESSION_CONNECTION_PER_HOST_TUNNING 1 /* Who is owner ? : */


/* Network Patches*/
#define ENABLE_TIZEN_SET_PROXY 1 /* Łukasz Ślachciak : */
/* macro which solve network delay when some of contents was blocked for a while
 - example) m.daum.net, m.paran.com
 - When one of request was blocked, progress looks stopped at 50~60%(but almost was loaded) */
#define ENABLE_TIZEN_NETWORK_DELAYED_RESOURCE_SOLVE 1 /* Łukasz Ślachciak : */
/* need to reset session when network device is changed.(3G->wifi, wifi->3G)
 * simple websites try to use previous socket which is binded previous network
 * device.
 */
#define ENABLE_TIZEN_SESSION_REQUEST_CANCEL 1 /* Who is owner ? : */

#if USE(SOUP)
/* enables ewk part of webkit soup cache */
#define ENABLE_TIZEN_SOUP_CACHE 1 /* Kwangtae Ko : */
/* handle status code 5xx after receiving HTTP body */
#define ENABLE_TIZEN_SOUP_HANDLE_STATUS_CODE_5XX_AFTER_RECEIVING_HTTP_BODY 1 /* changhyup Jwa : */
#endif
#define ENABLE_TIZEN_RESTARTED_CALLBACK_BUG_FIX 1 /*Sungman Kim : Resource handle ref count bug fix when restarted callback call*/

#define ENABLE_TIZEN_PERSISTENT_COOKIES_SQL 1 /* Kwangtae Ko : */

#define ENABLE_TIZEN_PAUSE_NETWORK 1 /* Gyuyoung Kim : */
#define ENABLE_TIZEN_HTTP_HEADER_REQUEST_APPEND 1 /* Gyuyoung Kim : */


/* Workaround Patches */
#define ENABLE_TIZEN_PREVENT_INCREMENTAL_IMAGE_RENDERING_WORKAROUND 1 /* Ryuan Choi : */
#define ENABLE_TIZEN_PREVENT_SCROLLER_IN_HTML_TAG 1 /* Ryuan Choi : */
/* fix for showing callendar on expedia site when frame flattening enabled */
#define ENABLE_TIZEN_EXPEDIA_CALENDAR_FIX 1
/* fix for "white background appears while page is changed" */
#define ENABLE_TIZEN_WHITE_LOADING_FIX 1
/* fix for _ewk_view_smart_del due to crash of paused JavaScript when exiting */
#define ENABLE_TIZEN_DESTROY_FIX 1
#define ENABLE_TIZEN_POPUP_FIX 1
/* fix for issue with old tiles being visible after layout size change (e.g. after screen orientation change) */
#define ENABLE_TIZEN_CLEAN_AFTER_RELAYOUT_FIX 1 /* JungJik Lee : */
/* fix for issue with non-updated tiles after contents resize*/
#define ENABLE_TIZEN_CTBS_UPDATE_AFTER_CONTENTS_RESIZE 1
/* fix for connection timeout */
#define ENABLE_TIZEN_TIMEOUT_FIX 1 /* Łukasz Ślachciak : */
/* fix for m.naver.com input field issue */
#define ENABLE_TIZEN_ZOOM_SET_INTERNAL_FIX 1 /* Kamil Blank : */
/* Workaround for character interval defect */
#define ENABLE_TIZEN_FONT_HINT_NONE 1 /* Jaesick Chang : */
/* Fix for continues layout when element having width given in percent is nested in flattened frame
   https://bugs.webkit.org/show_bug.cgi?id=54284
*/
#define ENABLE_TIZEN_ELEMENTS_NESTED_IN_FLATTENED_FRAME_FIX 1 /* Piotr Roguski : */
/* fix for wrong calculation of backing store's zoom center position. */
#define ENABLE_TIZEN_FIX_BUILD_BREAK_GCC_4_5 1 /* Gyuyoung Kim : */
/* View mode patches */
#define ENABLE_TIZEN_VIEW_MODE 1 /* Who is ownver ? : */
#define ENABLE_TIZEN_PREVENT_CRASH_VIMEO_SITE 1 /* Jaehun Lim : Add NULL check to prevent crash in vimeo.com (for i386 or non-flash environment) */
/* update ewk_frame_script_execute to return the result for JavaScript */
/* fix recursive layout for frame flattening in homeway.com.cn and fnnews.com */
#define ENABLE_TIZEN_FIX_RECURSIVE_LAYOUT_FOR_FRAME_FLATTENING 1 /* Jongseok Yang */
/* Workaround for using the defaut encoding set */
#define ENABLE_TIZEN_SET_DEFAULT_ENCODING 1 /* Jinwoo Song */
#define ENABLE_TIZEN_CLEAN_SHUTDOWN 1 /* Jaehun Lim : deallocate memory resources during ewk_shutdown() */
/* Workaround for duplicated url loading defect : FIXME this bug should be fixed after finding libsoup or glib error cause */
#define ENABLE_TIZEN_DUPLICATED_LOAD_URL_FIX 1 /*Sungman Kim : Prevent same url loading as previous*/
#define ENABLE_TIZEN_DISABLE_WEBKIT_SCROLLBAR_FOR_NX300 1 /* Gyuyoung Kim : EFL WK1 doesn't support webkit-scrollbar css property. This paints unneeded scrollbar region in content. This local patch needs to support NX300 camera. */
#define ENABLE_TIZEN_SUPPORT_VIEWPORT_FOR_NX300 1 /* Gyuyoung Kim : NX300 device needs to use 240 dpi to set mobile page */
#define ENABLE_TIZEN_FOCUS_RING_FOR_NX300 1 /* Gyuyoung Kim : Draw focus ring on top of view */

/* NX300 Camera Patches */
#define ENABLE_TIZEN_ERROR_PAGE_RETRY 1 /* Jinwoo Jeong : If get the error "Page not available", retry 3 times */
#define ENABLE_TIZEN_SUPPORT_LANG_TYPE_PAGE_NX300 1 /* Jinwoo Jeong : support error page for multi-language */

/* JavaScript JIT */
#if ENABLE(JIT)
#define ENABLE_YARR 1
#define ENABLE_YARR_JIT 1
#endif

/* Original Webkit Features */
#if ENABLE(INSPECTOR)
#define ENABLE_TIZEN_REMOTE_WEB_INSPECTOR 1 /* Seokju Kwon */
#endif

#define ENABLE_MAC_JAVA_BRIDGE 0
#define ENABLE_IMAGE_DECODER_DOWN_SAMPLING 0
#if ENABLE(IMAGE_DECODER_DOWN_SAMPLING)
#define ENABLE_TIZEN_IMAGE_DECODER_DOWN_SAMPLING 0 /* Jaehun Lim : Enabling image DOWN SAMPLING feature only for JPEG format */
#endif
#define ENABLE_TIZEN_JPEG_IMAGE_SCALE_DECODING 1 /* Keunyong Lee : Scaled decoding Feature for Jpeg Image. Becuase this Feature replace Down Sampling, IMAGE_DECODER_DOWN_SAMPLING should be false when you want to use it. */
#define ENABLE_TIZEN_REMOVE_DRAWLINE_ANTIALIAS_NONE 1 /* Keunyong Lee : Dash/Dot Box border and Text UnderLine display Bug Fix*/
#define ENABLE_WIDGETS_10_SUPPORT 1

#if ENABLE(TIZEN_WEBKIT2)
/* FIXME: We should turn on all of macros */
#undef ENABLE_TIZEN_CONTEXT_MENU
#undef ENABLE_TIZEN_CAIRO_SCALE_PATCH
#undef ENABLE_TIZEN_CERTIFICATE_HANDLING
#undef ENABLE_TIZEN_INSTALL_CONTENT
#undef ENABLE_TIZEN_INDEXED_DATABASE

#undef ENABLE_TIZEN_GEOLOCATION /* Yuni Jeong : This macro doesn't be used in WK2. So it have to be undefined in WK2. */

#define ENABLE_TIZEN_CONTEXT_MENU_WEBKIT_2 1 /* Gyuyoung Kim, Eunmi Lee : Support Context Menu for EFL WebKit2 */
#define WTF_USE_TILED_BACKING_STORE 1
#if USE(TILED_BACKING_STORE)
#define ENABLE_TIZEN_WEBKIT2_TILED_BACKING_STORE 1 /* Youngtaeck Song : Tiled backing store for Tizen */
#define ENABLE_TIZEN_WEBKIT2_TILED_SCROLLBAR 1 /* Ryuan Choi : Scrollbar implementation for Tiled DrawingArea */
#define ENABLE_TIZEN_GL_TILED_BACKING_STORE 1 /* Eunsol Park : Tiled backing store using GL textures*/
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE)
#define ENABLE_TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP 1 /* Eunsol Park : XPixmap used for sharing Tiles */
#define ENABLE_TIZEN_WEBKIT2_EGL_INTERNAL_SYNC 1 /*Eunsol Park : support egl sync when using Xpixmap sharing*/
#endif
#define ENABLE_TIZEN_WEBKIT2_TEXT_SELECTION 0 /* Kamil Blank, Yuni Jeong : */
#endif

#if USE(ACCELERATED_COMPOSITING) && USE(TEXTURE_MAPPER)
#define ENABLE_TIZEN_WEBKIT2_TILED_AC 1 /* Youngtaeck Song : Tiling with Acceletated compositing for Tizen */
#define WTF_USE_TEXTURE_MAPPER_GL 1 /* Youngtaeck Song : use TextureMapperGL for Tizen */
#if ENABLE(TIZEN_GL_TILED_BACKING_STORE_SHARED_PIXMAP)
#define ENABLE_TIZEN_WEBKIT2_TILED_AC_SHARED_PIXMAP 1 /*Eunsol Park : Tiling with Acceletated compositing using XPixmap sharing*/
#endif
#endif

#if USE(TILED_BACKING_STORE)
#define ENABLE_TIZEN_RECORDING_SURFACE_SET 1 /* Hyunki Baik : recording surface features for WK2 */
#if ENABLE(TIZEN_RECORDING_SURFACE_SET)
#define ENABLE_TIZEN_RECORDING_SURFACE_PAINT_THREAD 1 /* Hyunki Baik, Hyeonji Kim : enable paint thread for parallelization in WK2 */
#endif
#endif

#define ENABLE_TIZEN_GESTURE 1 /* Eunmi Lee : Use Gesture which uses elm_gesture_layer. */
#if ENABLE(TIZEN_GESTURE)
#define ENABLE_TIZEN_PINCH_ZOOM 1 /* Eunmi Lee : Use pinch zoom. */
#endif

/* Implement the functions to manager cookies in CookieJar for WebKit2.
   r79722 inserted the functions to manange cookies from web process.
   (getHostnamesWithCookies,deleteCookiesForHostname,deleteAllCookies) */
#define ENABLE_TIZEN_IMPLEMENT_MANAGING_COOKIES_FOR_WEBKIT2 1 /* Jongseok Yang */

#define ENABLE_TIZEN_PREFERENCE 1 /* Eunmi Lee : for slp specific preferences */

#define ENABLE_TIZEN_SOUP_COOKIE_CACHE_FOR_WEBKIT2 1 /* Jongseok Yang : Implement soup cache, cookie */
#define ENABLE_TIZEN_WEBKIT2_THEME_WORKAROUND 1 /* Ryuan Choi : temporal approach to support theme. */
#define ENABLE_TIZEN_WEBKIT2_MODAL_SUPPORT 1 /* Ryuan Choi : Default modal implementation. */
#define ENABLE_TIZEN_WEBKIT2_HTTP_401_AUTHENTICATION_SUPPORT  1  /* Yuni Jeong : for supporting HTTP 401 Authentication */
#define ENABLE_TIZEN_WEBKIT2_PROXY 1 /* Ryuan Choi : Provide API to set proxy */
#endif /* ENABLE(TIZEN_WEBKIT2) */

/* When displaying menu list using menu icon, a additional scrollbar is displayed in the screen center
   So, this patch is to remove the logic for a additional scrollbar */
#define ENABLE_TIZEN_FIX_DRAWING_ADDITIONAL_SCROLLBAR 1 /* Jongseok Yang */

/*
  * Problem : An additional scrollbar is displayed in the screen center when loading is finished as auto fitting.
  * Solution : Remove the Widget::frameRectsChanged for EFL port. */
#define ENABLE_TIZEN_FIX_SCROLLBAR_FOR_AUTO_FITTING 1 /* Jongseok Yang */

/* The scrollbar just for ScrollView is disaplyed.
   The scrollbar for other object is not displayed. (ex. DIV scrollbar) */
#define ENABLE_TIZEN_DISPLAY_SCROLLBAR_JUST_FOR_SCROLLVIEW 1 /* Jongseok Yang */

/* If the memory block using singleton pettern is freed outside the pattern,
   the block is freed but the variable has an invalid address as ever.
   So, It may cause some defect when repeating ewk_init and ewk_shutdown. */
#define ENABLE_TIZEN_FIX_ISSUE_FOR_REPEATED_INIT_AND_SHUTDOWN 1 /* Jongseok Yang */

#endif /* OS(TIZEN) */

/* ==== CPU() - the target CPU architecture ==== */

/* This also defines CPU(BIG_ENDIAN) or CPU(MIDDLE_ENDIAN) or neither, as appropriate. */

/* CPU(ALPHA) - DEC Alpha */
#if defined(__alpha__)
#define WTF_CPU_ALPHA 1
#endif

/* CPU(IA64) - Itanium / IA-64 */
#if defined(__ia64__)
#define WTF_CPU_IA64 1
/* 32-bit mode on Itanium */
#if !defined(__LP64__)
#define WTF_CPU_IA64_32 1
#endif
#endif

/* CPU(MIPS) - MIPS 32-bit */
/* Note: Only O32 ABI is tested, so we enable it for O32 ABI for now.  */
#if (defined(mips) || defined(__mips__) || defined(MIPS) || defined(_MIPS_)) \
    && defined(_ABIO32)
#define WTF_CPU_MIPS 1
#if defined(__MIPSEB__)
#define WTF_CPU_BIG_ENDIAN 1
#endif
#define WTF_MIPS_PIC (defined __PIC__)
#define WTF_MIPS_ARCH __mips
#define WTF_MIPS_ISA(v) (defined WTF_MIPS_ARCH && WTF_MIPS_ARCH == v)
#define WTF_MIPS_ISA_AT_LEAST(v) (defined WTF_MIPS_ARCH && WTF_MIPS_ARCH >= v)
#define WTF_MIPS_ARCH_REV __mips_isa_rev
#define WTF_MIPS_ISA_REV(v) (defined WTF_MIPS_ARCH_REV && WTF_MIPS_ARCH_REV == v)
#define WTF_MIPS_DOUBLE_FLOAT (defined __mips_hard_float && !defined __mips_single_float)
#define WTF_MIPS_FP64 (defined __mips_fpr && __mips_fpr == 64)
/* MIPS requires allocators to use aligned memory */
#define WTF_USE_ARENA_ALLOC_ALIGNMENT_INTEGER 1
#endif /* MIPS */

/* CPU(PPC) - PowerPC 32-bit */
#if   defined(__ppc__)     \
    || defined(__PPC__)     \
    || defined(__powerpc__) \
    || defined(__powerpc)   \
    || defined(__POWERPC__) \
    || defined(_M_PPC)      \
    || defined(__PPC)
#define WTF_CPU_PPC 1
#define WTF_CPU_BIG_ENDIAN 1
#endif

/* CPU(PPC64) - PowerPC 64-bit */
#if   defined(__ppc64__) \
    || defined(__PPC64__)
#define WTF_CPU_PPC64 1
#define WTF_CPU_BIG_ENDIAN 1
#endif

/* CPU(SH4) - SuperH SH-4 */
#if defined(__SH4__)
#define WTF_CPU_SH4 1
#endif

/* CPU(SPARC32) - SPARC 32-bit */
#if defined(__sparc) && !defined(__arch64__) || defined(__sparcv8)
#define WTF_CPU_SPARC32 1
#define WTF_CPU_BIG_ENDIAN 1
#endif

/* CPU(SPARC64) - SPARC 64-bit */
#if defined(__sparc__) && defined(__arch64__) || defined (__sparcv9)
#define WTF_CPU_SPARC64 1
#define WTF_CPU_BIG_ENDIAN 1
#endif

/* CPU(SPARC) - any SPARC, true for CPU(SPARC32) and CPU(SPARC64) */
#if CPU(SPARC32) || CPU(SPARC64)
#define WTF_CPU_SPARC 1
#endif

/* CPU(S390X) - S390 64-bit */
#if defined(__s390x__)
#define WTF_CPU_S390X 1
#define WTF_CPU_BIG_ENDIAN 1
#endif

/* CPU(S390) - S390 32-bit */
#if defined(__s390__)
#define WTF_CPU_S390 1
#define WTF_CPU_BIG_ENDIAN 1
#endif

/* CPU(X86) - i386 / x86 32-bit */
#if   defined(__i386__) \
    || defined(i386)     \
    || defined(_M_IX86)  \
    || defined(_X86_)    \
    || defined(__THW_INTEL)
#define WTF_CPU_X86 1
#endif

/* CPU(X86_64) - AMD64 / Intel64 / x86_64 64-bit */
#if   defined(__x86_64__) \
    || defined(_M_X64)
#define WTF_CPU_X86_64 1
#endif

/* CPU(ARM) - ARM, any version*/
#if   defined(arm) \
    || defined(__arm__) \
    || defined(ARM) \
    || defined(_ARM_)
#define WTF_CPU_ARM 1

#if defined(__ARMEB__) || (COMPILER(RVCT) && defined(__BIG_ENDIAN))
#define WTF_CPU_BIG_ENDIAN 1

#elif !defined(__ARM_EABI__) \
    && !defined(__EABI__) \
    && !defined(__VFP_FP__) \
    && !defined(_WIN32_WCE) \
    && !defined(ANDROID)
#define WTF_CPU_MIDDLE_ENDIAN 1

#endif

#define WTF_ARM_ARCH_AT_LEAST(N) (CPU(ARM) && WTF_ARM_ARCH_VERSION >= N)

/* Set WTF_ARM_ARCH_VERSION */
#if   defined(__ARM_ARCH_4__) \
    || defined(__ARM_ARCH_4T__) \
    || defined(__MARM_ARMV4__) \
    || defined(_ARMV4I_)
#define WTF_ARM_ARCH_VERSION 4

#elif defined(__ARM_ARCH_5__) \
    || defined(__ARM_ARCH_5T__) \
    || defined(__MARM_ARMV5__)
#define WTF_ARM_ARCH_VERSION 5

#elif defined(__ARM_ARCH_5E__) \
    || defined(__ARM_ARCH_5TE__) \
    || defined(__ARM_ARCH_5TEJ__)
#define WTF_ARM_ARCH_VERSION 5
/*ARMv5TE requires allocators to use aligned memory*/
#define WTF_USE_ARENA_ALLOC_ALIGNMENT_INTEGER 1

#elif defined(__ARM_ARCH_6__) \
    || defined(__ARM_ARCH_6J__) \
    || defined(__ARM_ARCH_6K__) \
    || defined(__ARM_ARCH_6Z__) \
    || defined(__ARM_ARCH_6ZK__) \
    || defined(__ARM_ARCH_6T2__) \
    || defined(__ARMV6__)
#define WTF_ARM_ARCH_VERSION 6

#elif defined(__ARM_ARCH_7A__) \
    || defined(__ARM_ARCH_7R__)
#define WTF_ARM_ARCH_VERSION 7

/* RVCT sets _TARGET_ARCH_ARM */
#elif defined(__TARGET_ARCH_ARM)
#define WTF_ARM_ARCH_VERSION __TARGET_ARCH_ARM

#if defined(__TARGET_ARCH_5E) \
    || defined(__TARGET_ARCH_5TE) \
    || defined(__TARGET_ARCH_5TEJ)
/*ARMv5TE requires allocators to use aligned memory*/
#define WTF_USE_ARENA_ALLOC_ALIGNMENT_INTEGER 1
#endif

#else
#define WTF_ARM_ARCH_VERSION 0

#endif

/* Set WTF_THUMB_ARCH_VERSION */
#if   defined(__ARM_ARCH_4T__)
#define WTF_THUMB_ARCH_VERSION 1

#elif defined(__ARM_ARCH_5T__) \
    || defined(__ARM_ARCH_5TE__) \
    || defined(__ARM_ARCH_5TEJ__)
#define WTF_THUMB_ARCH_VERSION 2

#elif defined(__ARM_ARCH_6J__) \
    || defined(__ARM_ARCH_6K__) \
    || defined(__ARM_ARCH_6Z__) \
    || defined(__ARM_ARCH_6ZK__) \
    || defined(__ARM_ARCH_6M__)
#define WTF_THUMB_ARCH_VERSION 3

#elif defined(__ARM_ARCH_6T2__) \
    || defined(__ARM_ARCH_7__) \
    || defined(__ARM_ARCH_7A__) \
    || defined(__ARM_ARCH_7R__) \
    || defined(__ARM_ARCH_7M__)
#define WTF_THUMB_ARCH_VERSION 4

/* RVCT sets __TARGET_ARCH_THUMB */
#elif defined(__TARGET_ARCH_THUMB)
#define WTF_THUMB_ARCH_VERSION __TARGET_ARCH_THUMB

#else
#define WTF_THUMB_ARCH_VERSION 0
#endif


/* CPU(ARMV5_OR_LOWER) - ARM instruction set v5 or earlier */
/* On ARMv5 and below the natural alignment is required. 
   And there are some other differences for v5 or earlier. */
#if !defined(ARMV5_OR_LOWER) && !WTF_ARM_ARCH_AT_LEAST(6)
#define WTF_CPU_ARMV5_OR_LOWER 1
#endif


/* CPU(ARM_TRADITIONAL) - Thumb2 is not available, only traditional ARM (v4 or greater) */
/* CPU(ARM_THUMB2) - Thumb2 instruction set is available */
/* Only one of these will be defined. */
#if !defined(WTF_CPU_ARM_TRADITIONAL) && !defined(WTF_CPU_ARM_THUMB2)
#  if defined(thumb2) || defined(__thumb2__) \
    || ((defined(__thumb) || defined(__thumb__)) && WTF_THUMB_ARCH_VERSION == 4)
#    define WTF_CPU_ARM_TRADITIONAL 0
#    define WTF_CPU_ARM_THUMB2 1
#  elif WTF_ARM_ARCH_AT_LEAST(4)
#    define WTF_CPU_ARM_TRADITIONAL 1
#    define WTF_CPU_ARM_THUMB2 0
#  else
#    error "Not supported ARM architecture"
#  endif
#elif CPU(ARM_TRADITIONAL) && CPU(ARM_THUMB2) /* Sanity Check */
#  error "Cannot use both of WTF_CPU_ARM_TRADITIONAL and WTF_CPU_ARM_THUMB2 platforms"
#endif /* !defined(WTF_CPU_ARM_TRADITIONAL) && !defined(WTF_CPU_ARM_THUMB2) */

#if defined(__ARM_NEON__) && !defined(WTF_CPU_ARM_NEON)
#define WTF_CPU_ARM_NEON 1
#endif

#endif /* ARM */

#if CPU(ARM) || CPU(MIPS) || CPU(SH4)
#define WTF_CPU_NEEDS_ALIGNED_ACCESS 1
#endif

/* ==== OS() - underlying operating system; only to be used for mandated low-level services like 
   virtual memory, not to choose a GUI toolkit ==== */

/* OS(ANDROID) - Android */
#ifdef ANDROID
#define WTF_OS_ANDROID 1
#endif

/* OS(AIX) - AIX */
#ifdef _AIX
#define WTF_OS_AIX 1
#endif

/* OS(DARWIN) - Any Darwin-based OS, including Mac OS X and iPhone OS */
#ifdef __APPLE__
#define WTF_OS_DARWIN 1

#include <Availability.h>
#include <AvailabilityMacros.h>
#include <TargetConditionals.h>
#endif

/* OS(IOS) - iOS */
/* OS(MAC_OS_X) - Mac OS X (not including iOS) */
#if OS(DARWIN) && ((defined(TARGET_OS_EMBEDDED) && TARGET_OS_EMBEDDED) \
    || (defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE)                 \
    || (defined(TARGET_IPHONE_SIMULATOR) && TARGET_IPHONE_SIMULATOR))
#define WTF_OS_IOS 1
#elif OS(DARWIN) && defined(TARGET_OS_MAC) && TARGET_OS_MAC
#define WTF_OS_MAC_OS_X 1
/* FIXME: BUILDING_ON_.., and TARGETING... macros should be folded into the OS() system */
#if !defined(MAC_OS_X_VERSION_10_6) || MAC_OS_X_VERSION_MAX_ALLOWED < MAC_OS_X_VERSION_10_6
#define BUILDING_ON_LEOPARD 1
#elif !defined(MAC_OS_X_VERSION_10_7) || MAC_OS_X_VERSION_MAX_ALLOWED < MAC_OS_X_VERSION_10_7
#define BUILDING_ON_SNOW_LEOPARD 1
#elif !defined(MAC_OS_X_VERSION_10_8) || MAC_OS_X_VERSION_MAX_ALLOWED < MAC_OS_X_VERSION_10_8
#define BUILDING_ON_LION 1
#endif
#if !defined(MAC_OS_X_VERSION_10_6) || MAC_OS_X_VERSION_MIN_REQUIRED < MAC_OS_X_VERSION_10_6
#define TARGETING_LEOPARD 1
#elif !defined(MAC_OS_X_VERSION_10_7) || MAC_OS_X_VERSION_MIN_REQUIRED < MAC_OS_X_VERSION_10_7
#define TARGETING_SNOW_LEOPARD 1
#elif !defined(MAC_OS_X_VERSION_10_8) || MAC_OS_X_VERSION_MIN_REQUIRED < MAC_OS_X_VERSION_10_8
#define TARGETING_LION 1
#endif
#endif

/* OS(FREEBSD) - FreeBSD */
#if defined(__FreeBSD__) || defined(__DragonFly__) || defined(__FreeBSD_kernel__)
#define WTF_OS_FREEBSD 1
#endif

/* OS(LINUX) - Linux */
#ifdef __linux__
#define WTF_OS_LINUX 1
#endif

/* OS(NETBSD) - NetBSD */
#if defined(__NetBSD__)
#define WTF_OS_NETBSD 1
#endif

/* OS(OPENBSD) - OpenBSD */
#ifdef __OpenBSD__
#define WTF_OS_OPENBSD 1
#endif

/* OS(QNX) - QNX */
#if defined(__QNXNTO__)
#define WTF_OS_QNX 1
#endif

/* OS(SOLARIS) - Solaris */
#if defined(sun) || defined(__sun)
#define WTF_OS_SOLARIS 1
#endif

/* OS(WINCE) - Windows CE; note that for this platform OS(WINDOWS) is also defined */
#if defined(_WIN32_WCE)
#define WTF_OS_WINCE 1
#endif

/* OS(WINDOWS) - Any version of Windows */
#if defined(WIN32) || defined(_WIN32)
#define WTF_OS_WINDOWS 1
#endif

/* OS(UNIX) - Any Unix-like system */
#if   OS(AIX)              \
    || OS(ANDROID)          \
    || OS(DARWIN)           \
    || OS(FREEBSD)          \
    || OS(LINUX)            \
    || OS(NETBSD)           \
    || OS(OPENBSD)          \
    || OS(QNX)              \
    || OS(SOLARIS)          \
    || defined(unix)        \
    || defined(__unix)      \
    || defined(__unix__)
#define WTF_OS_UNIX 1
#endif

/* Operating environments */

/* FIXME: these are all mixes of OS, operating environment and policy choices. */
/* PLATFORM(CHROMIUM) */
/* PLATFORM(QT) */
/* PLATFORM(WX) */
/* PLATFORM(GTK) */
/* PLATFORM(BLACKBERRY) */
/* PLATFORM(MAC) */
/* PLATFORM(WIN) */
#if defined(BUILDING_CHROMIUM__)
#define WTF_PLATFORM_CHROMIUM 1
#elif defined(BUILDING_QT__)
#define WTF_PLATFORM_QT 1
#elif defined(BUILDING_WX__)
#define WTF_PLATFORM_WX 1
#elif defined(BUILDING_GTK__)
#define WTF_PLATFORM_GTK 1
#elif defined(BUILDING_BLACKBERRY__)
#define WTF_PLATFORM_BLACKBERRY 1
#elif OS(DARWIN)
#define WTF_PLATFORM_MAC 1
#elif OS(WINDOWS)
#define WTF_PLATFORM_WIN 1
#endif

/* PLATFORM(IOS) */
/* FIXME: this is sometimes used as an OS switch and sometimes for higher-level things */
#if (defined(TARGET_OS_EMBEDDED) && TARGET_OS_EMBEDDED) || (defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE)
#define WTF_PLATFORM_IOS 1
#endif

/* PLATFORM(IOS_SIMULATOR) */
#if defined(TARGET_IPHONE_SIMULATOR) && TARGET_IPHONE_SIMULATOR
#define WTF_PLATFORM_IOS 1
#define WTF_PLATFORM_IOS_SIMULATOR 1
#else
#define WTF_PLATFORM_IOS_SIMULATOR 0
#endif

#if !defined(WTF_PLATFORM_IOS)
#define WTF_PLATFORM_IOS 0
#endif

/* Graphics engines */

/* USE(CG) and PLATFORM(CI) */
#if PLATFORM(MAC) || PLATFORM(IOS)
#define WTF_USE_CG 1
#endif
#if PLATFORM(MAC) || PLATFORM(IOS) || (PLATFORM(WIN) && USE(CG))
#define WTF_USE_CA 1
#endif

/* USE(SKIA) for Win/Linux, CG for Mac, unless enabled */
#if PLATFORM(CHROMIUM)
#if OS(DARWIN)
#if USE(SKIA_ON_MAC_CHROMIUM)
#define WTF_USE_SKIA 1
#else
#define WTF_USE_CG 1
#endif
#define WTF_USE_ATSUI 1
#define WTF_USE_CORE_TEXT 1
#define WTF_USE_ICCJPEG 1
#else
#define WTF_USE_SKIA 1
#define WTF_USE_CHROMIUM_NET 1
#endif
#endif

#if PLATFORM(BLACKBERRY)
#define ENABLE_DRAG_SUPPORT 0
#define USE_SYSTEM_MALLOC 1
#define WTF_USE_MERSENNE_TWISTER_19937 1
#define WTF_USE_SKIA 1
#endif

#if PLATFORM(GTK)
#define WTF_USE_CAIRO 1
#endif

#if OS(WINCE)
#include <ce_time.h>
#define WTF_USE_MERSENNE_TWISTER_19937 1
#endif

/* On Windows, use QueryPerformanceCounter by default */
#if OS(WINDOWS)
#define WTF_USE_QUERY_PERFORMANCE_COUNTER  1
#endif

#if OS(WINCE) && !PLATFORM(QT)
#define NOMINMAX       /* Windows min and max conflict with standard macros */
#define NOSHLWAPI      /* shlwapi.h not available on WinCe */

/* MSDN documentation says these functions are provided with uspce.lib.  But we cannot find this file. */
#define __usp10__      /* disable "usp10.h" */

#define _INC_ASSERT    /* disable "assert.h" */
#define assert(x)

#endif  /* OS(WINCE) && !PLATFORM(QT) */

#if PLATFORM(QT)
#ifndef WTF_USE_ICU_UNICODE
#define WTF_USE_QT4_UNICODE 1
#endif
#elif OS(WINCE)
#define WTF_USE_WINCE_UNICODE 1
#elif PLATFORM(GTK)
/* The GTK+ Unicode backend is configurable */
#else
#define WTF_USE_ICU_UNICODE 1
#endif

#if PLATFORM(MAC) && !PLATFORM(IOS)
#if !defined(BUILDING_ON_LEOPARD) && CPU(X86_64)
#define WTF_USE_PLUGIN_HOST_PROCESS 1
#endif
#if !defined(BUILDING_ON_LEOPARD) && !defined(BUILDING_ON_SNOW_LEOPARD)
#define ENABLE_GESTURE_EVENTS 1
#define ENABLE_RUBBER_BANDING 1
#define WTF_USE_SCROLLBAR_PAINTER 1
#endif
#if !defined(ENABLE_JAVA_BRIDGE)
#define ENABLE_JAVA_BRIDGE 1
#endif
#if !defined(ENABLE_DASHBOARD_SUPPORT)
#define ENABLE_DASHBOARD_SUPPORT 1
#endif
#define WTF_USE_CF 1
#define WTF_USE_PTHREADS 1
#define HAVE_PTHREAD_RWLOCK 1
#define HAVE_READLINE 1
#define HAVE_RUNLOOP_TIMER 1
#define ENABLE_FULLSCREEN_API 1
#define ENABLE_SMOOTH_SCROLLING 1
#define ENABLE_WEB_ARCHIVE 1
#define ENABLE_WEB_AUDIO 1
#if defined(ENABLE_VIDEO)
#define ENABLE_VIDEO_TRACK 1
#endif
#endif /* PLATFORM(MAC) && !PLATFORM(IOS) */

#if PLATFORM(CHROMIUM) && OS(DARWIN)
#define WTF_USE_CF 1
#define WTF_USE_PTHREADS 1
#define HAVE_PTHREAD_RWLOCK 1

#define WTF_USE_WK_SCROLLBAR_PAINTER 1
#endif

#if PLATFORM(IOS)
#define DONT_FINALIZE_ON_MAIN_THREAD 1
#endif

#if PLATFORM(QT) && OS(DARWIN)
#define WTF_USE_CF 1
#define HAVE_DISPATCH_H 1
#endif

#if OS(DARWIN) && !PLATFORM(GTK) && !PLATFORM(QT)
#define ENABLE_PURGEABLE_MEMORY 1
#endif

#if PLATFORM(IOS)
#define ENABLE_CONTEXT_MENUS 0
#define ENABLE_DRAG_SUPPORT 0
#define ENABLE_DATA_TRANSFER_ITEMS 0
#define ENABLE_FTPDIR 1
#define ENABLE_GEOLOCATION 1
#define ENABLE_ICONDATABASE 0
#define ENABLE_INSPECTOR 1
#define ENABLE_JAVA_BRIDGE 0
#define ENABLE_NETSCAPE_PLUGIN_API 0
#define ENABLE_ORIENTATION_EVENTS 1
#define ENABLE_REPAINT_THROTTLING 1
#define ENABLE_WEB_ARCHIVE 1
#define HAVE_NETWORK_CFDATA_ARRAY_CALLBACK 1
#define HAVE_PTHREAD_RWLOCK 1
#define HAVE_READLINE 1
#define HAVE_RUNLOOP_TIMER 0
#define WTF_USE_CF 1
#define WTF_USE_CFNETWORK 1
#define WTF_USE_PTHREADS 1

#if PLATFORM(IOS_SIMULATOR)
    #define ENABLE_INTERPRETER 1
    #define ENABLE_JIT 0
    #define ENABLE_YARR_JIT 0
#else
    #define ENABLE_INTERPRETER 1
    #define ENABLE_JIT 1
    #define ENABLE_YARR_JIT 1
#endif

#endif

#if PLATFORM(WIN) && !OS(WINCE)
#define WTF_USE_CF 1
#define WTF_USE_PTHREADS 0
#endif

#if PLATFORM(WIN) && !OS(WINCE) && !PLATFORM(CHROMIUM) && !PLATFORM(WIN_CAIRO)
#define WTF_USE_CFNETWORK 1
#endif

#if USE(CFNETWORK) || PLATFORM(MAC) || PLATFORM(IOS)
#define WTF_USE_CFURLCACHE 1
#define WTF_USE_CFURLSTORAGESESSIONS 1
#endif

#if PLATFORM(WIN) && !OS(WINCE) && !PLATFORM(CHROMIUM) && !PLATFORM(QT)
#define ENABLE_WEB_ARCHIVE 1
#endif

#if PLATFORM(WIN) && !OS(WINCE) && !PLATFORM(CHROMIUM) && !PLATFORM(WIN_CAIRO) && !PLATFORM(QT)
#define ENABLE_FULLSCREEN_API 1
#endif

#if PLATFORM(WX)
#if !CPU(PPC)
#define ENABLE_ASSEMBLER 1
#define ENABLE_JIT 1
#endif
#define ENABLE_GLOBAL_FASTMALLOC_NEW 0
#if OS(DARWIN)
#define WTF_USE_CF 1
#define WTF_USE_CORE_TEXT 1
#define ENABLE_WEB_ARCHIVE 1
#endif
#endif

#if PLATFORM(GTK)
#if HAVE(PTHREAD_H)
#define WTF_USE_PTHREADS 1
#define HAVE_PTHREAD_RWLOCK 1
#endif
#elif PLATFORM(QT) && OS(UNIX)
#define WTF_USE_PTHREADS 1
#define HAVE_PTHREAD_RWLOCK 1
#endif

#if !defined(HAVE_ACCESSIBILITY)
#if PLATFORM(IOS) || PLATFORM(MAC) || PLATFORM(WIN) || PLATFORM(GTK) || PLATFORM(CHROMIUM)
#define HAVE_ACCESSIBILITY 1
#endif
#endif /* !defined(HAVE_ACCESSIBILITY) */

#if OS(UNIX)
#define HAVE_SIGNAL_H 1
#endif

#if !defined(HAVE_VASPRINTF)
#if !COMPILER(MSVC) && !COMPILER(RVCT) && !COMPILER(MINGW) && !(COMPILER(GCC) && OS(QNX))
#define HAVE_VASPRINTF 1
#endif
#endif

#if !defined(HAVE_STRNSTR)
#if OS(DARWIN) || (OS(FREEBSD) && !defined(__GLIBC__))
#define HAVE_STRNSTR 1
#endif
#endif

#if !OS(WINDOWS) && !OS(SOLARIS) && !OS(QNX) \
    && !OS(RVCT) \
    && !OS(ANDROID)
#define HAVE_TM_GMTOFF 1
#define HAVE_TM_ZONE 1
#define HAVE_TIMEGM 1
#endif

#if OS(DARWIN)

#define HAVE_ERRNO_H 1
#define HAVE_LANGINFO_H 1
#define HAVE_MMAP 1
#define HAVE_MERGESORT 1
#define HAVE_SBRK 1
#define HAVE_STRINGS_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_TIMEB_H 1
#define WTF_USE_ACCELERATE 1

#ifndef TARGETING_LEOPARD

#define HAVE_DISPATCH_H 1
#define HAVE_HOSTED_CORE_ANIMATION 1

#if !PLATFORM(IOS)
#define HAVE_MADV_FREE_REUSE 1
#define HAVE_MADV_FREE 1
#define HAVE_PTHREAD_SETNAME_NP 1
#endif

#endif

#if PLATFORM(IOS)
#define HAVE_MADV_FREE 1
#define HAVE_PTHREAD_SETNAME_NP 1
#endif

#elif OS(WINDOWS)

#if OS(WINCE)
#define HAVE_ERRNO_H 0
#else
#define HAVE_SYS_TIMEB_H 1
#define HAVE_ALIGNED_MALLOC 1
#define HAVE_ISDEBUGGERPRESENT 1
#endif
#define HAVE_VIRTUALALLOC 1

#elif OS(QNX)

#define HAVE_ERRNO_H 1
#define HAVE_MMAP 1
#define HAVE_SBRK 1
#define HAVE_STRINGS_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_TIME_H 1
#define WTF_USE_PTHREADS 1

#elif OS(ANDROID)

#define HAVE_ERRNO_H 1
#define HAVE_LANGINFO_H 0
#define HAVE_NMAP 1
#define HAVE_SBRK 1
#define HAVE_STRINGS_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_TIME_H 1

#else

/* FIXME: is this actually used or do other platforms generate their own config.h? */

#define HAVE_ERRNO_H 1
#define HAVE_LANGINFO_H 1
#define HAVE_MMAP 1
#define HAVE_SBRK 1
#define HAVE_STRINGS_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_TIME_H 1

#endif

/* ENABLE macro defaults */

#if PLATFORM(QT)
/* We must not customize the global operator new and delete for the Qt port. */
#define ENABLE_GLOBAL_FASTMALLOC_NEW 0
#if !OS(UNIX)
#define USE_SYSTEM_MALLOC 1
#endif
#endif

/* fastMalloc match validation allows for runtime verification that
   new is matched by delete, fastMalloc is matched by fastFree, etc. */
#if !defined(ENABLE_FAST_MALLOC_MATCH_VALIDATION)
#define ENABLE_FAST_MALLOC_MATCH_VALIDATION 0
#endif

#if !defined(ENABLE_ICONDATABASE)
#define ENABLE_ICONDATABASE 1
#endif

#if !defined(ENABLE_SQL_DATABASE)
#define ENABLE_SQL_DATABASE 1
#endif

#if !defined(ENABLE_JAVASCRIPT_DEBUGGER)
#define ENABLE_JAVASCRIPT_DEBUGGER 1
#endif

#if !defined(ENABLE_FTPDIR)
#define ENABLE_FTPDIR 1
#endif

#if !defined(ENABLE_CONTEXT_MENUS)
#define ENABLE_CONTEXT_MENUS 1
#endif

#if !defined(ENABLE_DRAG_SUPPORT)
#define ENABLE_DRAG_SUPPORT 1
#endif

#if !defined(ENABLE_DATA_TRANSFER_ITEMS)
#define ENABLE_DATA_TRANSFER_ITEMS 0
#endif

#if !defined(ENABLE_DASHBOARD_SUPPORT)
#define ENABLE_DASHBOARD_SUPPORT 0
#endif

#if !defined(ENABLE_INSPECTOR)
#define ENABLE_INSPECTOR 1
#endif

#if !defined(ENABLE_JAVA_BRIDGE)
#define ENABLE_JAVA_BRIDGE 0
#endif

#if !defined(ENABLE_NETSCAPE_PLUGIN_API)
#define ENABLE_NETSCAPE_PLUGIN_API 1
#endif

#if !defined(ENABLE_NETSCAPE_PLUGIN_METADATA_CACHE)
#define ENABLE_NETSCAPE_PLUGIN_METADATA_CACHE 0
#endif

#if !defined(ENABLE_PURGEABLE_MEMORY)
#define ENABLE_PURGEABLE_MEMORY 0
#endif

#if !defined(WTF_USE_PLUGIN_HOST_PROCESS)
#define WTF_USE_PLUGIN_HOST_PROCESS 0
#endif

#if !defined(ENABLE_ORIENTATION_EVENTS)
#define ENABLE_ORIENTATION_EVENTS 0
#endif

#if !defined(ENABLE_OPCODE_STATS)
#define ENABLE_OPCODE_STATS 0
#endif

#if !defined(ENABLE_GLOBAL_FASTMALLOC_NEW)
#define ENABLE_GLOBAL_FASTMALLOC_NEW 1
#endif

#define ENABLE_DEBUG_WITH_BREAKPOINT 0
#define ENABLE_SAMPLING_COUNTERS 0
#define ENABLE_SAMPLING_FLAGS 0
#define ENABLE_SAMPLING_REGIONS 0
#define ENABLE_OPCODE_SAMPLING 0
#define ENABLE_CODEBLOCK_SAMPLING 0
#if ENABLE(CODEBLOCK_SAMPLING) && !ENABLE(OPCODE_SAMPLING)
#error "CODEBLOCK_SAMPLING requires OPCODE_SAMPLING"
#endif
#if ENABLE(OPCODE_SAMPLING) || ENABLE(SAMPLING_FLAGS) || ENABLE(SAMPLING_REGIONS)
#define ENABLE_SAMPLING_THREAD 1
#endif

#if !defined(ENABLE_GEOLOCATION)
#define ENABLE_GEOLOCATION 0
#endif

#if !defined(ENABLE_GESTURE_RECOGNIZER)
#define ENABLE_GESTURE_RECOGNIZER 0
#endif

#if !defined(ENABLE_VIEWPORT)
#define ENABLE_VIEWPORT 0
#endif

#if !defined(ENABLE_NOTIFICATIONS)
#define ENABLE_NOTIFICATIONS 0
#endif

#if PLATFORM(IOS)
#define ENABLE_TEXT_CARET 0
#endif

#if !defined(ENABLE_TEXT_CARET)
#define ENABLE_TEXT_CARET 1
#endif

#if !defined(ENABLE_FULLSCREEN_API)
#define ENABLE_FULLSCREEN_API 0
#endif

#if !defined(ENABLE_POINTER_LOCK)
#define ENABLE_POINTER_LOCK 0
#endif

#if !defined(WTF_USE_JSVALUE64) && !defined(WTF_USE_JSVALUE32_64)
#if (CPU(X86_64) && (OS(UNIX) || OS(WINDOWS))) \
    || (CPU(IA64) && !CPU(IA64_32)) \
    || CPU(ALPHA) \
    || CPU(SPARC64) \
    || CPU(S390X) \
    || CPU(PPC64)
#define WTF_USE_JSVALUE64 1
#else
#define WTF_USE_JSVALUE32_64 1
#endif
#endif /* !defined(WTF_USE_JSVALUE64) && !defined(WTF_USE_JSVALUE32_64) */

#if !defined(ENABLE_REPAINT_THROTTLING)
#define ENABLE_REPAINT_THROTTLING 0
#endif

/* Disable the JIT on versions of GCC prior to 4.1 */
#if !defined(ENABLE_JIT) && COMPILER(GCC) && !GCC_VERSION_AT_LEAST(4, 1, 0)
#define ENABLE_JIT 0
#endif

/* JIT is not implemented for Windows 64-bit */
#if !defined(ENABLE_JIT) && OS(WINDOWS) && CPU(X86_64)
#define ENABLE_JIT 0
#endif

/* The JIT is enabled by default on all x86, x64-64, ARM & MIPS platforms. */
#if !defined(ENABLE_JIT) \
    && (CPU(X86) || CPU(X86_64) || CPU(ARM) || CPU(MIPS)) \
    && (OS(DARWIN) || !COMPILER(GCC) || GCC_VERSION_AT_LEAST(4, 1, 0)) \
    && !OS(WINCE) \
    && !OS(QNX)
#define ENABLE_JIT 1
#endif

#if !defined(ENABLE_DFG_JIT) && ENABLE(JIT)
/* Enable the DFG JIT on X86 and X86_64.  Only tested on Mac and GNU/Linux. */
#if (CPU(X86) || CPU(X86_64)) && (PLATFORM(MAC) || OS(LINUX))
#define ENABLE_DFG_JIT 1
#endif
/* Enable the DFG JIT on ARMv7.  Only tested on iOS. */
#if CPU(ARM_THUMB2) && PLATFORM(IOS)
#define ENABLE_DFG_JIT 1
#endif
#endif

/* Profiling of types and values used by JIT code. DFG_JIT depends on it, but you
   can enable it manually with DFG turned off if you want to use it as a standalone
   profiler. In that case, you probably want to also enable VERBOSE_VALUE_PROFILE
   below. */
#if !defined(ENABLE_VALUE_PROFILER) && ENABLE(DFG_JIT)
#define ENABLE_VALUE_PROFILER 1
#endif

#if !defined(ENABLE_VERBOSE_VALUE_PROFILE) && ENABLE(VALUE_PROFILER)
#define ENABLE_VERBOSE_VALUE_PROFILE 0
#endif

#if !defined(ENABLE_SIMPLE_HEAP_PROFILING)
#define ENABLE_SIMPLE_HEAP_PROFILING 0
#endif

/* Counts uses of write barriers using sampling counters. Be sure to also
   set ENABLE_SAMPLING_COUNTERS to 1. */
#if !defined(ENABLE_WRITE_BARRIER_PROFILING)
#define ENABLE_WRITE_BARRIER_PROFILING 0
#endif

/* Ensure that either the JIT or the interpreter has been enabled. */
#if !defined(ENABLE_INTERPRETER) && !ENABLE(JIT)
#define ENABLE_INTERPRETER 1
#endif
#if !(ENABLE(JIT) || ENABLE(INTERPRETER))
#error You have to have at least one execution model enabled to build JSC
#endif

#if CPU(SH4) && PLATFORM(QT)
#define ENABLE_JIT 1
#endif

/* Configure the JIT */
#if CPU(ARM)
#if !defined(ENABLE_JIT_USE_SOFT_MODULO) && WTF_ARM_ARCH_AT_LEAST(5)
#define ENABLE_JIT_USE_SOFT_MODULO 1
#endif
#endif

#if CPU(X86) || CPU(X86_64) || CPU(MIPS)
#if !defined(ENABLE_JIT_USE_SOFT_MODULO)
#define ENABLE_JIT_USE_SOFT_MODULO 1
#endif
#endif

#if CPU(X86) && COMPILER(MSVC)
#define JSC_HOST_CALL __fastcall
#elif CPU(X86) && COMPILER(GCC)
#define JSC_HOST_CALL __attribute__ ((fastcall))
#else
#define JSC_HOST_CALL
#endif

/* Configure the interpreter */
#if COMPILER(GCC) || (RVCT_VERSION_AT_LEAST(4, 0, 0, 0) && defined(__GNUC__))
#define HAVE_COMPUTED_GOTO 1
#endif
#if HAVE(COMPUTED_GOTO) && ENABLE(INTERPRETER)
#define ENABLE_COMPUTED_GOTO_INTERPRETER 1
#endif

/* Regular Expression Tracing - Set to 1 to trace RegExp's in jsc.  Results dumped at exit */
#define ENABLE_REGEXP_TRACING 0

/* Yet Another Regex Runtime - turned on by default for JIT enabled ports. */
#if PLATFORM(CHROMIUM)
#define ENABLE_YARR_JIT 0

#elif ENABLE(JIT) && !defined(ENABLE_YARR_JIT)
#define ENABLE_YARR_JIT 1

/* Setting this flag compares JIT results with interpreter results. */
#define ENABLE_YARR_JIT_DEBUG 0
#endif

#if ENABLE(JIT) || ENABLE(YARR_JIT)
#define ENABLE_ASSEMBLER 1
#endif

/* Pick which allocator to use; we only need an executable allocator if the assembler is compiled in.
   On x86-64 we use a single fixed mmap, on other platforms we mmap on demand. */
#if ENABLE(ASSEMBLER)
#if CPU(X86_64) || PLATFORM(IOS)
#define ENABLE_EXECUTABLE_ALLOCATOR_FIXED 1
#else
#define ENABLE_EXECUTABLE_ALLOCATOR_DEMAND 1
#endif
#endif

#if !defined(ENABLE_PAN_SCROLLING) && OS(WINDOWS)
#define ENABLE_PAN_SCROLLING 1
#endif

#if !defined(ENABLE_SMOOTH_SCROLLING)
#define ENABLE_SMOOTH_SCROLLING 0
#endif

#if !defined(ENABLE_WEB_ARCHIVE)
#define ENABLE_WEB_ARCHIVE 0
#endif

/* Use the QXmlStreamReader implementation for XMLDocumentParser */
/* Use the QXmlQuery implementation for XSLTProcessor */
#if PLATFORM(QT)
#if !USE(LIBXML2)
#define WTF_USE_QXMLSTREAM 1
#define WTF_USE_QXMLQUERY 1
#endif
#endif

#if PLATFORM(MAC)
/* Complex text framework */
#ifndef BUILDING_ON_LEOPARD
#define WTF_USE_ATSUI 0
#define WTF_USE_CORE_TEXT 1
#else
#define WTF_USE_ATSUI 1
#define WTF_USE_CORE_TEXT 0
#endif
#endif

/* Accelerated compositing */
#if PLATFORM(MAC) || PLATFORM(IOS) || PLATFORM(QT) || (PLATFORM(WIN) && !OS(WINCE) && !PLATFORM(WIN_CAIRO))
#define WTF_USE_ACCELERATED_COMPOSITING 1
#endif

#if USE(ACCELERATED_COMPOSITING)
#define ENABLE_TIZEN_ACCELERATED_COMPOSITING 1 /* hyowon Kim */
#if USE(TEXTURE_MAPPER)
#define WTF_USE_TIZEN_TEXTURE_MAPPER 1
#endif
#define ENABLE_TIZEN_ACCELERATED_2D_CANVAS_EFL 1 /* Jaesik Chang : Accelerated 2D Canvas */
#if ENABLE(TIZEN_ACCELERATED_2D_CANVAS_EFL) && CPU(ARM)
#define ENABLE_TIZEN_CANVAS_CAIRO_GLES_RENDERING 1 /* Jaesik Chang : canvas cairo/GLES rendering */
#endif
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
#ifdef ENABLE_TIZEN_ATLAS_IMAGE_BUG_FIX
#undef ENABLE_TIZEN_ATLAS_IMAGE_BUG_FIX
#endif
#define ENABLE_TIZEN_ATLAS_IMAGE_BUG_FIX 0
#ifdef ENABLE_TIZEN_FT_EMBOLDEN_FOR_SYNTHETIC_BOLD
#undef ENABLE_TIZEN_FT_EMBOLDEN_FOR_SYNTHETIC_BOLD
#endif
#define ENABLE_TIZEN_FT_EMBOLDEN_FOR_SYNTHETIC_BOLD 0
#ifdef ENABLE_TIZEN_SET_RECT_ANTIALIAS_NONE
#undef ENABLE_TIZEN_SET_RECT_ANTIALIAS_NONE
#endif
#define ENABLE_TIZEN_SET_RECT_ANTIALIAS_NONE 0
#define ENABLE_TIZEN_CAIROGLES_IMAGE_CACHE 1
#endif
#define ENABLE_TIZEN_ACCELERATED_COMPOSITING_PLUGIN_LAYER_EFL 0 /* Hyunsoo Shim : Accelerated Compositing plugin layer */
#define ENABLE_TIZEN_CSS_FIXED_ACCELERATION 1 /* Jaehun Lim : Accelerated CSS FIXED elements */
#define ENABLE_TIZEN_EVAS_GL_DIRECT_RENDERING 1 /* Hyowon Kim */
#if !ENABLE(TIZEN_WEBKIT2)
#define ENABLE_TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION 0 /* ChangSeok Oh : Accelerated CSS overflow:scroll elements */
#define ENABLE_TIZEN_TWEAK_MASK_LAYER_BORDER_OPACITY 1 /* ChangSeok Oh : Make less transparent */
#define ENABLE_TIZEN_RENDER_WEBGL_SCENE_TO_COMPOSITING_TEXTURE_DIRECTLY 1 /* ChangSeok Oh : No copy from original texture to compositing texture */
#if CPU(ARM)
#define ENABLE_TIZEN_HTML5_VIDEO_PIXMAP_BUFFER 0 /*YongGeol Jung :  Render video using pixmap */
#endif
#endif
#endif

#if (PLATFORM(MAC) && !defined(BUILDING_ON_TIGER) && !defined(BUILDING_ON_LEOPARD)) || PLATFORM(IOS)
#define WTF_USE_PROTECTION_SPACE_AUTH_CALLBACK 1
#endif

#if !ENABLE(NETSCAPE_PLUGIN_API) || (ENABLE(NETSCAPE_PLUGIN_API) && ((OS(UNIX) && (PLATFORM(QT) || PLATFORM(WX))) || PLATFORM(GTK) || PLATFORM(EFL)))
#define ENABLE_PLUGIN_PACKAGE_SIMPLE_HASH 1
#endif

#if PLATFORM(MAC) && !defined(BUILDING_ON_LEOPARD) && !defined(BUILDING_ON_SNOW_LEOPARD) && !defined(BUILDING_ON_LION)
#define ENABLE_THREADED_SCROLLING 1
#endif

/* Set up a define for a common error that is intended to cause a build error -- thus the space after Error. */
#define WTF_PLATFORM_CFNETWORK Error USE_macro_should_be_used_with_CFNETWORK

/* FIXME: Eventually we should enable this for all platforms and get rid of the define. */
#if PLATFORM(IOS) || PLATFORM(MAC) || PLATFORM(WIN) || PLATFORM(QT)
#define WTF_USE_PLATFORM_STRATEGIES 1
#endif

#if PLATFORM(WIN)
#define WTF_USE_CROSS_PLATFORM_CONTEXT_MENUS 1
#endif

/* Geolocation request policy. pre-emptive policy is to acquire user permission before acquiring location.
   Client based implementations will have option to choose between pre-emptive and nonpre-emptive permission policy.
   pre-emptive permission policy is enabled by default for all client-based implementations. */
#if ENABLE(CLIENT_BASED_GEOLOCATION)
#define WTF_USE_PREEMPT_GEOLOCATION_PERMISSION 1
#endif

#if CPU(ARM_THUMB2)
#define ENABLE_BRANCH_COMPACTION 1
#endif

#if !defined(ENABLE_THREADING_LIBDISPATCH) && HAVE(DISPATCH_H)
#define ENABLE_THREADING_LIBDISPATCH 1
#elif !defined(ENABLE_THREADING_OPENMP) && defined(_OPENMP)
#define ENABLE_THREADING_OPENMP 1
#elif !defined(THREADING_GENERIC)
#define ENABLE_THREADING_GENERIC 1
#endif

#if ENABLE(GLIB_SUPPORT)
#include "GTypedefs.h"
#endif

/* FIXME: This define won't be needed once #27551 is fully landed. However, 
   since most ports try to support sub-project independence, adding new headers
   to WTF causes many ports to break, and so this way we can address the build
   breakages one port at a time. */
#define WTF_USE_EXPORT_MACROS 0

#if (PLATFORM(QT) && !OS(DARWIN)) || PLATFORM(GTK) || PLATFORM(EFL)
#define WTF_USE_UNIX_DOMAIN_SOCKETS 1
#endif

#if !defined(ENABLE_COMPARE_AND_SWAP) && COMPILER(GCC) && (CPU(X86) || CPU(X86_64) || CPU(ARM_THUMB2))
#define ENABLE_COMPARE_AND_SWAP 1
#endif

#if !defined(ENABLE_PARALLEL_GC) && (PLATFORM(MAC) || PLATFORM(IOS)) && ENABLE(COMPARE_AND_SWAP)
#define ENABLE_PARALLEL_GC 1
#endif

#ifndef NDEBUG
#ifndef ENABLE_GC_VALIDATION
#define ENABLE_GC_VALIDATION 1
#endif
#endif

#if PLATFORM(MAC) && !defined(BUILDING_ON_LEOPARD) && !defined(BUILDING_ON_SNOW_LEOPARD)
#define WTF_USE_AVFOUNDATION 1
#endif

#if PLATFORM(MAC) || PLATFORM(GTK) || PLATFORM(EFL) || (PLATFORM(WIN) && !OS(WINCE) && !PLATFORM(WIN_CAIRO)) || PLATFORM(QT)
#define WTF_USE_REQUEST_ANIMATION_FRAME_TIMER 1
#endif

#if PLATFORM(MAC)
#define WTF_USE_REQUEST_ANIMATION_FRAME_DISPLAY_MONITOR 1
#endif

#if PLATFORM(MAC) && !defined(BUILDING_ON_LEOPARD) && !defined(BUILDING_ON_SNOW_LEOPARD)
#define HAVE_INVERTED_WHEEL_EVENTS 1
#endif

#if PLATFORM(MAC)
#define WTF_USE_COREAUDIO 1
#endif

#if PLATFORM(CHROMIUM)
#if !defined(WTF_USE_V8)
#define WTF_USE_V8 1
#endif
#endif /* PLATFORM(CHROMIUM) */

#if !defined(WTF_USE_V8)
#define WTF_USE_V8 0
#endif /* !defined(WTF_USE_V8) */

/* Using V8 implies not using JSC and vice versa */
#define WTF_USE_JSC !WTF_USE_V8

#if ENABLE(NOTIFICATIONS) && PLATFORM(MAC)
#define ENABLE_TEXT_NOTIFICATIONS_ONLY 1
#endif

#endif /* WTF_Platform_h */
