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

#ifndef PageClientImpl_h
#define PageClientImpl_h

#include "PageClient.h"
#include <Evas.h>

#if OS(TIZEN)
#include <WebCore/ViewportArguments.h>

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
#include "DrawingAreaProxyImpl.h"
#else
#include "TiledDrawingAreaProxy.h"
#endif
#endif

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
#include "TextSelection.h"
#endif
#endif // #if OS(TIZEN)

namespace WebKit {

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
class MainFrameScrollbarEfl;
#endif

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
class TextSelection;
#endif

class PageClientImpl : public PageClient {
public:
    static PassOwnPtr<PageClientImpl> create(WebContext* context, WebPageGroup* pageGroup, Evas_Object* viewWidget)
    {
        return adoptPtr(new PageClientImpl(context, pageGroup, viewWidget));
    }
    ~PageClientImpl();

    Evas_Object* viewWidget() const { return m_viewWidget; }

    WebPageProxy* page() const { return m_page.get(); }

#if OS(TIZEN)
    struct ViewportConstraints {
        ViewportConstraints()
            : initialScale(1.0)
            , minimumScale(0.05)
            , maximumScale(4.0)
            , userScalable(true)
            , layoutSize(WebCore::IntSize())
        {
        }
        double initialScale;
        double minimumScale;
        double maximumScale;
        bool userScalable;
        WebCore::IntSize layoutSize;
    };

    ViewportConstraints viewportConstraints() { return m_viewportConstraints; }
    ViewportConstraints computeViewportConstraints();
#if USE(TILED_BACKING_STORE) && ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    void updateViewportSize(const WebCore::IntSize& viewportSize);
#endif
    void initializeLayoutAndScale();
    void updateLayoutAndScale();

    void setFocusedNodeRect(const WebCore::IntRect&);
    WebCore::IntRect focusedNodeRect() { return m_focusedNodeRect; };

#if ENABLE(TIZEN_INPUT_TAG_EXTENSION)
    void setInputMethodState(bool active, const AtomicString& inputType, const String& inputValue);
#else
    void setInputMethodState(bool active);
#endif
    Eina_Bool imContextPreeditChanged(Ecore_IMF_Event_Commit*);
    Eina_Bool imContextCommitted(Ecore_IMF_Event_Commit*);

    void handleInputMethodKeydown();
    void handleInputMethodMousePress();
    Ecore_IMF_Context* getIMFContext() { return m_inputMethod; }

    void setViewFocused(bool focused) { m_viewFocused = focused; }
    void setViewWindowActive(bool active) { m_viewWindowActive = active; }
    void updateFormNavigation(int length, int offset);

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    enum GestureState {
        GestureInactive,
        GesturePanning,
        GestureZooming,
        GestureFlicking
    };

#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    DrawingAreaProxy* drawingArea() const { return m_page->drawingArea(); }
#else
    TiledDrawingAreaProxy* drawingArea() const { return static_cast<WebKit::TiledDrawingAreaProxy*>(m_page->drawingArea()); }
#endif
    virtual void pageDidRequestScroll(const WebCore::IntPoint&);
    float scaleFactor() { return m_scaleFactor; }
    WebCore::IntPoint scrollPosition() { return m_visibleContentRect.location(); }
    void setScaleFactorAndScrollPosition(float, WebCore::IntPoint);
    void setScrollPosition(WebCore::IntPoint);
    void adjustVisibleContentRect();

    void displayViewport();
    bool scaleViewport(const WebCore::IntPoint&, const WebCore::IntPoint&, double, double);
    void updateVisibleContentRectAndScale();
    void setGestureState(GestureState gestureState) { m_gestureState = gestureState; }
    GestureState gestureState() { return m_gestureState; }
#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
    void updateScrollbar(const WebCore::IntPoint& scrollPosition);
    void frameRectChanged();
#endif
#else
    float scaleFactor() { return page()->pageScaleFactor(); }
    WebCore::IntPoint scrollPosition() { return page()->scrollPosition(); }
#endif // #if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)

#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    void imageZoom();
    bool isTextSelectionLongTap();
    bool isTextSelectionContextMenu();
    void setIsTextSelectionContextMenu(bool isContextMenu);
    void longTapStartForTextSelection(const WebCore::IntPoint& point);
    void longTapMoveForTextSelection(const WebCore::IntPoint& point);
    void longTapEndForTextSelection(const WebCore::IntPoint& point);
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
    void writeDataToClipboardWithType(const String&, WebCore::Pasteboard::PasteboardDataType);
    void pasteWithClipboard();
#endif
#endif // #if OS(TIZEN)

private:
    PageClientImpl(WebContext*, WebPageGroup*, Evas_Object*);

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
    void createScrollbarIfNeeded(bool horizontalBar, bool verticalBar);
#endif

    // PageClient
    virtual PassOwnPtr<DrawingAreaProxy> createDrawingAreaProxy();
    virtual void setViewNeedsDisplay(const WebCore::IntRect&);
    virtual void displayView();
    virtual void scrollView(const WebCore::IntRect&, const WebCore::IntSize&);
    virtual WebCore::IntSize viewSize();
    virtual bool isViewWindowActive() { return m_viewWindowActive; }
    virtual bool isViewFocused() { return m_viewFocused; }
    virtual bool isViewVisible();
    virtual bool isViewInWindow();

    virtual void processDidCrash();
    virtual void didRelaunchProcess();
    virtual void pageClosed();

    virtual void toolTipChanged(const String&, const String&);

    virtual void setCursor(const WebCore::Cursor&);
    virtual void setCursorHiddenUntilMouseMoves(bool);
    virtual void didChangeViewportProperties(const WebCore::ViewportArguments&);

    virtual void registerEditCommand(PassRefPtr<WebEditCommandProxy>, WebPageProxy::UndoOrRedo);
    virtual void clearAllEditCommands();
    virtual bool canUndoRedo(WebPageProxy::UndoOrRedo);
    virtual void executeUndoRedo(WebPageProxy::UndoOrRedo);
    virtual WebCore::FloatRect convertToDeviceSpace(const WebCore::FloatRect&);
    virtual WebCore::FloatRect convertToUserSpace(const WebCore::FloatRect&);
    virtual WebCore::IntPoint screenToWindow(const WebCore::IntPoint&);
    virtual WebCore::IntRect windowToScreen(const WebCore::IntRect&);

    virtual void doneWithKeyEvent(const NativeWebKeyboardEvent&, bool);
#if OS(TIZEN)
#if ENABLE(TOUCH_EVENTS)
    virtual void doneWithTouchEvent(const NativeWebTouchEvent&, bool wasEventHandled);
#endif
#endif // #if OS(TIZEN)

    virtual PassRefPtr<WebPopupMenuProxy> createPopupMenuProxy(WebPageProxy*);
    virtual PassRefPtr<WebContextMenuProxy> createContextMenuProxy(WebPageProxy*);

    virtual void setFindIndicator(PassRefPtr<FindIndicator>, bool, bool);
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    virtual void enterAcceleratedCompositingMode(const LayerTreeContext&);
    virtual void exitAcceleratedCompositingMode();
    void setTargetSurface();
#endif

    virtual void didChangeScrollbarsForMainFrame() const;

#if OS(TIZEN)
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    virtual void updateTextSelection();
#endif

    virtual void didFirstVisuallyNonEmptyLayoutForMainFrame();
    virtual void didFinishLoadForMainFrame();
    virtual void didChangeContentsSize(const WebCore::IntSize);
    virtual void setRequestedScaleFactor(double);
    virtual void pageScaleFactorDidChange();
#endif

    virtual void didCommitLoadForMainFrame(bool);
    virtual void didFinishLoadingDataForCustomRepresentation(const String&, const CoreIPC::DataReference&);
    virtual double customRepresentationZoomFactor();
    virtual void setCustomRepresentationZoomFactor(double);

    virtual void flashBackingStoreUpdates(const Vector<WebCore::IntRect>&);
    virtual void findStringInCustomRepresentation(const String&, FindOptions, unsigned);
    virtual void countStringMatchesInCustomRepresentation(const String&, FindOptions, unsigned);

private:
    RefPtr<WebPageProxy> m_page;
    Evas_Object* m_viewWidget;
#if OS(TIZEN)
    WebCore::ViewportArguments m_viewportArguments;
    ViewportConstraints m_viewportConstraints;
    double m_requestedScaleFactor;

    bool m_viewFocused;
    bool m_viewWindowActive;

    bool m_preventNextCompositionCommit;
    bool m_areLayoutAndScaleInitialized;

    Ecore_IMF_Context* m_inputMethod;
    Ecore_Event_Handler* m_event_imf_changed;
    Ecore_Event_Handler* m_event_imf_commit;

    WebCore::IntRect m_focusedNodeRect;

#if ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    WebCore::IntRect m_visibleContentRect;
    float m_scaleFactor;
    GestureState m_gestureState;
#if ENABLE(TIZEN_WEBKIT2_TILED_AC)
    Evas_GL* m_evasGL;
    Evas_GL_Context* m_context;
    Evas_GL_Surface* m_surface;
#endif
#endif

#if ENABLE(TIZEN_WEBKIT2_TILED_SCROLLBAR)
    RefPtr<MainFrameScrollbarEfl> m_horizontalScrollbar;
    RefPtr<MainFrameScrollbarEfl> m_verticalScrollbar;
#endif
#if ENABLE(TIZEN_WEBKIT2_TEXT_SELECTION)
    OwnPtr<TextSelection> m_textSelection;
#endif
#endif // #if OS(TIZEN)
};

} // namespace WebKit

#endif // PageClientImpl_h
