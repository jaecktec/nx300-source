/*
 *  Copyright (C) 2009-2011 Samsung Electronics
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "config.h"
#include "SmartFocus.h"

#include "HTMLAllCollection.h"

namespace WebCore {

void CSmartFocus::setMainFrameView(FrameView* mainFrameView)
{
    m_frameView = mainFrameView;   // call method :    navigation->setMainFrameView(frame->view());
}

CSmartFocus::CSmartFocus(FrameView* MainFrameView)
{
    m_smartTouchEnabled = true;
    m_frameView = MainFrameView;
    m_smartTouchFocusRange = SMART_TOUCH_DEFAULT_FOCUS_RANGE;
}

CSmartFocus::CSmartFocus()
{
    m_frameView = 0;
    m_smartTouchEnabled = true;
    m_smartTouchFocusRange = SMART_TOUCH_DEFAULT_FOCUS_RANGE;
}

CSmartFocus::~CSmartFocus()
{
    m_frameView = 0;
    m_smartTouchEnabled = false;
}

Frame* CSmartFocus::getSubframeForTargetNode(Node* node)
{
    if (!node)
        return 0;

    RenderObject* renderer = node->renderer();

    if (!renderer || !renderer->isWidget())
        return 0;

    Widget* widget = static_cast<RenderWidget*>(renderer)->widget();

    if (!widget || !widget->isFrameView())
        return 0;

    return static_cast<FrameView*>(widget)->frame();
}

float CSmartFocus::getDistnace(FloatPoint p1, FloatPoint p2)
{
    p2.setX(p2.x() - p1.x());
    p2.setX(p2.x() * p2.x());
    p2.setY(p2.y() - p1.y());
    p2.setY(p2.y() * p2.y());
    p2.setX(p2.x() + p2.y());
    p2.setX(sqrt(p2.x()));

    return p2.x();
}

bool CSmartFocus::isNodeFocusable(Node* node)
{
    // 1. ignore null node
    if (!node)
        return false;

    // 2. ignore iframes and formTag
    if (node->hasTagName(HTMLNames::iframeTag) || node->hasTagName(HTMLNames::formTag))
        return false;

    // 3. if node supports the focus
    if (node->supportsFocus())
        return true;

    // 4. if node is contenteditable
    if (node->isContentEditable())
        return true;

    // 4. if renderer is editable or style is cursor pointer
    RenderObject* renderer = node->renderer();

    if (renderer && ( renderer->style()->cursor() == CURSOR_POINTER ))
        return true;

    // 5. if element is area element having href
// [Upversion] Need to check this code - Gyuyoung Kim
//    HTMLAreaElement* areaElt = (node->hasTagName(HTMLNames::areaTag)) ? static_cast<HTMLAreaElement*>(node) : 0;
//    if (areaElt && !areaElt->noHref())
//        return true;

    // 6. if element is embed tag or object tag
    if (node->hasTagName(HTMLNames::embedTag) || node->hasTagName(HTMLNames::objectTag))
        return true;

    // 7. if element has some javascript events associated with it
    // if ( node->eventListeners().size() )  // all node inherited by EventTarget so, node is always eventtarget.
    if ( node->eventTargetData() != NULL )
        return    true;    // eventListeners return Vector type

    // 8. if element is label tag and has "for" attributes
    // "for" attribute means that if current label tag clicked, then check/uncheck for specific item
    if (node->hasTagName(HTMLNames::labelTag) && node->hasAttributes()) {
        for (unsigned i = 0; i < node->attributes()->length(); i++) {
            Attribute* attr = node->attributes()->attributeItem(i);
            if (attr->localName().string().lower() == "for")
                return true;
        }
    }
    return false;
}

bool CSmartFocus::isNodeFocusableAtPoint(IntPoint wndPoint)
{
    Frame* frame = m_frameView->frame();

    IntPoint docPoint = m_frameView->windowToContents(wndPoint);
    Node *node = frame->document()->elementFromPoint(wndPoint.x(), wndPoint.y());

    if (node) {
        const HitTestRequest hitTest( ReadOnly | Active ); // HitTestRequest class changed in 2009-02-02
        PlatformMouseEvent pme(wndPoint, docPoint, NoButton, PlatformEvent::MouseMoved,
                            false, false, true, false, false, 0);
        MouseEventWithHitTestResults mev = frame->document()->prepareMouseEvent(hitTest, docPoint, pme);
        // if node is link or focusable, return true.
        if (mev.isOverLink() || isNodeFocusable(node))
            return true;
        else {
            // find another focusable node under the hitted point
            // node is already checked, no need to check current node again
            // pass node->parentNode() as param
            Node* temp = getFocusableNodeAtPoint(wndPoint);
            if (temp)
                return true;
        }
    }
    return false;
}

void CSmartFocus::getRenderersAtSmartTouchLocation(Vector<RenderObject*>& renderersList, IntPoint wndPoint)
{
    IntRect viewRect;
    IntPoint docPoint = m_frameView->windowToContents(wndPoint);
    int vlx = docPoint.x() - m_smartTouchFocusRange;
    int vly = docPoint.y() - m_smartTouchFocusRange;

    if(vlx < 0) vlx = 0;
    if(vly < 0) vly = 0;

    viewRect.setLocation(IntPoint(vlx, vly));

    viewRect.setHeight(m_smartTouchFocusRange * 2);
    viewRect.setWidth(m_smartTouchFocusRange * 2);

    PassRefPtr<HTMLCollection> allNodes = m_frameView->frame()->document()->all();

    Node* node;

    for (int i = 0; i < allNodes->length(); i++) {
        node = allNodes->item(i);
        RenderObject* renderer = node->renderer();

        if (renderer) {
            IntRect rect = renderer->absoluteBoundingBoxRect();
            if (rect.intersects(viewRect))
                renderersList.append(renderer);
        }
    }
}

Node* CSmartFocus::getFocusableNodeAtPoint(IntPoint wndPoint)
{
    Frame* frame = m_frameView->frame();

    IntPoint docPoint = m_frameView->windowToContents(wndPoint);
    Node *node = frame->document()->elementFromPoint(wndPoint.x(), wndPoint.y());

    if (!node || node->hasTagName(HTMLNames::bodyTag))
        return (Node*)0;

    RenderObject* renderer = node->renderer();
    Node* focusableNode = node;
    while (focusableNode
        && !(isNodeFocusable(focusableNode) && isPointInsideRenderer(renderer, docPoint))) {
        focusableNode = focusableNode->parentNode();

        // if there's no focusable node before bodyTag,
        // return NULL
        if (focusableNode) {
            if (focusableNode->hasTagName(HTMLNames::bodyTag))
                focusableNode = (Node*)0;
            else
                renderer = focusableNode->renderer();
        }
    }
    return focusableNode;
}

bool CSmartFocus::isPointInsideRenderer(RenderObject* renderer, IntPoint docPoint)
{
    if (!renderer)
        return false;

    IntRect rect = renderer->absoluteBoundingBoxRect();
    if (rect.x() < docPoint.x() && rect.x() + rect.width() > docPoint.x()
        && rect.y() < docPoint.y() && rect.y() + rect.height() > docPoint.y())
        return true;

    return false;
}

IntPoint CSmartFocus::ClosestPointOfRectFromPoint(IntRect rect, IntPoint fromPoint)
{
    FrameView* view = m_frameView;

    int refX = fromPoint.x();
    int refY = fromPoint.y();

    IntRect wndRect = view->contentsToWindow(rect);
    int leftEdge = wndRect.x();
    int rightEdge = wndRect.x() + wndRect.width();
    int topEdge = wndRect.y();
    int bottomEdge = wndRect.y() + wndRect.height();

    IntPoint currentPoint;

    if (rightEdge < refX) {
        if (bottomEdge < refY) {
            currentPoint.setX(rightEdge);
            currentPoint.setY(bottomEdge);
        } else {
            if (topEdge < refY) {
                currentPoint.setX(rightEdge);
                currentPoint.setY(refY);
            } else {
                currentPoint.setX(rightEdge);
                currentPoint.setY(topEdge);
            }
        }

    } else {
        if (leftEdge < refX) {
            if (bottomEdge <= refY) {
                currentPoint.setX(refX);
                currentPoint.setY(bottomEdge);
            } else {
                currentPoint.setX(refX);
                currentPoint.setY(topEdge);
            }
        } else {
            if (bottomEdge < refY) {
                currentPoint.setX(leftEdge);
                currentPoint.setY(bottomEdge);
            } else {
                if (topEdge < refY) {
                    currentPoint.setX(leftEdge);
                    currentPoint.setY(refY);
                } else {
                    currentPoint.setX(leftEdge);
                    currentPoint.setY(topEdge);
                }
            }
        }
    }

    return currentPoint;
}

//2009-02-11 RenderFlow is removed
IntPoint CSmartFocus::ClosestPointOfNodeFromPoint(RenderObject* renderer, IntPoint fromPoint)
{
    IntPoint resultPoint(0, 0);

    //Anchor may have more than one inline flow boxes. Calculate the closest
    //box from the reference point *fromPoint* and return its point
    if (renderer->node() && renderer->node()->nodeName().lower() == "a" && renderer->isRenderInline())
    {
        IntPoint currentPoint;
        float shortestDistance = m_smartTouchFocusRange * 2;

        RenderInline* renderInline = static_cast<RenderInline*>(renderer);    // RenderFlow --> RenderInline

        IntRect absRect = renderer->absoluteBoundingBoxRect();

        InlineFlowBox* childBox = renderInline->firstLineBox();

        if (childBox && childBox->nextLineBox()) {
            for ( ; childBox ; childBox = childBox->nextLineBox()) {
                IntRect r((childBox->x() + absRect.x()),
                    (childBox->y() + absRect.y()),
                    childBox->width(),
                    childBox->height());

                currentPoint = ClosestPointOfRectFromPoint(r, fromPoint);
                float currentDistance = getDistnace(currentPoint, fromPoint);

                if (currentDistance < shortestDistance) {
                    shortestDistance = currentDistance;
                    resultPoint = currentPoint;
                }
            }
        } else {
            IntRect rect = renderer->absoluteBoundingBoxRect();
            resultPoint = ClosestPointOfRectFromPoint(rect, fromPoint);
        }
    } else {
         IntRect rect = renderer->absoluteBoundingBoxRect();
        resultPoint = ClosestPointOfRectFromPoint(rect, fromPoint);
    }
    return resultPoint;
}

void CSmartFocus::setSmartTouchFocusRange(int range)
{
    if (range >= 0 && range <= SMART_TOUCH_DEFAULT_FOCUS_RANGE)
        m_smartTouchFocusRange = range;
    else
        m_smartTouchFocusRange = SMART_TOUCH_DEFAULT_FOCUS_RANGE;
}

IntPoint CSmartFocus::getSmartTouchLocation(IntPoint wndPoint)
{
    ASSERT(m_smartTouchEnabled);

    int refX = wndPoint.x();
    int refY = wndPoint.y();
    IntPoint resultLocation(refX, refY);
    // initially, wndPoint is same to docPoint
    // because m_frameView is the outterframe(sd->frame->view())
    // So wndPoint of outterframe is same to docPoint

    if (m_smartTouchFocusRange > 0 && m_frameView) {
        //TODO:: we need to consider multiple frames case. if the smart focus rect is on two different frames
        //which are adjacent, then we need to check nearest focusable node in both the frames

        FrameView* view = m_frameView;
        Frame* frame = view->frame();
        Node* node = NULL;
        Frame* validFrame = 0;

        //get the node of innermost subframe
        while (frame) {
            validFrame = frame;
            // find node ( which includes current point position  ) from document position
            node = frame->document()->elementFromPoint(wndPoint.x(), wndPoint.y());
            //if node includes subframe, search node recursively.
            frame = getSubframeForTargetNode(node);
        }

        // validFrame cannot be null
        // because of "if (m_smartTouchFocusRange > 0 && m_frameView) {"
        m_frameView = validFrame->view();

        //Current point, if it is on focusable node then return immediately
        if (isNodeFocusableAtPoint(wndPoint))
            return resultLocation;

        Vector<RenderObject*> renderersList;
        getRenderersAtSmartTouchLocation(renderersList, wndPoint);

        float distance = m_smartTouchFocusRange * 2;
        IntPoint currentPoint;
        RenderObject* renderer;
        IntPoint closestPoint;
        bool isClosestPointFound = false;

        //find the closest focusable renderer to given touch point
        for(int i = 0; i < renderersList.size(); i++)
        {
            renderer = renderersList[i];
            node = renderer->node();

            if(isNodeFocusable(node)) {
                //Algorithm to find the closest node to the user's touch point
                currentPoint = ClosestPointOfNodeFromPoint(renderer, wndPoint);
                float temp = getDistnace(FloatPoint(currentPoint.x(), currentPoint.y()), FloatPoint(refX, refY));
                if (temp < distance) {
                    distance = temp;
                    closestPoint = currentPoint;
                    isClosestPointFound = true;
                }
            }
        }

        // In case that the focusable node was found nearby the hitted point
        if (isClosestPointFound) {
            // fix hitted point X
            if (closestPoint.x() < refX)
                resultLocation.setX(refX - m_smartTouchFocusRange);
            else if (closestPoint.x() > refX)
                resultLocation.setX(refX + m_smartTouchFocusRange);
            // else resultLocation.x() is already refX initially.

            // fix hitted point Y
            if (closestPoint.y() < refY)
                resultLocation.setY(refY - m_smartTouchFocusRange);
            else if (closestPoint.y() > refY)
                resultLocation.setY(refY + m_smartTouchFocusRange);
            // else resultLocation.y() is already refY initially.
        }
    }
    return resultLocation;
}

}
