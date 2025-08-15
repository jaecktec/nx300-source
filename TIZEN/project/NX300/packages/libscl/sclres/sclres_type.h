#ifndef __SCLRES_TYPE_H__
#define __SCLRES_TYPE_H__

#include "sclstructs.h"
#include "sclresource.h"

#define MAX_SCL_INPUT_MODE 128
#define MAX_SCL_LAYOUT 128
#define MAX_SCL_LABEL_PROPERTIES 128
//#define MAX_SCL_SIZE_OF_LABEL_FOR_ONE 9
#define MAX_SCL_MODIFIER_DECORATION_NUM 128
//#define MAX_SCL_SUB_LAYOUT 128

typedef SclInputModeConfigure (*PSclInputModeConfigure);
typedef SclLayout (*PSclLayout);

typedef SclLayoutKeyCoordinate (*PSclLayoutKeyCoordinate);
typedef SclLayoutKeyCoordinate (*PSclLayoutKeyCoordinateTable)[MAX_KEY];

// memory usage 
typedef SclLayoutKeyCoordinate (*SclLayoutKeyCoordinatePointer);
typedef SclLayoutKeyCoordinatePointer (*PSclLayoutKeyCoordinatePointerTable)[MAX_KEY];
//

typedef SclModifierDecoration (*PSclModifierDecoration);

typedef SclLabelProperties (*PSclLabelProperties);
typedef SclLabelProperties (*PSclLabelPropertiesTable)[MAX_SIZE_OF_LABEL_FOR_ONE];

typedef SclDefaultConfigure (*PSclDefaultConfigure);
typedef SclAutoPopupConfigure (*PSclAutoPopupConfigure);
typedef SclMagnifierWndConfigure (*PSclMagnifierWndConfigure);

#endif

