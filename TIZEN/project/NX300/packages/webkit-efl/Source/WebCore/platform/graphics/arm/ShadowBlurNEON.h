/*
  This file includes NEON optimization codes for 3 BoxBlurs filter.
  It is 2.2-2.3 times faster than C implementation in ContextShadow.cpp.

  Copyright (C) 2011 Hyunki Baik <hyunki.baik@samsung.com>

*/

#ifndef ShadowBlurNEON_h
#define ShadowBlurNEON_h

#if ENABLE(TIZEN_CONTEXTSHADOW_BLUR_NEON)
extern "C" {
    void boxBlurNeon(unsigned char *inputPixels, void *blurData);
}
#endif

#endif

