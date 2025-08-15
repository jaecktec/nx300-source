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
#include "SmartSelection.h"

#include "Document.h"
#include "FrameView.h"
#include "HTMLFrameOwnerElement.h"
#include "HitTestRequest.h"
#include "HitTestResult.h"
#include "Logging.h"
#include "PlatformMouseEvent.h"
#include "RenderStyle.h"
#include <iterator>

namespace WebCore {

// If want to use the original smart zoom logic, define USE_SMART_ZOOM_LOGIC.
#if defined USE_SMART_ZOOM_LOGIC
const int SmartSelection::s_depthLimit = 2;
#else
const int SmartSelection::s_depthLimit = 1;
#endif

const float SmartSelection::s_areaRatioThreshold = 0.4;
const float SmartSelection::s_importanceThreshold = 0.05;
const float SmartSelection::s_zoomRatioThreshold = 0.1;

SmartSelection::SmartSelection(void)
    : m_nodeWeightMap()
    , m_lastObject(0)
    , m_mainFrame(0)
    , m_fingerRect()
    , m_viewWidth(0)
    , m_minZoomRatio(0)
    , m_maxZoomRatio(0)
    , m_currentZoomRatio(0)
    , m_intersectingNodes()
    , m_history()
    , m_depth(0)
    , m_selectionMode(SelectionModeZoomIn)
    , m_lastZoomRatio(0)
{
    m_nodeWeightMap[std::string("INPUT")] = ImportanceHigh;
    m_nodeWeightMap[std::string("IMG")] = ImportanceHigh;
    m_nodeWeightMap[std::string("OBJECT")] = ImportanceHigh;
    m_nodeWeightMap[std::string("TEXTAREA")] = ImportanceHigh;
    m_nodeWeightMap[std::string("DIV")] = ImportanceHigh;
    m_nodeWeightMap[std::string("UL")] = ImportanceHigh;
    m_nodeWeightMap[std::string("OL")] = ImportanceHigh;
    m_nodeWeightMap[std::string("TD")] = ImportanceHigh;
    m_nodeWeightMap[std::string("BUTTON")] = ImportanceMedium;
    m_nodeWeightMap[std::string("FIELDSET")] = ImportanceMedium;
    m_nodeWeightMap[std::string("LEGEND")] = ImportanceMedium;
    m_nodeWeightMap[std::string("LABEL")] = ImportanceMedium;
    m_nodeWeightMap[std::string("SELECT")] = ImportanceMedium;
    m_nodeWeightMap[std::string("OPTGROUP")] = ImportanceMedium;
    m_nodeWeightMap[std::string("OPTION")] = ImportanceMedium;
    m_nodeWeightMap[std::string("FORM")] = ImportanceMedium;
    m_nodeWeightMap[std::string("HTML")] = ImportanceNone;
    m_nodeWeightMap[std::string("BODY")] = ImportanceNone;
    m_nodeWeightMap[std::string("BR")] = ImportanceNone;
    m_nodeWeightMap[std::string("CENTER")] = ImportanceNone;
    m_nodeWeightMap[std::string("SPAN")] = ImportanceNone;
    m_nodeWeightMap[std::string("A")] = ImportanceNone;
    m_nodeWeightMap[std::string("B")] = ImportanceNone;
}

SmartSelection::~SmartSelection(void)
{
    // Release nodeInfos.
    std::vector<NodeInfo*>::iterator iter;
    for (iter = m_intersectingNodes.begin(); iter != m_intersectingNodes.end(); iter++) {
        if (*iter)
            free(*iter);
    }
    m_intersectingNodes.clear();
    m_history.clear();
}

const IntRect SmartSelection::getSmartSelectionRect(void* object, Frame* mainFrame, const IntPoint& point, int viewWidth,
                                                        float minZoomRatio, float maxZoomRatio, float currentZoomRatio)
{
    if (m_lastObject != object) {
        m_lastObject = object;
        clearHistory();
    }
    m_mainFrame = mainFrame;
    m_fingerRect = IntRect(point.x() - s_fingerRadius, point.y() - s_fingerRadius, s_fingerRadius * 2, s_fingerRadius * 2);
    m_viewWidth = viewWidth;
    m_minZoomRatio = minZoomRatio;
    m_maxZoomRatio = maxZoomRatio;
    m_currentZoomRatio = currentZoomRatio;
#if !defined USE_SMART_ZOOM_LOGIC
    clearHistory();
    if(m_minZoomRatio >= m_currentZoomRatio)
        m_selectionMode = SelectionModeZoomIn;
    else {
        m_selectionMode = SelectionModeZoomOut;
        m_depth = 1;
    }
#endif
    IntRect boundingBox;
#if defined USE_SMART_ZOOM_LOGIC
    // ClearHistory when user change the zoom ratio by pinch zooming.
    float zoomRatioDiff = m_lastZoomRatio / m_currentZoomRatio;
    if (zoomRatioDiff < (1 - s_zoomRatioThreshold) || zoomRatioDiff > (1 + s_zoomRatioThreshold))
        clearHistory();

    IntRect lastRect(0, 0, 0, 0);
    if (!m_history.empty())
        lastRect = m_history.back();

    LOG(SmartSelection, "[SmartSelection::getSmartSelectionRect] x(%d), y(%d), lastRect(%d, %d, %d, %d)\n",
        point.x(), point.y(), lastRect.x(), lastRect.y(), lastRect.width(), lastRect.height());

    // Check the current point is in the m_history or not.
    if (lastRect.contains(point)) {
        LOG(SmartSelection, "[SmartSelection::getSmartSelectionRect]] x, y are contained in lastRect\n");
        boundingBox = getRect(m_mainFrame);
    } else {
        LOG(SmartSelection, "[SmartSelection::getSmartSelectionRect] x, y are not contained in lastRect\n");
        // Do not use the m_history, and try to zoom again.
        clearHistory();
        m_selectionMode = SelectionModeZoomIn;
        boundingBox = getRect(m_mainFrame);
    }
#else
    boundingBox = getRect();
#endif
    // Save the bounding box to the m_history.
    if (m_selectionMode == SelectionModeZoomIn || (m_selectionMode == SelectionModeZoomOut && m_history.empty()))
        m_history.push_back(boundingBox);

    LOG(SmartSelection, "[SmartSelection::getSmartSelectionRect] boundingBox(%d, %d, %d, %d)\n", boundingBox.x(), boundingBox.y(), boundingBox.width(), boundingBox.height());

    // Save the m_lastZoomRatio.
    m_lastZoomRatio = static_cast<float>(m_viewWidth) / static_cast<float>(boundingBox.width());

#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (m_mainFrame->view())
        m_lastZoomRatio *= m_mainFrame->view()->scaleFactor();
#elif ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_lastZoomRatio *= m_currentZoomRatio;
#endif

    if (m_lastZoomRatio > m_maxZoomRatio)
        m_lastZoomRatio = m_maxZoomRatio;

    // Add the margin for looking good.
    int realMarginX, realMarginW;
    realMarginX = static_cast<int>(s_xMargin / m_minZoomRatio);
    realMarginW = static_cast<int>(s_widthMargin / m_minZoomRatio);

    if ((boundingBox.x() - realMarginX) > 0)
        boundingBox.setX((boundingBox.x() - realMarginX));
    else
        boundingBox.setX(0);

    if (boundingBox.width() > 0)
        boundingBox.setWidth((boundingBox.width() + realMarginW));

    return boundingBox;
}

void SmartSelection::clearHistory(void)
{
    LOG(SmartSelection, "[SmartSelection::clearHistory]\n");
    m_history.clear();
    m_depth = 0;
}

const IntRect SmartSelection::getRect()
{
    IntRect boundingBox(0, 0, 0, 0);
    LOG(SmartSelection, "[SmartSelection::getRect] m_selectionMode(%d)\n", m_selectionMode);

    if (m_selectionMode == SelectionModeZoomIn) {
        // Get rect under finger.
        boundingBox = getRectUnderFinger();
        // If there is no boundingBox, change mode to zoom out and get rect from m_history.
        if (!boundingBox.width()) {
            m_selectionMode = SelectionModeZoomOut;
            boundingBox = getRectFromHistory();
        }
    } else if (m_selectionMode == SelectionModeZoomOut) {
        // Search rect in the m_history or parent.
        boundingBox = getRectFromHistory();
        // if the boundingBox is top-level node, change mode to zoom in and get rect under finger
        if (!boundingBox.width()) {
            clearHistory();
            m_selectionMode = SelectionModeZoomIn;
            boundingBox = getRectUnderFinger();
        }
    }
    return boundingBox;
}

const IntRect SmartSelection::getRectUnderFinger()
{
    IntRect boundingBox(0, 0, 0, 0);
    IntRect lastRect(0, 0, 0, 0);

    LOG(SmartSelection, "[SmartSelection::getRectUnderFinger] m_depth(%d)\n", m_depth);

    if (m_depth >= s_depthLimit)
        return boundingBox;
    m_depth++;

    // Find all candidate nodes.
    findAllNodesUnderFinger();
    removeIrrelevantNodes();

    if (!m_history.empty())
        lastRect = m_history.back();

    LOG(SmartSelection, "[SmartSelection::getRectUnderFinger] lastRect(%d, %d, %d, %d)\n",
        lastRect.x(), lastRect.y(), lastRect.width(), lastRect.height());

    IntRect nodeRect;
    Frame* innerFrame;
    Node* owner;
    int size = m_intersectingNodes.size();
    while (size) {
        for (int i = 0; i < size; i++) {
            nodeRect = m_intersectingNodes[i]->node->getRect();
            // Calculate rect for inner frame.
            innerFrame = m_intersectingNodes[i]->node->document()->frame();
            while (innerFrame && innerFrame != m_mainFrame) {
                owner = innerFrame->ownerElement();
                if (owner) {
                    nodeRect.setX(nodeRect.x() + owner->getRect().x());
                    nodeRect.setY(nodeRect.y() + owner->getRect().y());
                    innerFrame = owner->document()->frame();
                } else
                    break;
            }
            LOG(SmartSelection, "[SmartSelection::getRectUnderFinger] node(%s), nodeRect(%d, %d, %d, %d)\n",
                m_intersectingNodes[i]->node->nodeName().utf8().data(), nodeRect.x(), nodeRect.y(), nodeRect.width(), nodeRect.height());

            boundingBox.unite(nodeRect);
        }
        LOG(SmartSelection, "[SmartSelection::getRectUnderFinger] boundingBox(%d, %d, %d, %d)\n",
            boundingBox.x(), boundingBox.y(), boundingBox.width(), boundingBox.height());

        float areaRatio = static_cast<float>(boundingBox.width() * boundingBox.height()) / static_cast<float>(lastRect.width() * lastRect.height());

        // Remove irrelevant node again if we did not get the correct boundingBox.
        // The second condition :Iif the current x and width are not the same as the lastBoundingBox, it is a correct rect.
        if (lastRect.width()
        && ((lastRect.width() - boundingBox.width()) < s_widthDifferenceThreshold
        || (areaRatio > s_areaRatioThreshold))) {
            boundingBox = IntRect(0, 0, 0, 0);
            if (m_intersectingNodes.size() <= 1)
                break;

            removeIrrelevantNodes();
            size = m_intersectingNodes.size();
            LOG(SmartSelection, "[SmartSelection::getRectUnderFinger] get boundingBox again\n");
        } else
            break;
    }
    return boundingBox;
}

const IntRect SmartSelection::getRectFromHistory()
{
    IntRect boundingBox(0, 0, 0, 0);
    IntRect lastRect(0, 0, 0, 0);
    LOG(SmartSelection, "[SmartSelection::getRectFromHistory] m_depth(%d)\n", m_depth);

    m_depth--;
    if (m_depth < 0)
        return boundingBox;

    if (!m_history.empty()) {
        lastRect = m_history.back();
        boundingBox.unite(lastRect);
        m_history.pop_back();
    }

    if (!m_depth || m_history.empty()) {
        LOG(SmartSelection, "[SmartSelection::getRectFromHistory] back to the fitting level\n");
        IntSize contentsSize;
        if (m_mainFrame->view())
            contentsSize = m_mainFrame->view()->contentsSize();
        if ((contentsSize.width() - lastRect.width()) < s_widthDifferenceThreshold)
            return IntRect(0, 0, 0, 0);
        return IntRect(IntPoint(), contentsSize);
    }
    LOG(SmartSelection, "[SmartSelection::getRectFromHistory] back to the m_history\n");
    boundingBox.unite(m_history.back());
    return boundingBox;
}

void SmartSelection::findAllNodesUnderFinger()
{
    Node* pNode;

    std::vector<NodeInfo*>::iterator iter;
    for (iter = m_intersectingNodes.begin(); iter != m_intersectingNodes.end(); iter++) {
        if (*iter)
            free(*iter);
    }
    m_intersectingNodes.clear();

    // Check width.
#if ENABLE(TIZEN_CAIRO_SCALE_PATCH)
    if (m_mainFrame->view())
        m_viewWidth /= m_mainFrame->view()->scaleFactor();
#elif ENABLE(TIZEN_WEBKIT2_TILED_BACKING_STORE)
    m_viewWidth /= m_currentZoomRatio;
#endif

    // Get all node including parent under sampling points. (9 points)
    for (int x = m_fingerRect.x(); x <= (m_fingerRect.x() + m_fingerRect.width()); x += s_fingerRadius) {
        for (int y = m_fingerRect.y(); y <= (m_fingerRect.y() + m_fingerRect.height()); y += s_fingerRadius) {
            HitTestResult result = m_mainFrame->eventHandler()->hitTestResultAtPoint(IntPoint(x, y), /*allowShadowContent*/ false, /*ignoreClipping*/ true);
            pNode = result.innerNode();

            // Retrieve all ancestors.
            RenderStyle* renderStyle;
            IntRect nodeRect;
            std::string nodeName;
            IntRect interRect;
            float importance;
            NodeInfo* nodeInfo;
            int size;
            bool duplicated;
            Frame* innerFrame;
            Node* owner;
            while (pNode && !pNode->nodeName().contains("html", false)) {
                nodeRect = pNode->getRect();

                // Check width and height.
                if (!nodeRect.width() || !nodeRect.height()) {
                    innerFrame = pNode->document()->frame();
                    if (!pNode->parentNode() && innerFrame != m_mainFrame)
                        pNode = innerFrame->ownerElement();
                    else
                        pNode = pNode->parentNode();
                    continue;
                }

                // Check duplication.
                size = m_intersectingNodes.size();
                duplicated = false;
                for (int i = 0; i < size; i++) {
                    if (m_intersectingNodes[i]->node == pNode || (m_intersectingNodes[i]->node->getRect() == nodeRect)) {
                        duplicated = true;
                        break;
                    }
                }

                if (duplicated)
                    break;

                // Calculate rect for inner frame.
                innerFrame = pNode->document()->frame();
                while (innerFrame && innerFrame != m_mainFrame) {
                    owner = innerFrame->ownerElement();
                    if (owner) {
                        nodeRect.setX(nodeRect.x() + owner->getRect().x());
                        nodeRect.setY(nodeRect.y() + owner->getRect().y());
                        innerFrame = owner->document()->frame();
                    } else
                        break;
                }

                LOG(SmartSelection, "[SmartSelection::findAllNodesUnderFinger] *** nodeRect(%d, %d, %d, %d)\n",
                     nodeRect.x(), nodeRect.y(), nodeRect.width(), nodeRect.height());

                if ((!m_history.empty() && nodeRect.width() >= m_viewWidth)
                    || (abs(nodeRect.width() - m_viewWidth) < s_widthDifferenceThreshold)) {
                        innerFrame = pNode->document()->frame();

                        if (!pNode->parentNode() && innerFrame != m_mainFrame)
                            pNode = innerFrame->ownerElement();
                        else
                            pNode = pNode->parentNode();

                        LOG(SmartSelection, "[SmartSelection::findAllNodesUnderFinger] too big width(%d)\n", nodeRect.width());

                        continue;
                }

                // Calculate importance.
                renderStyle = pNode->renderStyle();
                if (renderStyle && renderStyle->display() == BLOCK)
                    importance = ImportanceHigh;
                else {
                    nodeName = pNode->nodeName().utf8().data();
                    std::map<std::string, int, ci_less>::iterator found = m_nodeWeightMap.find(nodeName);

                    if (found == m_nodeWeightMap.end())
                        importance = ImportanceLow;
                    else
                        importance = (*found).second;
                }
                LOG(SmartSelection, "[SmartSelection::findAllNodesUnderFinger] base importance(%f)\n", importance);

                interRect = intersection(m_fingerRect, nodeRect);
                importance = importance
                    * (interRect.width() * interRect.height()) / (nodeRect.width() * nodeRect.height());

                // add nodeInfo
                if (importance > s_importanceThreshold) {
                    nodeInfo = static_cast<NodeInfo*>(malloc(sizeof(NodeInfo)));
                    nodeInfo->node = pNode;
                    nodeInfo->importance = importance;
                    m_intersectingNodes.push_back(nodeInfo);
                    LOG(SmartSelection, "[SmartSelection::findAllNodesUnderFinger] intersectingNode, node(%s) importance(%f)\n",
                            pNode->nodeName().utf8().data(), importance);

                    nodeName = pNode->nodeName().utf8().data();
                    std::map<std::string, int, ci_less>::iterator found = m_nodeWeightMap.find(nodeName);
                    if ((found != m_nodeWeightMap.end()) && ((*found).second == ImportanceHigh))
                        break;
                }

                innerFrame = pNode->document()->frame();
                if (!pNode->parentNode() && innerFrame != m_mainFrame)
                    pNode = innerFrame->ownerElement();
                else
                    pNode = pNode->parentNode();
            }
        }
    }
}

void SmartSelection::removeIrrelevantNodes(void)
{
    int size = m_intersectingNodes.size();
    if (!size)
        return;

    // Get median.
    std::vector<float> importanceVector;
    for (int i = 0; i < size; i++)
        importanceVector.push_back(m_intersectingNodes[i]->importance);

    std::sort(importanceVector.begin(), importanceVector.end());
    float median = importanceVector[size / 2];

    LOG(SmartSelection, "[SmartSelection::removeIrrelevantNodes] median(%f)\n", median);

    // Remove irrelevantNodes.
    std::vector<NodeInfo*>::iterator iter = m_intersectingNodes.begin();
    while (iter != m_intersectingNodes.end()) {
        if ((*iter) && (*iter)->importance < median) {
            LOG(SmartSelection, "[SmartSelection::removeIrrelevantNodes] remove(%s) rect(%d, %d, %d, %d) \n",
                (*iter)->node->nodeName().utf8().data(),
                (*iter)->node->getRect().x(), (*iter)->node->getRect().y(),
                (*iter)->node->getRect().width(), (*iter)->node->getRect().height());
            free(*iter);
            iter = m_intersectingNodes.erase(iter);
        } else
            iter++;
    }

    // If all importance are same, remove half of them.
    if (m_intersectingNodes.size() > 1 && size == m_intersectingNodes.size()) {
        size = m_intersectingNodes.size();
        iter = m_intersectingNodes.begin();
        for (int i = 0; i < (size / 2); i++) {
            free(*iter);
            iter = m_intersectingNodes.erase(iter);
        }
    }
}

} // namespace WebCore
