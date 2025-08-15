/*
 * Copyright (C) 2011 Samsung Electronics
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
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. AND ITS CONTRIBUTORS ``AS IS''
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL APPLE INC. OR ITS CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "PageClientImpl.h"

#include "DrawingAreaMessages.h"
#include "NativeWebKeyboardEvent.h"
#include "NotImplemented.h"
#include "TransformationMatrix.h"
#include "WebContext.h"
#include "WebContextMenuProxy.h"
#include "WebPageProxy.h"

#if OS(TIZEN)
#include "Editor.h"
#include "EflScreenUtilities.h"
#include "WebContextMenuProxyEfl.h"
#include "WebPageGroup.h"
#include "WebPopupMenuProxyEfl.h"
#include "WebPreferences.h"
#include "ewk_private.h"
#include <Ecore_Evas.h>
#include <Ecore_X.h>

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
#include "MainFrameScrollbarEfl.h"
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE) && !ENABLE(TIZEN_WEBKIT2_TILED_AC)
#include "TiledDrawingAreaProxy.h"
#else
#include "DrawingAreaProxyImpl.h"
#endif
#endif

using namespace WebCore;

namespace WebKit {

#if OS(TIZEN)
static Eina_Bool imfPreeditChangedCb(void* client, int type, void *event)
{
    return static_cast<PageClientImpl*>(client)->imContextPreeditChanged(static_cast<Ecore_IMF_Event_Commit*>(event));
}

static Eina_Bool imfEventCommittedCb(void* client, int type, void *event)
{
    return static_cast<PageClientImpl*>(client)->imContextCommitted(static_cast<Ecore_IMF_Event_Commit*>(event));
    return ECORE_CALLBACK_PASS_ON;
}

static void imfInputPanelStateEventCb(void *client, Ecore_IMF_Context *ctx, int value)
{
    PageClientImpl* pageClient = static_cast<PageClientImpl*>(client);
    if (value == ECORE_IMF_INPUT_PANEL_STATE_HIDE)
        pageClient->page()->viewStateDidChange(WebPageProxy::ViewIsFocused | WebPageProxy::ViewWindowIsActive);
    else if (value == ECORE_IMF_INPUT_PANEL_STATE_SHOW)
        pageClient->page()->viewStateDidChange(WebPageProxy::ViewIsFocused | WebPageProxy::ViewWindowIsActive);

    ewk_view_input_method_state_changed(pageClient->viewWidget(), value);
}
#endif

PageClientImpl::PageClientImpl(WebContext* context, WebPageGroup* pageGroup, Evas_Object* viewWidget)
    : m_viewWidget(viewWidget)
#if OS(TIZEN)
    , m_viewportArguments()
    , m_viewportConstraints()
    , m_viewFocused(false)
    , m_viewWindowActive(true)
    , m_preventNextCompositionCommit(false)
    , m_areLayoutAndScaleInitialized(false)
    , m_inputMethod(0)
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    , m_gestureState(GestureInactive)
#endif
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    , m_evasGL(0)
    , m_context(0)
    , m_surface(0)
#endif
#endif
{
    m_page = context->createWebPage(this, pageGroup);
    m_page->initializeWebPage();

#if OS(TIZEN)
    m_event_imf_changed = ecore_event_handler_add(ECORE_IMF_EVENT_PREEDIT_CHANGED, imfPreeditChangedCb, this);
    m_event_imf_commit = ecore_event_handler_add(ECORE_IMF_EVENT_COMMIT, imfEventCommittedCb, this);
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    m_textSelection = TextSelection::create(viewWidget, m_page.get(), this);
#endif
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_page->setUseFixedLayout(true);
#endif

#if OS(TIZEN)
#if ENABLE(TIZEN_SUPPORT_VIEWPORT)
    m_page->pageGroup()->preferences()->setDeviceDPI(getMobileDPI());
#else
    m_page->pageGroup()->preferences()->setDeviceDPI(getDPI());
#endif
#endif
}

PageClientImpl::~PageClientImpl()
{
}

#if OS(TIZEN)
PageClientImpl::ViewportConstraints PageClientImpl::computeViewportConstraints()
{
    int deviceWidth, deviceHeight;
    ecore_evas_geometry_get(ecore_evas_ecore_evas_get(evas_object_evas_get(m_viewWidget)), 0, 0, &deviceWidth, &deviceHeight);
    int visibleViewportWidth, visibleViewportHeight;
    evas_object_geometry_get(m_viewWidget, 0, 0, &visibleViewportWidth, &visibleViewportHeight);

    // Get layoutFallbackWidth.
    int layoutFallbackWidth = m_page->pageGroup()->preferences()->layoutFallbackWidth();
#if !ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    int contentsWidth = ceil(m_page->contentsSize().width() / m_page->pageScaleFactor());
#else
    int contentsWidth = m_page->contentsSize().width();
#endif
    if (contentsWidth > layoutFallbackWidth)
        layoutFallbackWidth = contentsWidth;
    if (visibleViewportWidth > layoutFallbackWidth)
        layoutFallbackWidth = visibleViewportWidth;

    ViewportAttributes attributes = computeViewportAttributes(m_viewportArguments,
                                                              layoutFallbackWidth, deviceWidth, deviceHeight,
                                                              m_page->pageGroup()->preferences()->deviceDPI(),
                                                              IntSize(visibleViewportWidth, visibleViewportHeight));
    WebCore::restrictMinimumScaleFactorToViewportSize(attributes, IntSize(visibleViewportWidth, visibleViewportHeight));
    WebCore::restrictScaleFactorToInitialScaleIfNotUserScalable(attributes);

    PageClientImpl::ViewportConstraints constraints;
    constraints.initialScale = attributes.initialScale * attributes.devicePixelRatio;
    constraints.minimumScale = attributes.minimumScale * attributes.devicePixelRatio;
    constraints.maximumScale = attributes.maximumScale * attributes.devicePixelRatio;
    constraints.userScalable = attributes.userScalable && (constraints.minimumScale < constraints.maximumScale);
    constraints.layoutSize = attributes.layoutSize;

    return constraints;
}

#if USE(TILED_BACKING_STORE) && ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
void PageClientImpl::updateViewportSize(const IntSize& viewportSize)
{
    m_page->setViewportSize(viewportSize);
    if (!m_surface)
        return;
    evas_gl_surface_destroy(m_evasGL, m_surface);
    setTargetSurface();
}
#endif

void PageClientImpl::initializeLayoutAndScale()
{
    m_areLayoutAndScaleInitialized = true;
    if (m_page->isValid())
        m_page->process()->send(Messages::DrawingArea::ResumePainting(), m_page->pageID());

    m_viewportConstraints = computeViewportConstraints();

    // Set initial scale factor.
    float initialScaleFactor;
    double defaultViewLevel = m_page->pageGroup()->preferences()->defaultViewLevel();
    if (!defaultViewLevel)
        initialScaleFactor = m_viewportConstraints.initialScale;
    else
        initialScaleFactor = defaultViewLevel;
    if (initialScaleFactor < m_viewportConstraints.minimumScale)
        initialScaleFactor = m_viewportConstraints.minimumScale;
    if (initialScaleFactor > m_viewportConstraints.maximumScale)
        initialScaleFactor = m_viewportConstraints.maximumScale;

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    setScaleFactorAndScrollPosition(initialScaleFactor, IntPoint());
    updateVisibleContentRectAndScale();
#else
    // Set fixed layout.
    m_page->setUseFixedLayout(true);
    m_page->setFixedLayoutSize(m_viewportConstraints.layoutSize);

    // Set initial scale.
    m_page->scalePage(initialScaleFactor, IntPoint(0, 0));
#endif
}

void PageClientImpl::updateLayoutAndScale()
{
    PageClientImpl::ViewportConstraints constraints = computeViewportConstraints();

    double currentScaleFactor = scaleFactor();

    // get new scale factor
    // if current scaleFactor is not in the scale range and same with old minimumScaleFactor.
    double newScaleFactor = currentScaleFactor;
    if (currentScaleFactor < constraints.minimumScale)
        newScaleFactor = constraints.minimumScale;
    if (currentScaleFactor > constraints.maximumScale)
        newScaleFactor = constraints.maximumScale;
#if !ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    // Check "requested" scaleFactor is same as minimum scaleFactor
    // because it is possible that current scaleFactor is not updated yet.
    if (m_requestedScaleFactor == m_viewportConstraints.minimumScale)
        newScaleFactor = constraints.minimumScale;
#else
    if (currentScaleFactor == m_viewportConstraints.minimumScale)
        newScaleFactor = constraints.minimumScale;
#endif

    m_viewportConstraints = constraints;

    // update scale factor.
    if (currentScaleFactor != newScaleFactor) {
#if !ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        IntPoint scrollPosition = m_page->scrollPosition();
        m_page->scalePage(newScaleFactor, scrollPosition);
#else
        setScaleFactorAndScrollPosition(newScaleFactor, scrollPosition());
        updateVisibleContentRectAndScale();
#endif
    }

    // If page is not scalable, we have to update layout instead of scaling.
    if (!constraints.userScalable) {
#if !ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        if (m_page->useFixedLayout())
            m_page->setFixedLayoutSize(constraints.layoutSize);
#endif
    }
}

void PageClientImpl::setFocusedNodeRect(const IntRect& focusedNodeRect)
{
    if (!focusedNodeRect.isEmpty())
        m_focusedNodeRect = focusedNodeRect;
}
#endif // #if OS(TIZEN)

// PageClient
PassOwnPtr<DrawingAreaProxy> PageClientImpl::createDrawingAreaProxy()
{
#if OS(TIZEN)
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE) && !ENABLE(TIZEN_WEBKIT2_TILED_AC)
    return TiledDrawingAreaProxy::create(m_viewWidget, m_page.get());
#else
    return DrawingAreaProxyImpl::create(m_page.get());
#endif
#else
    return DrawingAreaProxyImpl::create(m_page.get());
#endif // #if OS(TIZEN)
}

void PageClientImpl::setViewNeedsDisplay(const WebCore::IntRect& rect)
{
    ewk_view_display(m_viewWidget, rect);
}

void PageClientImpl::displayView()
{
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    if (m_gestureState == GestureInactive)
#if !ENABLE(TIZEN_WEBKIT2_TILED_AC)
        drawingArea()->displayViewportIfNeeded(m_visibleContentRect, m_scaleFactor);
#else
        ewk_view_mark_for_sync(m_viewWidget);
#endif
#endif
}

void PageClientImpl::scrollView(const WebCore::IntRect& scrollRect, const WebCore::IntSize&)
{
    setViewNeedsDisplay(scrollRect);
}

WebCore::IntSize PageClientImpl::viewSize()
{
    int width, height;
    evas_object_geometry_get(m_viewWidget, 0, 0, &width, &height);
    return IntSize(width, height);
}

bool PageClientImpl::isViewVisible()
{
    notImplemented();
    return true;
}

bool PageClientImpl::isViewInWindow()
{
    notImplemented();
    return true;
}

void PageClientImpl::processDidCrash()
{
    notImplemented();
}

void PageClientImpl::didRelaunchProcess()
{
    notImplemented();
}

void PageClientImpl::pageClosed()
{
    notImplemented();
}

void PageClientImpl::toolTipChanged(const String&, const String&)
{
    notImplemented();
}

void PageClientImpl::setCursor(const Cursor&)
{
    notImplemented();
}

void PageClientImpl::setCursorHiddenUntilMouseMoves(bool hiddenUntilMouseMoves)
{
    notImplemented();
}

void PageClientImpl::didChangeViewportProperties(const WebCore::ViewportArguments& arguments)
{
    m_viewportArguments = arguments;
}

void PageClientImpl::registerEditCommand(PassRefPtr<WebEditCommandProxy>, WebPageProxy::UndoOrRedo)
{
    notImplemented();
}

void PageClientImpl::clearAllEditCommands()
{
    notImplemented();
}

bool PageClientImpl::canUndoRedo(WebPageProxy::UndoOrRedo)
{
    notImplemented();
    return false;
}

void PageClientImpl::executeUndoRedo(WebPageProxy::UndoOrRedo)
{
    notImplemented();
}

FloatRect PageClientImpl::convertToDeviceSpace(const FloatRect& viewRect)
{
    notImplemented();
    return viewRect;
}

FloatRect PageClientImpl::convertToUserSpace(const FloatRect& viewRect)
{
    notImplemented();
    return viewRect;
}

IntPoint PageClientImpl::screenToWindow(const IntPoint& point)
{
    notImplemented();
    return point;
}

IntRect PageClientImpl::windowToScreen(const IntRect&)
{
    notImplemented();
    return IntRect();
}

void PageClientImpl::doneWithKeyEvent(const NativeWebKeyboardEvent&, bool)
{
    notImplemented();
}

#if OS(TIZEN)
#if ENABLE(TOUCH_EVENTS)
void PageClientImpl::doneWithTouchEvent(const NativeWebTouchEvent& event, bool wasEventHandled)
{
    // We have to check TouchStart and TouchMove with handled and ignore TouchEnd.
    // -------------------------------------------------
    // Touch Start | Touch Move | Touch End | gesture
    // -------------------------------------------------
    //      x      |      x     |      x    | enable
    //      o      |   o or x   |   o or x  | disable
    //      x      |      o     |   o or x  | disable
    //      x      |      x     |      o    | enable (m.daum.net)
    // -------------------------------------------------
    if (event.type() == WebEvent::TouchStart
        || (event.type() == WebEvent::TouchMove && wasEventHandled))
        ewk_view_enable_gesture_set(m_viewWidget, !wasEventHandled);
}
#endif
#endif // #if OS(TIZEN)

PassRefPtr<WebPopupMenuProxy> PageClientImpl::createPopupMenuProxy(WebPageProxy* page)
{
#if OS(TIZEN)
    return WebPopupMenuProxyEfl::create(m_viewWidget, page);
#endif
}

PassRefPtr<WebContextMenuProxy> PageClientImpl::createContextMenuProxy(WebPageProxy* page)
{
#if ENABLE(TIZEN_CONTEXT_MENU_WEBKIT_2)
    return WebContextMenuProxyEfl::create(m_viewWidget, page, this);
#else
    notImplemented();
    return 0;
#endif
}

void PageClientImpl::setFindIndicator(PassRefPtr<FindIndicator>, bool, bool)
{
    notImplemented();
}

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
void PageClientImpl::enterAcceleratedCompositingMode(const LayerTreeContext&)
{
    Evas_Object* view = page()->viewWidget();
    Evas* evas = evas_object_evas_get(view);

    m_evasGL = evas_gl_new(evas);
    if (!m_evasGL) {
        fprintf(stderr, "---> failed to evas_gl_new()\n");
        return;
    }

    Evas_GL_API* evasGlApi = evas_gl_api_get(m_evasGL);
    if (!evasGlApi) {
        evas_gl_free(m_evasGL);
        fprintf(stderr, "---> failed to evas_gl_api_get()\n");
        return;
    }

    m_context = evas_gl_context_create(m_evasGL, 0);
    if (!m_context) {
        evas_gl_free(m_evasGL);
        fprintf(stderr, "---> failed to create Evas_GL_Context\n");
        return;
    }

    setTargetSurface();
    drawingArea()->setEvasGLAPI(evasGlApi);
}

void PageClientImpl::exitAcceleratedCompositingMode()
{
    evas_gl_surface_destroy(m_evasGL, m_surface);
    evas_gl_context_destroy(m_evasGL, m_context);
    evas_gl_free(m_evasGL);

    m_surface = 0;
    m_context = 0;
    m_evasGL = 0;
}
#endif // ENABLE(TIZEN_WEBKIT2_TILED_AC)

void PageClientImpl::didChangeScrollbarsForMainFrame() const
{
    notImplemented();
}

#if OS(TIZEN)
void PageClientImpl::didFirstVisuallyNonEmptyLayoutForMainFrame()
{
    initializeLayoutAndScale();
}

void PageClientImpl::didFinishLoadForMainFrame()
{
    // We have to initialize layout and scale here if it is not done
    // because didFirstVisuallyNonEmptyLayoutForMainFrame() is not called for cached web page.
    if (!m_areLayoutAndScaleInitialized)
        initializeLayoutAndScale();
}

void PageClientImpl::didChangeContentsSize(const WebCore::IntSize size)
{
    // We have to update viewport attributes again
    // if contents width is changed after initialing layout and scale.
    if (m_areLayoutAndScaleInitialized
#if !ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
        && (m_page->contentsSize().width() != size.width())
#endif
        )
        updateLayoutAndScale();

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
    IntSize scaledSize = size;
    scaledSize.scale(scaleFactor());

    if (m_horizontalScrollbar)
        m_horizontalScrollbar->setProportion(viewSize().width(), scaledSize.width());
    if (m_verticalScrollbar)
        m_verticalScrollbar->setProportion(viewSize().height(), scaledSize.height());
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    drawingArea()->setSize(IntSize(size.width(), size.height()), IntSize());
#endif
}

void PageClientImpl::setRequestedScaleFactor(double scale)
{
    m_requestedScaleFactor = scale;
}

void PageClientImpl::pageScaleFactorDidChange()
{
    ewk_view_focused_node_adjust(m_viewWidget);
}
#endif // #if OS(TIZEN)

void PageClientImpl::didCommitLoadForMainFrame(bool)
{
#if OS(TIZEN)
    m_areLayoutAndScaleInitialized = false;
    // Suspend painting until initialing layout and scale is done.
    if (m_page->isValid())
        m_page->process()->send(Messages::DrawingArea::SuspendPainting(), m_page->pageID());
#else
    notImplemented();
#endif // #if OS(TIZEN)
}

void PageClientImpl::didFinishLoadingDataForCustomRepresentation(const String&, const CoreIPC::DataReference&)
{
    notImplemented();
}

double PageClientImpl::customRepresentationZoomFactor()
{
    notImplemented();
    return 0;
}

void PageClientImpl::setCustomRepresentationZoomFactor(double)
{
    notImplemented();
}

void PageClientImpl::flashBackingStoreUpdates(const Vector<IntRect>&)
{
    notImplemented();
}

void PageClientImpl::findStringInCustomRepresentation(const String&, FindOptions, unsigned)
{
    notImplemented();
}

void PageClientImpl::countStringMatchesInCustomRepresentation(const String&, FindOptions, unsigned)
{
    notImplemented();
}

#if OS(TIZEN)
#if ENABLE(TIZEN_INPUT_TAG_EXTENSION)
void PageClientImpl::setInputMethodState(bool active, const AtomicString& inputType, const String& inputValue)
#else
void PageClientImpl::setInputMethodState(bool active)
#endif
{
    if (!m_inputMethod) {
        const char* defaultContextID = ecore_imf_context_default_id_get();
        if (!defaultContextID)
            return;

        m_inputMethod = ecore_imf_context_add(defaultContextID);
        if (!m_inputMethod)
            return;

        ecore_imf_context_input_panel_event_callback_add(m_inputMethod, ECORE_IMF_INPUT_PANEL_STATE_EVENT, imfInputPanelStateEventCb, this);
    }

    Ecore_IMF_Input_Panel_State state = ecore_imf_context_input_panel_state_get(m_inputMethod);
    if (active && state == ECORE_IMF_INPUT_PANEL_STATE_HIDE && isViewFocused()) {
        Evas* evas = evas_object_evas_get(m_viewWidget);
        ecore_imf_context_client_window_set(m_inputMethod, (void*)ecore_evas_window_get(ecore_evas_ecore_evas_get(evas)));
        ecore_imf_context_client_canvas_set(m_inputMethod, evas);

        ewk_view_picker_content_set(m_viewWidget, 0);

        ecore_imf_context_focus_in(m_inputMethod);
        ecore_imf_context_input_panel_show(m_inputMethod);
    } else if (!active && state == ECORE_IMF_INPUT_PANEL_STATE_SHOW) {
        ecore_imf_context_input_panel_hide(m_inputMethod);
        ecore_imf_context_focus_out(m_inputMethod);
    }
}

Eina_Bool PageClientImpl::imContextCommitted(Ecore_IMF_Event_Commit* event)
{
    if (event->ctx != m_inputMethod)
        return ECORE_CALLBACK_PASS_ON;

    if (m_preventNextCompositionCommit) {
        m_preventNextCompositionCommit = false;
        ecore_imf_context_focus_in(m_inputMethod);
        return ECORE_CALLBACK_PASS_ON;
    }

    page()->confirmComposition(String::fromUTF8(event->str));
    return ECORE_CALLBACK_DONE;
}

Eina_Bool PageClientImpl::imContextPreeditChanged(Ecore_IMF_Event_Commit* event)
{
    if (event->ctx != m_inputMethod)
        return ECORE_CALLBACK_PASS_ON;

    // if (!frame->editor()->canEdit())
    // return;

    char* preeditStr;
    ecore_imf_context_preedit_string_get(m_inputMethod, &preeditStr, 0);
    if (!preeditStr || !strlen(preeditStr))
        return ECORE_CALLBACK_PASS_ON;

    String preeditString = String::fromUTF8(preeditStr);
    Vector<CompositionUnderline> underlines;
    underlines.append(CompositionUnderline(0, preeditString.length(), Color(0, 0, 0), false));
    page()->setComposition(preeditString, underlines, 0);
    return ECORE_CALLBACK_PASS_ON;
}

void PageClientImpl::handleInputMethodKeydown()
{
    if (m_inputMethod)
        ecore_imf_context_focus_in(m_inputMethod);
}

void PageClientImpl::handleInputMethodMousePress()
{
    if (!m_inputMethod)
        return;

    char* preeditString;
    ecore_imf_context_preedit_string_get(m_inputMethod, &preeditString, 0);
    if (!preeditString || !strlen(preeditString))
        return;

    // frame->editor()->confirmComposition();
    m_preventNextCompositionCommit = true;
    ecore_imf_context_focus_out(m_inputMethod);
}

void PageClientImpl::updateFormNavigation(int length, int offset)
{
    ewk_view_form_navigation_update(m_viewWidget, length, offset);
}

#if USE(TILED_BACKING_STORE)
void PageClientImpl::pageDidRequestScroll(const IntPoint& point)
{
#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    setScrollPosition(IntPoint(point.x() * m_scaleFactor, point.y() * m_scaleFactor));
    ewk_view_mark_for_sync(m_viewWidget);
    updateVisibleContentRectAndScale();
#endif
#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
    updateScrollbar(point);
#endif
}
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
void PageClientImpl::setScaleFactorAndScrollPosition(float newScale, IntPoint newScrollPosition)
{
    m_scaleFactor = newScale;
    m_visibleContentRect = IntRect(newScrollPosition, viewSize());
    adjustVisibleContentRect();
}

void PageClientImpl::setScrollPosition(IntPoint newScrollPosition)
{
    m_visibleContentRect = IntRect(newScrollPosition, viewSize());
    adjustVisibleContentRect();
}

void PageClientImpl::adjustVisibleContentRect()
{
    IntSize contentsSize = page()->contentsSize();
    contentsSize.scale(m_scaleFactor);
    if (m_visibleContentRect.x() > contentsSize.width() - m_visibleContentRect.width())
        m_visibleContentRect.setX(contentsSize.width() - m_visibleContentRect.width());
    if (m_visibleContentRect.x() < 0)
        m_visibleContentRect.setX(0);
    if (m_visibleContentRect.y() > contentsSize.height() - m_visibleContentRect.height())
        m_visibleContentRect.setY(contentsSize.height() - m_visibleContentRect.height());
    if (m_visibleContentRect.y() < 0)
        m_visibleContentRect.setY(0);
}

void PageClientImpl::displayViewport()
{
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    if (!ewk_view_image_get(m_viewWidget))
        return;

    evas_gl_make_current(m_evasGL, m_surface, m_context);

    WebCore::TransformationMatrix matrix;
    matrix.setMatrix(m_scaleFactor, 0, 0, m_scaleFactor, -m_visibleContentRect.x(), -m_visibleContentRect.y());
    if (drawingArea())
        drawingArea()->paintToCurrentGLContext(matrix, 1.0f, IntRect(IntPoint(), m_visibleContentRect.size()));
#else
    if (drawingArea())
        drawingArea()->displayViewport(m_visibleContentRect, m_scaleFactor);
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
    page()->updateScrollbar(m_visibleContentRect.location());
#endif
}

bool PageClientImpl::scaleViewport(const IntPoint& baseScrollPosition, const IntPoint& basisPoint, double baseScaleFactor, double newScaleFactor)
{
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    double scaleDiff = newScaleFactor / baseScaleFactor;
    int newScrollOffsetX = (baseScrollPosition.x() + basisPoint.x()) * scaleDiff - basisPoint.x();
    int newScrollOffsetY = (baseScrollPosition.y() + basisPoint.y()) * scaleDiff - basisPoint.y();
    setScaleFactorAndScrollPosition(newScaleFactor, IntPoint(newScrollOffsetX, newScrollOffsetY));
    ewk_view_mark_for_sync(m_viewWidget);

    return true;
#else
    if (drawingArea())
        return drawingArea()->scaleViewport(baseScrollPosition, basisPoint, baseScaleFactor, newScaleFactor);
    else
        return false;
#endif
}

void PageClientImpl::updateVisibleContentRectAndScale()
{
    IntRect mapToContentsVisibleContentRect = enclosingIntRect(FloatRect(m_visibleContentRect.x() / m_scaleFactor,
                                                                         m_visibleContentRect.y() / m_scaleFactor,
                                                                         m_visibleContentRect.width() / m_scaleFactor,
                                                                         m_visibleContentRect.height() / m_scaleFactor));
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    if (drawingArea())
        drawingArea()->setVisibleContentsRectAndScale(mapToContentsVisibleContentRect, m_scaleFactor);
#else
    if (drawingArea())
        drawingArea()->setVisibleContentRectAndScale(mapToContentsVisibleContentRect, m_scaleFactor);
#endif
    page()->setFixedVisibleContentRect(mapToContentsVisibleContentRect);
}

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
void PageClientImpl::setTargetSurface()
{
    int width, height;
    evas_object_geometry_get(page()->viewWidget(), 0, 0, &width, &height);

    Evas_GL_Config config = {
        EVAS_GL_RGBA_8,
        EVAS_GL_DEPTH_BIT_8,
        EVAS_GL_STENCIL_BIT_8
    };

    m_surface = evas_gl_surface_create(m_evasGL, &config, width, height);
    if (!m_surface) {
         fprintf(stderr, "[%p] DrawingAreaProxyImpl::%s() - failed to create Evas_GL_Surface\n", this, __FUNCTION__);
        return;
    }

    Evas_Native_Surface nativeSurface;
    evas_gl_native_surface_get(m_evasGL, m_surface, &nativeSurface);
    ewk_view_image_native_surface_set(page()->viewWidget(), &nativeSurface);
}
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
void PageClientImpl::createScrollbarIfNeeded(bool horizontalBar, bool verticalBar)
{
    // create if needed.
    if (horizontalBar && !m_horizontalScrollbar) {
        m_horizontalScrollbar = MainFrameScrollbarEfl::createNativeScrollbar(m_viewWidget, HorizontalScrollbar);
        IntRect hBarRect(0, viewSize().height(), viewSize().width(), 0);
        m_horizontalScrollbar->setFrameRect(hBarRect);
    } else if (!horizontalBar && m_horizontalScrollbar)
        m_horizontalScrollbar = 0;

    if (verticalBar && !m_verticalScrollbar) {
        m_verticalScrollbar = MainFrameScrollbarEfl::createNativeScrollbar(m_viewWidget, VerticalScrollbar);
        IntRect vBarRect(viewSize().width(), 0, 0, viewSize().height());
        m_verticalScrollbar->setFrameRect(vBarRect);
    } else if (!verticalBar && m_verticalScrollbar)
        m_verticalScrollbar = 0;
}

void PageClientImpl::updateScrollbar(const WebCore::IntPoint& scrollPosition)
{
    IntSize scaledContentsSize = m_page->contentsSize();
    scaledContentsSize.scale(scaleFactor());

    bool newHasHorizontalScrollbar = false;
    bool newVerticalScrollbar = false;
    if (viewSize().width() < scaledContentsSize.width())
        newHasHorizontalScrollbar = true;
    if (viewSize().height() < scaledContentsSize.height())
        newVerticalScrollbar = true;
    createScrollbarIfNeeded(newHasHorizontalScrollbar, newVerticalScrollbar);

    if (m_horizontalScrollbar) {
        m_horizontalScrollbar->setProportion(viewSize().width(), scaledContentsSize.width());
        m_horizontalScrollbar->setPosition(scrollPosition.x());
    }
    if (m_verticalScrollbar) {
        m_verticalScrollbar->setProportion(viewSize().height(), scaledContentsSize.height());
        m_verticalScrollbar->setPosition(scrollPosition.y());
    }
}

void PageClientImpl::frameRectChanged()
{
    if (m_horizontalScrollbar) {
        IntRect hBarRect(0, viewSize().height(), viewSize().width(), 0);
        m_horizontalScrollbar->setFrameRect(hBarRect);
    }
    if (m_verticalScrollbar) {
        IntRect vBarRect(viewSize().width(), 0, 0, viewSize().height());
        m_verticalScrollbar->setFrameRect(vBarRect);
    }
}
#endif
#endif // ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
void PageClientImpl::updateTextSelection()
{
    m_textSelection->update();
}

void PageClientImpl::imageZoom()
{
    m_textSelection->hideHandlers();
}

bool PageClientImpl::isTextSelectionLongTap()
{
    return m_textSelection->isLongTap();
}

bool PageClientImpl::isTextSelectionContextMenu()
{
    return m_textSelection->isContextMenu();
}

void PageClientImpl::setIsTextSelectionContextMenu(bool isContextMenu)
{
    m_textSelection->setIsContextMenu(isContextMenu);
}

void PageClientImpl::longTapStartForTextSelection(const WebCore::IntPoint& point)
{
    m_textSelection->longTapStart(point);
}

void PageClientImpl::longTapMoveForTextSelection(const WebCore::IntPoint& point)
{
    m_textSelection->longTapMove(point);
}

void PageClientImpl::longTapEndForTextSelection(const WebCore::IntPoint& point)
{
    m_textSelection->longTapEnd(point);
}
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void PageClientImpl::writeDataToClipboardWithType(const String& data, WebCore::Pasteboard::PasteboardDataType type)
{
    ewk_view_write_data_to_clipboard_with_type(viewWidget(), data, type);
}

void PageClientImpl::pasteWithClipboard()
{
    ewk_view_paste_with_clipboard(viewWidget());
}
#endif

#endif // #if OS(TIZEN)

} // namespace WebKit
