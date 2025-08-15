/*
    Copyright (C) 2009-2010 ProFUSION embedded systems
    Copyright (C) 2009-2010 Samsung Electronics

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

/**
 * @file    ewk_private.h
 * @brief   Private methods of WebKit-EFL.
 */

#ifndef ewk_private_h
#define ewk_private_h

#include "APICast.h"
#include "BackForwardListImpl.h"
#include "EWebKit.h"
#include "Frame.h"
#include "NP_jsobject.h"
#if ENABLE(TIZEN_EFL_EXT_API)
#include "FrameLoaderClient.h"
#endif
#include "Page.h"
#include "Settings.h"
#include "Widget.h"
#include "ewk_history.h"
#include "ewk_js.h"
#include "ewk_logging.h"                                                                               
#include "ewk_util.h"
#include "ewk_view.h"

#include <cairo.h>
#include <Evas.h>
#include <wtf/PassRefPtr.h>
#include <wtf/Vector.h>

#if ENABLE(TIZEN_EFL_EXT_API)
#include "ewk_policy_decision.h"
#endif

#if ENABLE(TIZEN_ISF_PORT)
#include <Ecore_IMF.h>
#endif

#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if USE(ACCELERATED_COMPOSITING)
#include "ChromeClient.h"
#include "GraphicsLayer.h"
#endif
#endif

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
#include "PluginView.h"
#endif

#if ENABLE(TIZEN_NOTIFICATION)
#if ENABLE(NOTIFICATIONS)
#include <NotificationPresenter.h>
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

// If defined, ewk will do type checking to ensure objects are of correct type
#define EWK_TYPE_CHECK 1
#define EWK_ARGB_BYTES_SIZE 4

#if ENABLE(NETSCAPE_PLUGIN_API)
#define EWK_JS_OBJECT_MAGIC 0x696969

typedef struct _Ewk_JS_Class Ewk_JS_Class;
struct _Ewk_JS_Object {
    JavaScriptObject base;
    const char* name;
    const Ewk_JS_Class* cls;
    Eina_Hash* properties;
    Evas_Object* view; // ewk_view: check if this object has already been added to another ewk_view
    Ewk_JS_Object_Type type;
    EINA_MAGIC;
};
#endif // ENABLE(NETSCAPE_PLUGIN_API)

// forward declarations
namespace WebCore {
struct PopupMenuClient;
struct ContextMenu;
struct ContextMenuItem;
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
#if USE(ACCELERATED_COMPOSITING)
class GraphicsContext3D;
#endif
#endif
}

struct Ewk_Window_Object_Cleared_Event {
    JSContextRef context;
    JSObjectRef windowObject;
    Evas_Object* frame;
};

namespace EWKPrivate {

WebCore::Frame *coreFrame(const Evas_Object *ewkFrame);
WebCore::Page *corePage(const Evas_Object *ewkView);
WebCore::HistoryItem *coreHistoryItem(const Ewk_History_Item *ewkHistoryItem);

Evas_Object* kitFrame(const WebCore::Frame* coreFrame);

} // namespace EWKPrivate

void ewk_view_ready(Evas_Object* ewkView);
void ewk_view_input_method_state_set(Evas_Object* ewkView, bool active);
void ewk_view_title_set(Evas_Object* ewkView, const char* title);
void ewk_view_uri_changed(Evas_Object* ewkView);
void ewk_view_load_document_finished(Evas_Object* ewkView, Evas_Object* frame);
void ewk_view_load_started(Evas_Object* ewkView);
void ewk_view_load_provisional(Evas_Object* ewkView);
void ewk_view_frame_main_load_started(Evas_Object* ewkView);
void ewk_view_frame_main_cleared(Evas_Object* ewkView);
void ewk_view_frame_main_icon_received(Evas_Object* ewkView);
void ewk_view_load_finished(Evas_Object* ewkView, const Ewk_Frame_Load_Error* error);
void ewk_view_load_error(Evas_Object* ewkView, const Ewk_Frame_Load_Error* error);
void ewk_view_load_progress_changed(Evas_Object* ewkView);
void ewk_view_load_show(Evas_Object* ewkView);
void ewk_view_restore_state(Evas_Object* ewkView, Evas_Object* frame);

#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
Evas_Object* ewk_view_window_create(Evas_Object* ewkView, bool javascript, bool isMobile, const WebCore::WindowFeatures* coreFeatures, const WebCore::NavigationAction& action, const WTF::String& frameName);
Evas_Object* ewk_view_form_window_get(Evas_Object* ewkView);
#else
Evas_Object* ewk_view_window_create(Evas_Object* ewkView, bool javascript, const WebCore::WindowFeatures* coreFeatures);
#endif

void ewk_view_window_close(Evas_Object* ewkView);

void ewk_view_mouse_link_hover_in(Evas_Object* ewkView, void* data);
void ewk_view_mouse_link_hover_out(Evas_Object* ewkView);

void ewk_view_toolbars_visible_set(Evas_Object* ewkView, bool visible);
void ewk_view_toolbars_visible_get(Evas_Object* ewkView, bool* visible);

void ewk_view_statusbar_visible_set(Evas_Object* ewkView, bool visible);
void ewk_view_statusbar_visible_get(Evas_Object* ewkView, bool* visible);
void ewk_view_statusbar_text_set(Evas_Object* ewkView, const char* text);

void ewk_view_scrollbars_visible_set(Evas_Object* ewkView, bool visible);
void ewk_view_scrollbars_visible_get(Evas_Object* ewkView, bool* visible);

void ewk_view_menubar_visible_set(Evas_Object* ewkView, bool visible);
void ewk_view_menubar_visible_get(Evas_Object* ewkView, bool* visible);

void ewk_view_tooltip_text_set(Evas_Object* ewkView, const char* text);

void ewk_view_add_console_message(Evas_Object* ewkView, const char* message, unsigned int lineNumber, const char* sourceID);

void ewk_view_run_javascript_alert(Evas_Object* ewkView, Evas_Object* frame, const char* message);
bool ewk_view_run_javascript_confirm(Evas_Object* ewkView, Evas_Object* frame, const char* message);
bool ewk_view_run_javascript_prompt(Evas_Object* ewkView, Evas_Object* frame, const char* message, const char* defaultValue, char** value);
bool ewk_view_should_interrupt_javascript(Evas_Object* ewkView);
uint64_t ewk_view_exceeded_database_quota(Evas_Object* ewkView, Evas_Object* frame, const char* databaseName, uint64_t currentSize, uint64_t expectedSize);

bool ewk_view_run_open_panel(Evas_Object* ewkView, Evas_Object* frame, bool allowsMultipleFiles, const Vector<String>& acceptMIMETypes, Eina_List** selectedFilenames);

void ewk_view_repaint(Evas_Object* ewkView, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height);
void ewk_view_scroll(Evas_Object* ewkView, Evas_Coord deltaX, Evas_Coord deltaY, Evas_Coord scrollX, Evas_Coord scrollY, Evas_Coord scrollWidth, Evas_Coord scrollHeight, Evas_Coord centerX, Evas_Coord centerY, Evas_Coord centerW, Evas_Coord centerHeight);
WebCore::Page* ewk_view_core_page_get(const Evas_Object* ewkView);

WTF::PassRefPtr<WebCore::Frame> ewk_view_frame_create(Evas_Object* ewkView, Evas_Object* frame, const WTF::String& name, WebCore::HTMLFrameOwnerElement* ownerElement, const WebCore::KURL& url, const WTF::String& referrer);

WTF::PassRefPtr<WebCore::Widget> ewk_view_plugin_create(Evas_Object* ewkView, Evas_Object* frame, const WebCore::IntSize& pluginSize, WebCore::HTMLPlugInElement* element, const WebCore::KURL& url, const WTF::Vector<WTF::String>& paramNames, const WTF::Vector<WTF::String>& paramValues, const WTF::String& mimeType, bool loadManually);

void ewk_view_popup_new(Evas_Object* ewkView, WebCore::PopupMenuClient* client, int selected, const WebCore::IntRect& rect);
void ewk_view_viewport_attributes_set(Evas_Object* ewkView, const WebCore::ViewportArguments& arguments);

#if ENABLE(TIZEN_PAGE_CACHE)
void ewk_view_cached_page_restore(Evas_Object* o);
void ewk_view_cached_page_data_save(Evas_Object* o, float zoom_level, WebCore::IntPoint pos);
#endif

void ewk_view_did_first_visually_nonempty_layout(Evas_Object* o);

/*#if ENABLE(TIZEN_OFFSET_UPDATE)*/
//void ewk_view_tiled_offset_update(Evas_Object* o);
/*#endif*/

#if ENABLE(TIZEN_NONEMPTY_LAYOUT)
/*
   Missed code during upversioning:
   commit 69ff5d612b2913e6dbaa4caac11cb5753c29ba74
*/
void ewk_view_transition_to_commited_for_newpage(Evas_Object* o);

/*
   Missed code during upversioning:
   commit f5bca62e02ebccb5f7d4e37b2bac0e81ddb3f673
*/
void ewk_view_dispatch_did_finish_loading(Evas_Object* o);
#endif

void ewk_view_download_request(Evas_Object* ewkView, Ewk_Download* download);

void ewk_view_editor_client_contents_changed(Evas_Object* ewkView);
void ewk_view_editor_client_selection_changed(Evas_Object* ewkView);

bool ewk_view_focus_can_cycle(Evas_Object* ewkView, Ewk_Focus_Direction direction);
void ewk_view_frame_view_creation_notify(Evas_Object* ewkView);

#if ENABLE(NETSCAPE_PLUGIN_API)
void ewk_view_js_window_object_clear(Evas_Object* ewkView, Evas_Object* frame);
#endif

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
void ewk_view_device_size_get(const Evas_Object* o, float *w, float *h);
WebCore::ViewportAttributes ewk_viewport_attributes_optimize(WebCore::ViewportAttributes attributes, int device_resolution_width, int device_resolution_height, float device_width, float device_height);
#endif

#if ENABLE(TOUCH_EVENTS)
void ewk_view_need_touch_events_set(Evas_Object*, bool needed);
bool ewk_view_need_touch_events_get(const Evas_Object*);
#endif

#if ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
/* Enables/disables repeating events on events rect, if enabled native events will come to plugins directly */
EAPI void ewk_view_events_repeat_to_plugin(Evas_Object* o, Eina_Bool enabled);
void ewk_view_events_handled_by_plugin_changed(Evas_Object* o, Eina_Bool newState);
#endif

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
void ewk_view_get_plugin_storage(Evas_Object* o , PluginStorage* pluginStorage);
#endif

Ewk_History_Item *ewk_history_item_new_from_core(WebCore::HistoryItem *core);
Ewk_History* ewk_history_new(WebCore::BackForwardListImpl* history);
void ewk_history_free(Ewk_History* history);

#if ENABLE(CONTEXT_MENUS)
Ewk_Context_Menu* ewk_context_menu_new(Evas_Object* view, WebCore::ContextMenuController* controller);
bool ewk_context_menu_free(Ewk_Context_Menu* menu);
void ewk_context_menu_item_append(Ewk_Context_Menu* menu, WebCore::ContextMenuItem& core);
Ewk_Context_Menu* ewk_context_menu_customize(Ewk_Context_Menu* menu);
void ewk_context_menu_show(Ewk_Context_Menu* menu);
#endif

const Eina_Rectangle* ewk_view_repaints_pop(Ewk_View_Private_Data* priv, size_t* count);
const Ewk_Scroll_Request* ewk_view_scroll_requests_get(const Ewk_View_Private_Data* priv, size_t* count);

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
void ewk_view_repaint_add(Evas_Object* o, Evas_Coord x, Evas_Coord y, Evas_Coord w, Evas_Coord h);
#else
void ewk_view_repaint_add(Ewk_View_Private_Data* priv, Evas_Coord x, Evas_Coord y, Evas_Coord width, Evas_Coord height);
#endif

void ewk_view_layout_if_needed_recursive(Ewk_View_Private_Data* priv);

Ewk_Window_Features* ewk_window_features_new_from_core(const WebCore::WindowFeatures* core);

Evas_Object* ewk_frame_add(Evas* canvas);
bool ewk_frame_init(Evas_Object* ewkFrame, Evas_Object* view, WebCore::Frame* frame);
bool ewk_frame_child_add(Evas_Object* ewkFrame, WTF::PassRefPtr<WebCore::Frame> child, const WTF::String& name, const WebCore::KURL& url, const WTF::String& referrer);
void ewk_frame_view_set(Evas_Object* ewkFrame, Evas_Object* newParent);

WebCore::Frame* ewk_frame_core_get(const Evas_Object* ewkFrame);
void ewk_frame_core_gone(Evas_Object* ewkFrame);

void ewk_frame_load_started(Evas_Object* ewkFrame);
void ewk_frame_load_provisional(Evas_Object* ewkFrame);
void ewk_frame_load_firstlayout_finished(Evas_Object* ewkFrame);
void ewk_frame_load_firstlayout_nonempty_finished(Evas_Object* ewkFrame);
void ewk_frame_load_document_finished(Evas_Object* ewkFrame);
void ewk_frame_load_finished(Evas_Object* ewkFrame, const char* errorDomain, int errorCode, bool isCancellation, const char* errorDescription, const char* failingUrl);
void ewk_frame_load_error(Evas_Object* ewkFrame, const char* errorDomain, int errorCode, bool isCancellation, const char* errorDescription, const char* failingUrl);
void ewk_frame_load_progress_changed(Evas_Object* ewkFrame);

void ewk_frame_request_will_send(Evas_Object* ewkFrame, Ewk_Frame_Resource_Request* request);
void ewk_frame_request_assign_identifier(Evas_Object* ewkFrame, const Ewk_Frame_Resource_Request* request);
void ewk_frame_view_state_save(Evas_Object* ewkFrame, WebCore::HistoryItem* item);

void ewk_frame_did_perform_first_navigation(Evas_Object* ewkFrame);

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
Eina_Bool ewk_view_contents_size_change_possible(Evas_Object* o, Evas_Coord w, Evas_Coord h);
#endif
void ewk_frame_contents_size_changed(Evas_Object* ewkFrame, Evas_Coord width, Evas_Coord height);
void ewk_frame_title_set(Evas_Object* ewkFrame, const char* title);

void ewk_frame_view_create_for_view(Evas_Object* ewkFrame, Evas_Object* view);
bool ewk_frame_uri_changed(Evas_Object* ewkFrame);
void ewk_frame_force_layout(Evas_Object* ewkFrame);

WTF::PassRefPtr<WebCore::Widget> ewk_frame_plugin_create(Evas_Object* ewkFrame, const WebCore::IntSize& pluginSize, WebCore::HTMLPlugInElement* element, const WebCore::KURL& url, const WTF::Vector<WTF::String>& paramNames, const WTF::Vector<WTF::String>& paramValues, const WTF::String& mimeType, bool loadManually);

bool ewk_view_navigation_policy_decision(Evas_Object* ewkView, Ewk_Frame_Resource_Request* request);

void ewk_view_contents_size_changed(Evas_Object* ewkView, Evas_Coord width, Evas_Coord height);

WebCore::FloatRect ewk_view_page_rect_get(const Evas_Object* ewkView);

const char* ewk_settings_default_user_agent_get();

void ewk_frame_editor_client_contents_changed(Evas_Object* ewkFrame);
void ewk_frame_editor_client_selection_changed(Evas_Object* ewkFrame);

/** TIZEN Internal APIs */

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN) && ENABLE(TIZEN_EVAS_OBJECT_PLUGIN_ORDER)
void ewk_frame_reorder_plugin(Evas_Object* o, WebCore::RenderEmbeddedObject* renderObject);
#endif

#if ENABLE(TIZEN_ISF_PORT)
Ecore_IMF_Context* getImContextFromeView(Evas_Object *webview);
#endif

#if ENABLE(TIZEN_SHOULD_ALLOW_OPEN_URL)
Eina_Bool ewk_should_allow_open_uri(Evas_Object* o, const char* uri);
#endif

#if ENABLE(TIZEN_ISF_PORT)
void ewk_view_notify_imf_about_to_be_shown(Evas_Object *webview, Ecore_IMF_Context* context);
#endif

#if ENABLE(TIZEN_INSTALL_CONTENT)
void ewk_context_menu_image_save_as_set(Ewk_Context_Menu *o, const char* file_name);
void ewk_context_menu_image_send_via_email_set(Ewk_Context_Menu *o, const char* file_path);
void ewk_context_menu_image_send_via_message_set(Ewk_Context_Menu *o, const char* file_path);
#endif

#if ENABLE(TIZEN_POLICY_DECISION)
Ewk_Policy_Decision* 
ewk_policy_decision_new(Evas_Object* frame, WebCore::FramePolicyFunction);
#endif
// Ewk_Network_Request* ewk_network_request_new_with_core_request(const WebCore::ResourceRequest& resourceRequest);

#if ENABLE(TIZEN_PASSWORD_MANAGER)
void ewk_frame_submit_clicked(Evas_Object *o, const char *username, const char *password, const char *url);
#endif

#if ENABLE(TIZEN_DYNAMIC_LOADED_PLUGINS)
Eina_Bool _ewk_dynamic_loaded_plugins_set(Evas_Object *o, Eina_Bool enable);
#endif

#if USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)
void ewk_view_root_graphics_layer_set(Evas_Object* o, WebCore::GraphicsLayer* graphicsLayer);
void ewk_view_mark_for_sync(Evas_Object* o, bool b);

void ewk_view_compositor_create(Evas_Object* o);

#if ENABLE(TIZEN_WEBKIT_EFL_DRT)
EAPI WebCore::GraphicsContext3D* ewk_view_accelerated_compositing_context_get(Evas_Object* o);
EAPI Evas_Object* ewk_view_evas_gl_object_create(Evas_Object *o, Evas_Native_Surface *nativeSurface, int x, int y, int w, int h);
#else
WebCore::GraphicsContext3D* ewk_view_accelerated_compositing_context_get(Evas_Object* o);
Evas_Object* ewk_view_evas_gl_object_create(Evas_Object *o, Evas_Native_Surface *nativeSurface, int x, int y, int w, int h);
#endif

Evas_Object* ewk_view_evas_object_for_compositing_create(Evas_Object* o);

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
void ewk_view_add_or_update_scrolling_layer(Evas_Object* ewkView, WebCore::PlatformLayer* scrollingLayer, WebCore::PlatformLayer* contentsLayer, const WebCore::IntSize& scrollSize);
void ewk_view_remove_scrolling_layer(Evas_Object* ewkView, WebCore::PlatformLayer* scrollingLayer, WebCore::PlatformLayer* contentsLayer);
#endif
#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
cairo_device_t* ewk_view_get_shared_cairo_device(Evas_Object* o);
#endif
// #endif
#endif // USE(ACCELERATED_COMPOSITING) && ENABLE(TIZEN_ACCELERATED_COMPOSITING)

/**
 * @fn Eina_Bool ewk_view_input_element_value_check(const char* value, Ewk_Dom_Input_Picker_Type type)
 * @brief Check DOM-element and attribute type for UI picker
 * @internal
 * @param [in] value A value for validation checking
 * @param [in] type For validation checking type of input element
 * @return true if value is valid; false if not
 */
Eina_Bool ewk_view_input_element_value_check(const char* value, Ewk_Dom_Input_Picker_Type type);

#if ENABLE(TIZEN_WEAK_SCROLL)
Eina_Bool ewk_frame_weak_scroll_moving_viewport_get(Evas_Object *o);
#endif

#if ENABLE(TIZEN_RECORDING_SURFACE)
int ewk_view_recording_surface_set_status_get(Ewk_View_Private_Data* priv, int status);
void ewk_view_recording_surface_set_base_if_needed(Evas_Object *o);
Eina_Bool ewk_view_recording_surface_set_paint_contents(Ewk_View_Private_Data *priv, cairo_t *cr, const Eina_Rectangle *area);
#endif

#if ENABLE(TIZEN_SOUP_CACHE)
Eina_Bool ewk_cache_soup_disable(Eina_Bool disable);
unsigned ewk_cache_soup_min_dead_bytes_get();
void ewk_cache_soup_min_dead_bytes_set(unsigned val);
unsigned ewk_cache_soup_max_dead_bytes_get();
void ewk_cache_soup_max_dead_bytes_set(unsigned val);
void ewk_cache_soup_max_total_bytes_set(unsigned val);
unsigned ewk_cache_soup_max_total_bytes_get();
Eina_Bool ewk_cache_soup_init(const char* cachePath, Eina_Bool shared);
Eina_Bool ewk_cache_soup_load();
Eina_Bool ewk_cache_soup_dump();
Eina_Bool ewk_cache_soup_flush();
void ewk_cache_soup_finalize();
Eina_Bool ewk_cache_soup_clear();
Eina_Bool ewk_cache_soup_max_size_set(unsigned int size);
unsigned int ewk_cache_soup_max_size_get();
#endif

#if ENABLE(TIZEN_WEBKIT_EFL_DRT)
EAPI char*        ewk_frame_counter_value_by_element_id_get(const Evas_Object* o, const char* element_id);
EAPI WTF::String  ewk_frame_inner_text_get(const Evas_Object* o);
EAPI char*        ewk_frame_render_tree_dump_get(const Evas_Object* o);
EAPI char*        ewk_frame_response_mime_type_get(const Evas_Object* o);
EAPI Eina_Bool    ewk_frame_animation_pause(const Evas_Object* o, const char* name, const char* elementId, double time);
EAPI unsigned     ewk_frame_animation_active_number_get(const Evas_Object* o);
EAPI void         ewk_frame_animation_suspend(const Evas_Object *o);
EAPI void         ewk_frame_animation_resume(const Evas_Object *o);
EAPI Eina_Bool    ewk_frame_svg_animation_pause(const Evas_Object* o, const char* animationId, const char* elementId, double time);
EAPI Eina_Bool    ewk_frame_transition_pause(const Evas_Object* o, const char* name, const char* elementId, double time);
EAPI Eina_List*   ewk_frame_children_get(const Evas_Object* o);
EAPI int          ewk_frame_page_number_by_element_id_get(const Evas_Object* o, const char* element_id, float pageWidth, float pageHeight);
EAPI int          ewk_frame_page_number_get(const Evas_Object* o, float pageWidth, float pageHeight);
EAPI void         ewk_frame_opener_clear(const Evas_Object* o);
EAPI void         ewk_frame_name_clear(Evas_Object*);
EAPI void         ewk_util_javascript_gc_collect(void);
EAPI void         ewk_util_javascript_gc_alternate_thread_collect(const Eina_Bool waitUntilDone);
EAPI unsigned     ewk_util_javascript_gc_object_count_get(void);
EAPI Eina_Bool    ewk_frame_selection_rectangle_get(const Evas_Object* o, int* x, int* y, int* width, int* height);
EAPI void         ewk_view_page_scale(const Evas_Object* o, float scaleFactor, float x, float y);
EAPI Eina_Bool    ewk_view_text_search_with_options(const Evas_Object *o, const char *string, WebCore::FindOptions findOptions);
EAPI char        *ewk_history_item_target_get(const Ewk_History_Item *item);
EAPI Eina_Bool    ewk_history_item_target_is(const Ewk_History_Item *item);
EAPI Eina_List   *ewk_history_item_children_get(const Ewk_History_Item* item);
EAPI unsigned int ewk_frame_pending_unload_event_count_get(const Evas_Object* o);
EAPI WTF::String  ewk_frame_suitable_drt_name_get(const Evas_Object* o);
#endif

#if ENABLE(TIZEN_NOTIFICATION)
#if ENABLE(NOTIFICATIONS)
WebCore::NotificationPresenter* ewk_view_notification_presenter_get(const Evas_Object* ewkView);
void ewk_view_notification_show(Evas_Object* ewkView, WebCore::Notification* notification);
void ewk_view_notification_html_show(Evas_Object* ewkView, WebCore::Notification* notification);
void ewk_view_notification_cancel(Evas_Object* ewkView, WebCore::Notification* notification);
void ewk_view_notification_request_permission(Evas_Object* ewkView, const char* domain);
#endif
#endif

void ewk_frame_mixed_content_displayed_set(Evas_Object* ewkFrame, bool hasDisplayed);
void ewk_frame_mixed_content_run_set(Evas_Object* ewkFrame, bool hasRun);
void ewk_view_mixed_content_displayed_set(Evas_Object* ewkView, bool hasDisplayed);
void ewk_view_mixed_content_run_set(Evas_Object* ewkView, bool hasRun);

#ifdef __cplusplus
}
#endif

#endif // ewk_private_h
