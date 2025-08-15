/*
 * Copyright (C) 2006 Zack Rusin <zack@kde.org>
 * Copyright (C) 2006 Apple Computer, Inc.  All rights reserved.
 * Copyright (C) 2008 Kenneth Rohde Christiansen
 * Copyright (C) 2008 Diego Gonzalez
 * Copyright (C) 2009-2010 ProFUSION embedded systems
 * Copyright (C) 2009-2010 Samsung Electronics
 * Copyright (C) 2010 Nokia Corporation and/or its subsidiary(-ies).
 *
 * All rights reserved.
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
#include "ChromeClientEfl.h"

#include "FileChooser.h"
#include "FileIconLoader.h"
#include "FloatRect.h"
#include "FrameLoader.h"
#include "FrameLoaderClientEfl.h"
#include "HitTestResult.h"
#include "IntRect.h"
#include "KURL.h"
#include "NavigationAction.h"
#include "NotImplemented.h"
#include "PlatformString.h"
#include "PopupMenuEfl.h"
#include "SearchPopupMenuEfl.h"
#include "SecurityOrigin.h"
#include "ViewportArguments.h"
#include "WindowFeatures.h"
#include "ewk_private.h"
#include <Ecore_Evas.h>
#include <Evas.h>
#if ENABLE(TIZEN_DISPLAY_MESSAGE_TO_CONSOLE)
#include <dlog/dlog.h>
#endif
#include <wtf/text/CString.h>

#if ENABLE(TIZEN_MEDIA_QUERY) || ENABLE(TIZEN_VIEWPORT_POLICY)
#include <Ecore_X.h>
#endif

#if ENABLE(TIZEN_GEOLOCATION)
#include "Geolocation.h"

ewk_geolocation_permission_dialog_show_callback g_geolocation_permission_dialog_show_callback = 0;
#endif

#if ENABLE(NOTIFICATIONS)
#include "NotificationPresenterClientEfl.h"
#endif

#if ENABLE(SQL_DATABASE)
#include "DatabaseDetails.h"
#include "DatabaseTracker.h"
#endif

using namespace WebCore;

static inline Evas_Object* kit(Frame* frame)
{
    if (!frame)
        return 0;

    FrameLoaderClientEfl* client = static_cast<FrameLoaderClientEfl*>(frame->loader()->client());
    return client ? client->webFrame() : 0;
}

namespace WebCore {

ChromeClientEfl::ChromeClientEfl(Evas_Object* view)
    : m_view(view)
{
    ASSERT(m_view);
}

ChromeClientEfl::~ChromeClientEfl()
{
}

void ChromeClientEfl::chromeDestroyed()
{
    delete this;
}

void ChromeClientEfl::focusedNodeChanged(Node*)
{
    notImplemented();
}

void ChromeClientEfl::focusedFrameChanged(Frame*)
{
}

FloatRect ChromeClientEfl::windowRect()
{
    Ecore_Evas* ee = 0;
    int x, y, w, h;

    ee = ecore_evas_ecore_evas_get(evas_object_evas_get(m_view));
    ecore_evas_geometry_get(ee, &x, &y, &w, &h);
    return FloatRect(x, y, w, h);
}

void ChromeClientEfl::setWindowRect(const FloatRect& rect)
{
    if (!ewk_view_setting_enable_auto_resize_window_get(m_view))
        return;

    Ecore_Evas* ee = 0;
    IntRect intrect = IntRect(rect);

    ee = ecore_evas_ecore_evas_get(evas_object_evas_get(m_view));
    ecore_evas_move(ee, intrect.x(), intrect.y());
    ecore_evas_resize(ee, intrect.width(), intrect.height());
}

FloatRect ChromeClientEfl::pageRect()
{
    return ewk_view_page_rect_get(m_view);
}

#if ENABLE(TIZEN_VIEWPORT_POLICY)
FloatRect ChromeClientEfl::innerScreenRect()
{
    Ecore_Evas* ee = 0;
    int x, y, w, h;

    // webview size should considered both height of indicator and height of controlbar for browser.
    // evas_object_geometry_get() returns height except for indicator and controlbar.
    // In case of webapp, WRT need to set webview size according to their layout decision.
    evas_object_geometry_get(m_view, &x, &y, &w, &h);

    return FloatRect(x, y, w, h);
}

FloatRect ChromeClientEfl::outerScreenRect()
{
    Ecore_Evas* ee = 0;
    int x, y, width, height;
    int indicatorHeight;

    ee = ecore_evas_ecore_evas_get(evas_object_evas_get(m_view));
    ecore_evas_geometry_get(ee, &x, &y, &width, &height);

    // Get indicator size.
    Ecore_X_Window rootWindow = ecore_x_window_root_first_get();
    ecore_x_e_illume_indicator_geometry_get(rootWindow, NULL, NULL, NULL, &indicatorHeight);

    height = height - indicatorHeight;

    return FloatRect(x, y, width, height);
}
#endif

#if ENABLE(TIZEN_MEDIA_QUERY)
int ChromeClientEfl::getDPI()
{
    return ecore_x_dpi_get();
}

double ChromeClientEfl::getDPCM()
{
    // dpi : dots per inch, dpcm : dots per centimeter
    // 1 inch = 2.54 cm
    // So, dpcm = dpi / 2.54
    int dpi = ecore_x_dpi_get();
    double dpcm = dpi / 2.54;

    return dpcm;
}
#endif

void ChromeClientEfl::focus()
{
    evas_object_focus_set(m_view, EINA_TRUE);
}

void ChromeClientEfl::unfocus()
{
    evas_object_focus_set(m_view, EINA_FALSE);
}

#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
Page* ChromeClientEfl::createWindow(Frame* frame, const FrameLoadRequest& frameLoadRequest, const WindowFeatures& features, const NavigationAction& action)
#else
Page* ChromeClientEfl::createWindow(Frame*, const FrameLoadRequest& frameLoadRequest, const WindowFeatures& features, const NavigationAction&)
#endif
{
#if ENABLE(TIZEN_FORM_SUBMIT_SUPPORT)
    // When new window is created by website's javascript, some target pages doesn't have any signs related to mobile.
    // So, our browser doesn't show the patch as mobile page. In order to fix this problem, additional parameter is added to window creation
    // function. - Gyuyoung Kim.
    Eina_Bool isMobile = EINA_FALSE;
    String url = frameLoadRequest.resourceRequest().url().string();
    if (url.startsWith("http://www.facebook.com/connect"))
        isMobile = EINA_TRUE;

    Evas_Object* newView = ewk_view_window_create(m_view, EINA_TRUE, isMobile, &features, action, frameLoadRequest.frameName());
#else
    Evas_Object* newView = ewk_view_window_create(m_view, true, &features);
#endif
    if (!newView)
        return 0;

    return ewk_view_core_page_get(newView);
}

void ChromeClientEfl::show()
{
    ewk_view_ready(m_view);
}

bool ChromeClientEfl::canRunModal()
{
    notImplemented();
    return false;
}

void ChromeClientEfl::runModal()
{
    notImplemented();
}

void ChromeClientEfl::setToolbarsVisible(bool visible)
{
    ewk_view_toolbars_visible_set(m_view, visible);
}

bool ChromeClientEfl::toolbarsVisible()
{
    bool visible;

    ewk_view_toolbars_visible_get(m_view, &visible);
    return visible;
}

void ChromeClientEfl::setStatusbarVisible(bool visible)
{
    ewk_view_statusbar_visible_set(m_view, visible);
}

bool ChromeClientEfl::statusbarVisible()
{
    bool visible;

    ewk_view_statusbar_visible_get(m_view, &visible);
    return visible;
}

void ChromeClientEfl::setScrollbarsVisible(bool visible)
{
    ewk_view_scrollbars_visible_set(m_view, visible);
}

bool ChromeClientEfl::scrollbarsVisible()
{
    bool visible;

    ewk_view_scrollbars_visible_get(m_view, &visible);
    return visible;
}

void ChromeClientEfl::setMenubarVisible(bool visible)
{
    ewk_view_menubar_visible_set(m_view, visible);
}

bool ChromeClientEfl::menubarVisible()
{
    bool visible;

    ewk_view_menubar_visible_get(m_view, &visible);
    return visible;
}

void ChromeClientEfl::createSelectPopup(PopupMenuClient* client, int selected, const IntRect& rect)
{
    ewk_view_popup_new(m_view, client, selected, rect);
}

bool ChromeClientEfl::destroySelectPopup()
{
    return ewk_view_popup_destroy(m_view);
}

void ChromeClientEfl::setResizable(bool)
{
    notImplemented();
}

void ChromeClientEfl::closeWindowSoon()
{
    ewk_view_window_close(m_view);
}

bool ChromeClientEfl::canTakeFocus(FocusDirection coreDirection)
{
    // This is called when cycling through links/focusable objects and we
    // reach the last focusable object.
    ASSERT(coreDirection == FocusDirectionForward || coreDirection == FocusDirectionBackward);

    Ewk_Focus_Direction direction = static_cast<Ewk_Focus_Direction>(coreDirection);

    return !ewk_view_focus_can_cycle(m_view, direction);
}

void ChromeClientEfl::takeFocus(FocusDirection)
{
    unfocus();
}

bool ChromeClientEfl::canRunBeforeUnloadConfirmPanel()
{
    return true;
}

bool ChromeClientEfl::runBeforeUnloadConfirmPanel(const String& message, Frame* frame)
{
    return runJavaScriptConfirm(frame, message);
}

#if ENABLE(TIZEN_DISPLAY_MESSAGE_TO_CONSOLE)
void ChromeClientEfl::addMessageToConsole(MessageSource, MessageType, MessageLevel level, const String& message,
#else
void ChromeClientEfl::addMessageToConsole(MessageSource, MessageType, MessageLevel, const String& message,
#endif
                                          unsigned int lineNumber, const String& sourceID)
{
    ewk_view_add_console_message(m_view, message.utf8().data(), lineNumber, sourceID.utf8().data());
#if ENABLE(TIZEN_DISPLAY_MESSAGE_TO_CONSOLE)
    // console.debug and console.info have the same behavior as console.log
    switch (level) {
    case WarningMessageLevel:
        SLOG(LOG_WARN, "ConsoleMessage", "%s:%d:%s", sourceID.utf8().data(), lineNumber, message.utf8().data());
        break;
    case ErrorMessageLevel:
        SLOG(LOG_ERROR, "ConsoleMessage", "%s:%d:%s", sourceID.utf8().data(), lineNumber, message.utf8().data());
        break;
    case LogMessageLevel:
        SLOG(LOG_DEBUG, "ConsoleMessage", "%s:%d:%s", sourceID.utf8().data(), lineNumber, message.utf8().data());
        break;
    default:
        SLOG(LOG_INFO, "ConsoleMessage", "%s:%d:%s", sourceID.utf8().data(), lineNumber, message.utf8().data());
        break;
    }
#endif
}

void ChromeClientEfl::runJavaScriptAlert(Frame* frame, const String& message)
{
    ewk_view_run_javascript_alert(m_view, kit(frame), message.utf8().data());
}

bool ChromeClientEfl::runJavaScriptConfirm(Frame* frame, const String& message)
{
    return ewk_view_run_javascript_confirm(m_view, kit(frame), message.utf8().data());
}

bool ChromeClientEfl::runJavaScriptPrompt(Frame* frame, const String& message, const String& defaultValue, String& result)
{
    char* value = 0;
    ewk_view_run_javascript_prompt(m_view, kit(frame), message.utf8().data(), defaultValue.utf8().data(), &value);
    if (value) {
        result = String::fromUTF8(value);
        free(value);
        return true;
    }
    return false;
}

void ChromeClientEfl::setStatusbarText(const String& string)
{
    ewk_view_statusbar_text_set(m_view, string.utf8().data());
}

bool ChromeClientEfl::shouldInterruptJavaScript()
{
    return ewk_view_should_interrupt_javascript(m_view);
}

KeyboardUIMode ChromeClientEfl::keyboardUIMode()
{
    return KeyboardAccessTabsToLinks;
}

IntRect ChromeClientEfl::windowResizerRect() const
{
    notImplemented();
    // Implementing this function will make repaint being
    // called during resize, but as this will be done with
    // a minor delay it adds a weird "filling" effect due
    // to us using an evas image for showing the cairo
    // context. So instead of implementing this function
    // we call paint directly during resize with
    // the new object size as its argument.
    return IntRect();
}

#if ENABLE(TIZEN_REGISTER_PROTOCOL_HANDLER)
void ChromeClientEfl::registerProtocolHandler(const String& scheme, const String& baseURL, const String& url, const String& title)
{
    ewk_custom_hanlders_register_protocol_handlers(m_view, scheme.utf8().data(), baseURL.utf8().data(), url.utf8().data(), title.utf8().data());
}
#endif

#if ENABLE(TIZEN_REGISTER_CONTENT_HANDLER)
void ChromeClientEfl::registerContentHandler(const String& mimeType, const String& baseURL, const String& url, const String& title)
{
    ewk_custom_hanlders_register_content_handlers(m_view, mimeType.utf8().data(), baseURL.utf8().data(), url.utf8().data(), title.utf8().data());
}
#endif

#if ENABLE(TIZEN_SEARCH_PROVIDER)
void ChromeClientEfl::addSearchProvider(const String& baseURL, const String& engineURL)
{
    ewk_search_provider_add_search_provider(m_view, baseURL.utf8().data(), engineURL.utf8().data());
}

unsigned long ChromeClientEfl::isSearchProviderInstalled(const String& baseURL, const String& engineURL)
{
    return ewk_search_provider_is_search_provider_installed(m_view, baseURL.utf8().data(), engineURL.utf8().data());
}
#endif

#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
bool ChromeClientEfl::canContentsSizeChange(Frame* frame, const IntSize& size) const
{
    if (ewk_view_frame_main_get(m_view) == kit(frame))
        return ewk_view_contents_size_change_possible(m_view, size.width(), size.height());

    return true;
}
#endif

void ChromeClientEfl::contentsSizeChanged(Frame* frame, const IntSize& size) const
{
    ewk_frame_contents_size_changed(kit(frame), size.width(), size.height());
    if (ewk_view_frame_main_get(m_view) == kit(frame))
        ewk_view_contents_size_changed(m_view, size.width(), size.height());
}

IntRect ChromeClientEfl::rootViewToScreen(const IntRect& rect) const
{
#if ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    // mariusz.g@samsung.com
    IntRect result(rect);
    float zoomRatio = ewk_view_zoom_get(m_view);
    result.setX((int)(zoomRatio * rect.x()));
    result.setY((int)(zoomRatio * rect.y()));
    result.setWidth((int)(zoomRatio * rect.width()));
    result.setHeight((int)(zoomRatio * rect.height()));
    return result;
#else
    notImplemented();
    return rect;
#endif
}

IntPoint ChromeClientEfl::screenToRootView(const IntPoint& point) const
{
    notImplemented();
    return point;
}

PlatformPageClient ChromeClientEfl::platformPageClient() const
{
    return m_view;
}

void ChromeClientEfl::scrollbarsModeDidChange() const
{
}

void ChromeClientEfl::mouseDidMoveOverElement(const HitTestResult& hit, unsigned modifierFlags)
{
    // FIXME, compare with old link, look at Qt impl.
    bool isLink = hit.isLiveLink();
    if (isLink) {
        KURL url = hit.absoluteLinkURL();
        if (!url.isEmpty() && url != m_hoveredLinkURL) {
            const char* link[2];
            TextDirection dir;
            CString urlStr = url.string().utf8();
            CString titleStr = hit.title(dir).utf8();
            link[0] = urlStr.data();
            link[1] = titleStr.data();
            ewk_view_mouse_link_hover_in(m_view, link);
            m_hoveredLinkURL = url;
        }
    } else if (!isLink && !m_hoveredLinkURL.isEmpty()) {
        ewk_view_mouse_link_hover_out(m_view);
        m_hoveredLinkURL = KURL();
    }
}

void ChromeClientEfl::setToolTip(const String& toolTip, TextDirection)
{
    ewk_view_tooltip_text_set(m_view, toolTip.utf8().data());
}

void ChromeClientEfl::print(Frame* frame)
{
    notImplemented();
}

void ChromeClientEfl::reachedMaxAppCacheSize(int64_t spaceNeeded)
{
    // FIXME: Free some space.
    notImplemented();
}

void ChromeClientEfl::reachedApplicationCacheOriginQuota(SecurityOrigin*, int64_t)
{
    notImplemented();
}

#if ENABLE(TOUCH_EVENTS)
void ChromeClientEfl::needTouchEvents(bool needed)
{
    ewk_view_need_touch_events_set(m_view, needed);
}
#endif

#if ENABLE(TIZEN_EVAS_OBJECT_PLUGIN)
void ChromeClientEfl::getPluginStorage(PluginStorage* pluginStorage)
{
    ewk_view_get_plugin_storage(m_view , pluginStorage);
}
#if ENABLE(TIZEN_SUPPORT_PLUGINS) && ENABLE(TIZEN_DONT_PAN_OVER_SOME_PLUGINS)
void ChromeClientEfl::repeatEventsToPlugin(bool enabled)
{
    ewk_view_events_repeat_to_plugin(m_view, enabled);
}

void ChromeClientEfl::eventsHandledByPluginChanged(bool newState)
{
    ewk_view_events_handled_by_plugin_changed(m_view, newState);
}
#endif
#endif

#if ENABLE(SQL_DATABASE)
void ChromeClientEfl::exceededDatabaseQuota(Frame* frame, const String& databaseName)
{
    uint64_t quota;
    SecurityOrigin* origin = frame->document()->securityOrigin();

    DatabaseDetails details = DatabaseTracker::tracker().detailsForNameAndOrigin(databaseName, origin);
    quota = ewk_view_exceeded_database_quota(m_view,
                                             kit(frame), databaseName.utf8().data(),
                                             details.currentUsage(), details.expectedUsage());

    /* if client did not set quota, and database is being created now, the
     * default quota is applied
     */
    if (!quota && !DatabaseTracker::tracker().hasEntryForOrigin(origin))
        quota = ewk_settings_web_database_default_quota_get();

    DatabaseTracker::tracker().setQuota(origin, quota);
}
#endif

#if ENABLE(NOTIFICATIONS)
NotificationPresenter* ChromeClientEfl::notificationPresenter() const
{
#if ENABLE(TIZEN_NOTIFICATION)
    return ewk_view_notification_presenter_get(m_view);
#endif
    notImplemented();
    return 0;
}
#endif

void ChromeClientEfl::runOpenPanel(Frame* frame, PassRefPtr<FileChooser> prpFileChooser)
{
    RefPtr<FileChooser> chooser = prpFileChooser;
    Eina_List* selectedFilenames = 0;
    void* filename;
    Vector<String> filenames;

    const FileChooserSettings& settings = chooser->settings();
    bool confirm = ewk_view_run_open_panel(m_view, kit(frame), settings.allowsMultipleFiles, settings.acceptMIMETypes, &selectedFilenames);

    if (!confirm)
        return;

    EINA_LIST_FREE(selectedFilenames, filename) {
        filenames.append((char*)filename);
        free(filename);
    }

    if (chooser->settings().allowsMultipleFiles)
        chooser->chooseFiles(filenames);
    else
        chooser->chooseFile(filenames[0]);
}

void ChromeClientEfl::formStateDidChange(const Node*)
{
    notImplemented();
}

void ChromeClientEfl::setCursor(const Cursor&)
{
    notImplemented();
}

void ChromeClientEfl::setCursorHiddenUntilMouseMoves(bool)
{
    notImplemented();
}

#if ENABLE(TIZEN_GEOLOCATION)
void ChromeClientEfl::requestGeolocationPermissionForFrame(Frame* frame, Geolocation* geolocation)
{
    // See the comment in WebCore/page/ChromeClient.h
    if (g_geolocation_permission_dialog_show_callback) {
       g_geolocation_permission_dialog_show_callback(
          geolocation,
          frame->document()->url().host().latin1().data()
       );
    }

    evas_object_smart_callback_call(m_view, "geolocation,request", kit(frame));
}
#else
void ChromeClientEfl::requestGeolocationPermissionForFrame(Frame*, Geolocation*)
{
    // See the comment in WebCore/page/ChromeClient.h
    notImplemented();
}
#endif

#if ENABLE(TIZEN_GEOLOCATION)
void ChromeClientEfl::cancelGeolocationPermissionRequestForFrame(Frame* frame, Geolocation*)
#else
void ChromeClientEfl::cancelGeolocationPermissionRequestForFrame(Frame*, Geolocation*)
#endif
{
#if ENABLE(TIZEN_GEOLOCATION)
    evas_object_smart_callback_call(m_view, "geolocation,request,cancel", kit(frame));
#else
    notImplemented();
#endif
}

void ChromeClientEfl::cancelGeolocationPermissionForFrame(Frame*, Geolocation*)
{
    notImplemented();
}

void ChromeClientEfl::invalidateContents(const IntRect& updateRect, bool immediate)
{
    notImplemented();
}

void ChromeClientEfl::invalidateRootView(const IntRect& updateRect, bool immediate)
{
    notImplemented();
}

void ChromeClientEfl::invalidateContentsAndRootView(const IntRect& updateRect, bool immediate)
{
    if (updateRect.isEmpty())
        return;

    Evas_Coord x, y, w, h;

    x = updateRect.x();
    y = updateRect.y();
    w = updateRect.width();
    h = updateRect.height();

    ewk_view_repaint(m_view, x, y, w, h);
}

void ChromeClientEfl::invalidateContentsForSlowScroll(const IntRect& updateRect, bool immediate)
{
#if ENABLE(TIZEN_OFFSET_UPDATE)
    ewk_view_tiled_offset_update(m_view);
#endif
    invalidateContentsAndRootView(updateRect, immediate);
}

void ChromeClientEfl::scroll(const IntSize& scrollDelta, const IntRect& rectToScroll, const IntRect& clipRect)
{
    ewk_view_scroll(m_view, scrollDelta.width(), scrollDelta.height(), rectToScroll.x(), rectToScroll.y(), rectToScroll.width(), rectToScroll.height(), clipRect.x(), clipRect.y(), clipRect.width(), clipRect.height());
}

void ChromeClientEfl::cancelGeolocationPermissionRequestForFrame(Frame*)
{
    notImplemented();
}

void ChromeClientEfl::iconForFiles(const Vector<String, 0u>&, PassRefPtr<FileChooser>)
{
    notImplemented();
}

void ChromeClientEfl::loadIconForFiles(const Vector<String>&, FileIconLoader*)
{
    notImplemented();
}

void ChromeClientEfl::dispatchViewportPropertiesDidChange(const ViewportArguments& arguments) const
{
    ewk_view_viewport_attributes_set(m_view, arguments);
}

bool ChromeClientEfl::selectItemWritingDirectionIsNatural()
{
    return true;
}

bool ChromeClientEfl::selectItemAlignmentFollowsMenuWritingDirection()
{
    return false;
}

bool ChromeClientEfl::hasOpenedPopup() const
{
    notImplemented();
    return false;
}

PassRefPtr<PopupMenu> ChromeClientEfl::createPopupMenu(PopupMenuClient* client) const
{
    return adoptRef(new PopupMenuEfl(client));
}

PassRefPtr<SearchPopupMenu> ChromeClientEfl::createSearchPopupMenu(PopupMenuClient* client) const
{
    return adoptRef(new SearchPopupMenuEfl(client));
}

#if USE(ACCELERATED_COMPOSITING)
void ChromeClientEfl::attachRootGraphicsLayer(Frame* frame, GraphicsLayer* graphicsLayer)
{
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    if (m_view)
        ewk_view_root_graphics_layer_set(m_view, graphicsLayer);
#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
}

void ChromeClientEfl::setNeedsOneShotDrawingSynchronization()
{
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    // Do nothing
#endif
}

void ChromeClientEfl::scheduleCompositingLayerSync()
{
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    if (m_view)
        ewk_view_mark_for_sync(m_view, false);
#endif // ENABLE(TIZEN_ACCELERATED_COMPOSITING)
}

bool ChromeClientEfl::allowsAcceleratedCompositing() const
{
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    Settings* settings = ewk_view_core_page_get(m_view)->settings();
    return settings->acceleratedCompositingEnabled();
#endif
}

ChromeClient::CompositingTriggerFlags ChromeClientEfl::allowedCompositingTriggers() const
{
#if ENABLE(TIZEN_ACCELERATED_COMPOSITING)
    CompositingTriggerFlags flags = 0;
    Settings* settings = ewk_view_core_page_get(m_view)->settings();

    if (settings->acceleratedCompositingFor3DTransformsEnabled())
        flags |= ThreeDTransformTrigger;

    if (settings->acceleratedCompositingForVideoEnabled())
        flags |= VideoTrigger;

    if (settings->acceleratedCompositingForPluginsEnabled())
        flags |= PluginTrigger;

    if (settings->acceleratedCompositingForAnimationEnabled())
        flags |= AnimationTrigger;

    if (settings->acceleratedCompositingForCanvasEnabled())
        flags |= CanvasTrigger;

    return flags;
#endif
}

#if ENABLE(TIZEN_CSS_OVERFLOW_SCROLL_ACCELERATION)
void ChromeClientEfl::addOrUpdateScrollingLayer(Node*, PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer, const IntSize& scrollSize)
{
    ewk_view_add_or_update_scrolling_layer(m_view, scrollingLayer, contentsLayer, scrollSize);
}

void ChromeClientEfl::removeScrollingLayer(Node*, PlatformLayer* scrollingLayer, PlatformLayer* contentsLayer)
{
    ewk_view_remove_scrolling_layer(m_view, scrollingLayer, contentsLayer);
}
#endif

#if ENABLE(TIZEN_CANVAS_CAIRO_GLES_RENDERING)
void* ChromeClientEfl::sharedCairoDevice()
{
    return (void*)ewk_view_get_shared_cairo_device(m_view);
}
#endif
#endif

#if ENABLE(TIZEN_SHOULD_ALLOW_OPEN_URL)
bool ChromeClientEfl::shouldAllowOpenUrl(const char* url)
{
    return static_cast<bool>(ewk_should_allow_open_uri( m_view, url ));
}
#endif

#if ENABLE(FULLSCREEN_API)
bool ChromeClientEfl::supportsFullScreenForElement(const WebCore::Element* element, bool withKeyboard)
{
#if ENABLE(TIZEN_FULLSCREEN_API)
    Settings* settings = ewk_view_core_page_get(m_view)->settings();
    return settings->fullScreenEnabled();
#endif

    if (withKeyboard)
        return false;

    return true;
}

void ChromeClientEfl::enterFullScreenForElement(WebCore::Element* element)
{
    element->document()->webkitWillEnterFullScreenForElement(element);
    element->document()->webkitDidEnterFullScreenForElement(element);
}

void ChromeClientEfl::exitFullScreenForElement(WebCore::Element* element)
{
    element->document()->webkitWillExitFullScreenForElement(element);
    element->document()->webkitDidExitFullScreenForElement(element);
}
#endif

#if ENABLE(TIZEN_SUPPORT_WEBAPP_META_TAG)
bool ChromeClientEfl::getStandaloneStatus()
{
    bool standalone = true;
    evas_object_smart_callback_call(m_view, "webapp,metatag,standalone", (void*)&standalone);
    return standalone;
}
#endif

}
