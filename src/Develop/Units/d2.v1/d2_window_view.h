#ifndef D2_WINDOW_VIEW_H
#define D2_WINDOW_VIEW_H

#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#elif !defined(REBREW_SERVER)
/* Client-only storage (TL/GOLDDE); server.dll has no d2_Windows. */
extern Win_1015f40 d2_Windows[0x60];
#endif

#endif
