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

#ifndef SMART_FOCUS_H
#define SMART_FOCUS_H

#include <wtf/Vector.h>
#include "RenderWidget.h"
#include "RenderObject.h"
#include "HTMLNames.h"
#include "HTMLAreaElement.h"
#include "MouseEventWithHitTestResults.h"
#include "HitTestRequest.h"
#include "HTMLCollection.h"
#include "RenderInline.h"
#include "InlineFlowBox.h"
#include "FrameView.h"
#include "Frame.h"
#include "IntPoint.h"
#include "IntRect.h"
#include "Node.h"
#include "FloatPoint.h"

#define SMART_TOUCH_DEFAULT_FOCUS_RANGE  20
#define SMART_TOUCH_EDGE_FOCUS_THRESHOLD 2

namespace WebCore {

enum RequestType {
    ReadOnly = 0x1,
    Active = 0x2,
    MouseMove = 0x4,
    MouseUp = 0x8,
    IgnoreClipping = 0x10
}; // for request type

class CSmartFocus  // class for smart focus
{
public:
    IntPoint getSmartTouchLocation(IntPoint wndPoint);
    void setSmartTouchEnabled(bool enabled) { m_smartTouchEnabled = enabled; }
    bool isSmartTouchEnabled() { return m_smartTouchEnabled; }
    void setSmartTouchFocusRange(int range); //valid values from 0 to default range
    void setMainFrameView(FrameView* mainFrameView);

    CSmartFocus(FrameView* MainFrameView);
    CSmartFocus();
    ~CSmartFocus();

private:
    Frame* getSubframeForTargetNode(Node* node);
    float getDistnace(FloatPoint p1, FloatPoint p2);
    bool isNodeFocusableAtPoint(IntPoint wndPoint);
    bool isNodeFocusable(Node* node);
    IntPoint ClosestPointOfRectFromPoint(IntRect rect, IntPoint fromPoint);
    IntPoint ClosestPointOfNodeFromPoint(RenderObject* renderer, IntPoint fromPoint);
    void getRenderersAtSmartTouchLocation(Vector<RenderObject*>& renderersList, IntPoint wndPoint);
    Node* getFocusableNodeAtPoint(IntPoint wndPoint);
    bool isPointInsideRenderer(RenderObject* renderer, IntPoint docPoint);

    FrameView* m_frameView;
    bool m_smartTouchEnabled;
    int m_smartTouchFocusRange;

};

}
#endif
