/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

#endif
extern int d2_ActionPopupCount;
extern int d2_ActionPopupSelectedIndex;

/* SIZE 0xc */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];

/* SIZE 0x3cc */

extern s_1015f4c d2_WindowMetricsView[];

void d2_SetForm(int, int);
void d2_PositionControl(int, int, int);
void d2_SetFormVisibility(int, int);

#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
void d2_MoveElement(short, short, int);
#define d2_ActionPopupFormId (*(int*) 0x6faa60)
#define d2_ActionPopupSlots ((D2_ACTION_POPUP_SLOT*) 0x6faa80)
#define d2_ActionPopupCount (*(int*) 0x625718)
#define d2_ActionPopupSelectedIndex (*(int*) 0x62571c)
#define POPUP_BAR_WINDOW_HANDLE (((GOLD_GUI_WINDOW*) 0xf8f120)[d2_CurrentWindowId].id)
#define d2_PositionControl d2_MoveElement
#else
#define POPUP_BAR_WINDOW_HANDLE d2_WindowMetricsView[d2_CurrentWindowId].f270
#endif

/* ADDRESS: GOLD 0x0053dc50 */
/* ADDRESS: GOLDDETL 0x0052c020 */
/* ADDRESS: GOLDDE 0x0053d9f0 */
void d2_ToggleActionPopupBar(int a)
{
	int i;

	if (d2_ActionPopupSelectedIndex != -1) {
		for (i = 0; i < 16; i++) {
			if (d2_ActionPopupSlots[i].h != -1 && d2_ActionPopupSlots[i].x8 != -1) {
				d2_SetFormVisibility(d2_ActionPopupSlots[i].x8, 0);
			}
		}
		d2_SetForm(d2_ActionPopupFormId, 0);
		d2_PositionControl(d2_ViewportWidth - 0x7d, d2_ScreenHeight - 0x21, POPUP_BAR_WINDOW_HANDLE);
		d2_SetFormVisibility(d2_ActionPopupFormId, 0);
	}
	if (a != 0xffff) {
		d2_SetFormVisibility(d2_ActionPopupFormId, 1);
		for (i = 0; i < 16; i++) {
			if (d2_ActionPopupSlots[i].h == -1) {
				break;
			}
		}
		d2_ActionPopupCount = i;
		d2_ActionPopupSelectedIndex = d2_ActionPopupFormId;
	}
	else {
		d2_ActionPopupCount = -1;
		d2_ActionPopupSelectedIndex = -1;
	}
}
