/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif

/* SIZE 0xc */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];

/* SIZE 0x3cc */

extern s_1015f4c d2_WindowMetricsView[];
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
void d2_PositionControl(int, int, int);
void d2_SetFormVisibility(int, int);

#if defined(REBREW_GOLD)
void d2_MoveElement(short, short, int);
#define d2_ActionPopupFormId (*(int*) 0x6faa60)
#define d2_ActionPopupSlots ((D2_ACTION_POPUP_SLOT*) 0x6faa80)
#define EVENT_BAR_FORM "Panel\\Event_Leiste"
#define EVENT_BAR_WINDOW_HANDLE (*(int*) (0xf8f38c + d2_CurrentWindowId * 0x3c4))
#define d2_PositionControl d2_MoveElement
#else
#define EVENT_BAR_FORM "Panel\\Event_Leiste"
#define EVENT_BAR_WINDOW_HANDLE d2_WindowMetricsView[d2_CurrentWindowId].f270
#endif

/* ADDRESS: GOLD 0x0053db90 */
/* ADDRESS: GOLDDETL 0x0052bf60 */
/* ADDRESS: GOLDDE 0x0053d930 */
void d2_CreateEventBar(void)
{
	int i;

	d2_ActionPopupFormId = d2_LoadForm(0, 0, EVENT_BAR_FORM);
	d2_SetForm(d2_ActionPopupFormId, 0);
	d2_PositionControl(d2_ViewportWidth - 0x7d, d2_ScreenHeight - 0x21, EVENT_BAR_WINDOW_HANDLE);
	for (i = 0; i < 16; i++) {
		d2_ActionPopupSlots[i].h = -1;
	}
	d2_SetFormVisibility(d2_ActionPopupFormId, 0);
}
