/*

	boilerplate

**************************************************************************/

#ifndef _GESTUREEXT_H_
#define _GESTUREEXT_H_

#include "window.h"
#include <X11/extensions/gestureproto.h>

typedef struct _GestureWindowPrivate {
	unsigned int mask;
} GestureWindowPrivateRec, *GestureWindowPrivatePtr;

typedef struct _GrabWinInfo {
    WindowPtr pWin;
    Window window;
} GestureGrabWinInfoRec, *GestureGrabWinInfoPtr;

typedef struct _GrabEvent {
    GestureGrabWinInfoPtr pGestureGrabWinInfo;
} GestureGrabEventRec, *GestureGrabEventPtr;

/*
 * Gesture extension implementation function list
 */
typedef struct _GestureProcs {
//fuctions for each request type
} GestureProcsRec, *GestureProcsPtr;

extern void GestureExtInit(
	void
);

extern _X_EXPORT Bool GestureExtensionInit(
    void/* GestureProcsPtr procsPtr */
);

extern _X_EXPORT void GestureSendEvent (
	WindowPtr pWin,
	int type,
	unsigned int mask,
	xGestureCommonEvent *gce
);

extern _X_EXPORT Bool GestureHasGrabbedEvents(
	Mask *pGrabMask,
	GestureGrabEventPtr *pGrabEvent
);

extern _X_EXPORT Bool GestureHasSelectedEvents(
	WindowPtr pWin,
	Mask *pEventMask
);

extern _X_EXPORT Bool GestureSetMaxNumberOfFingers(
	int num_finger
);

extern _X_EXPORT Bool GestureUnsetMaxNumberOfFingers(
	void
);

extern _X_EXPORT Bool GestureInstallResourceStateHooks(
	void
);

extern _X_EXPORT Bool GestureUninstallResourceStateHooks(
	void
);

#endif//_GESTUREEXT_H_

