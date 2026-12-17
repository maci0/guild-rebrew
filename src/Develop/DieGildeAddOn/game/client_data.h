#ifndef CLIENT_DATA_H
#define CLIENT_DATA_H

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"
/* clang-format on */

/* Client data views; declarations allocate no storage. */
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
#elif !defined(REBREW_SERVER)
/* Client-only storage (TL/GOLDDETL); server.dll has no d2_Windows. */
extern Win_1015f40 d2_Windows[0x60];
#endif
extern s_1015f4c d2_WindowMetricsView[];
extern List8c_102cbc8 d2_RadioGroupItems[];
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif
extern Page_1038144 d2_FormPageWindows[];
extern Slot_779d00 main_CameraBookmarks[];
extern pos14_7f4c00 gm_GameTime;
extern GM_SLOT_TABLE_KIND gm_SlotTableKindView[768];
extern Rec18_68da68 amt_OfficeSlots[42];

#endif
