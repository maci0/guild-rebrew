#ifndef CLIENT_DATA_H
#define CLIENT_DATA_H

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"
/* clang-format on */

/* Client data views; declarations allocate no storage. */
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/d2_window.h"
/* clang-format on */
#elif !defined(REBREW_SERVER)
/* Client-only storage (TL/GOLDDETL); server.dll has no d2_Windows. */
#endif
extern MAIN_CAMERA_BOOKMARK main_CameraBookmarks[];
extern AMT_OFFICE_RECORD amt_OfficeSlots[42];

#endif
