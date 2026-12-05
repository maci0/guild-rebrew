#ifndef D2_SCREEN_DIMENSIONS_H
#define D2_SCREEN_DIMENSIONS_H

#if defined(REBREW_GOLD)
typedef short D2_SCREEN_DIMENSION;
#else
typedef int D2_SCREEN_DIMENSION;
#endif

extern D2_SCREEN_DIMENSION d2_ViewportWidth;
extern D2_SCREEN_DIMENSION d2_ScreenHeight;

#endif
