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

#ifndef SmartSelection_h
#define SmartSelection_h

#include "Frame.h"
#include "IntRect.h"
#include "Node.h"
#include <Eina.h>
#include <map>
#include <string>
#include <vector>

namespace WebCore {

// for case insensitive compare
struct ci_less {
    bool operator() (const std::string &s1, const std::string &s2) const
    {
        return strcasecmp(s1.c_str(), s2.c_str()) < 0;
    }
};

class SmartSelection {
private:
    SmartSelection(void);

public:
    static inline SmartSelection* getInstance()
    {
        static SmartSelection smartSelection;
        return &smartSelection;
    }
    ~SmartSelection();

    const IntRect getSmartSelectionRect(void* object, Frame*, const IntPoint&, int viewWidth, float minZoomRatio, float maxZoomRatio, float currentZoomRatio);
    void clearHistory();

private:
    const IntRect getRect();
    const IntRect getRectUnderFinger();
    const IntRect getRectFromHistory();
    void findAllNodesUnderFinger();
    void removeIrrelevantNodes();
    IntRect getBoundingBox();

private:
    typedef struct {
        Node* node;
        float importance;
    } NodeInfo;

    typedef enum {
        SelectionModeZoomIn,
        SelectionModeZoomOut
    } SelectionMode;

    typedef enum {
        ImportanceNone = 0,
        ImportanceLow = 1,
        ImportanceMedium = 10,
        ImportanceHigh = 100
    } Importance;

    static const int s_fingerRadius = 20;
    static const int s_xMargin = 1;
    static const int s_widthMargin = 4;
    static const int s_depthLimit;

    static const int s_widthDifferenceThreshold = 50;
    static const float s_areaRatioThreshold;
    static const float s_importanceThreshold;
    static const float s_zoomRatioThreshold;


private:
    std::map<std::string, int, ci_less> m_nodeWeightMap;
    void* m_lastObject;
    Frame* m_mainFrame;
    IntRect m_fingerRect;
    int m_viewWidth;
    float m_minZoomRatio;
    float m_maxZoomRatio;
    float m_currentZoomRatio;
    std::vector<NodeInfo *> m_intersectingNodes;
    std::vector<IntRect> m_history;
    int m_depth;
    SelectionMode m_selectionMode;
    float m_lastZoomRatio;
};
}

#endif // SmartSelection_h
