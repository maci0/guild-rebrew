#ifndef D2_WINDOW_VIEW_H
#define D2_WINDOW_VIEW_H

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
#elif !defined(REBREW_SERVER)
/* Client-only storage (TL/GOLDDETL); server.dll has no d2_Windows. */
extern Win_1015f40 d2_Windows[0x60];
#endif

#endif
