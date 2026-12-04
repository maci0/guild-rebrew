#ifndef D2_WINDOW_VIEW_H
#define D2_WINDOW_VIEW_H

#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#else
extern Win_1015f40 d2_Windows[0x60];
#endif

#endif
