#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CurrentWindowId;
extern int d2_ScreenHeight;
extern int g_1040494;
extern int g_6a4768;
extern int g_6a476c;

// SIZE 0xc

#include "Develop/client_types.h"
extern D2_ACTION_POPUP_SLOT g_77e8c0[16];

// SIZE 0x3cc

extern s_1015f4c d2_WindowMetricsView[];



void __cdecl d2_SetForm(int, int);
void __cdecl d2_PositionControl(int, int, int);
void __cdecl d2_SetFormVisibility(int, int);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
void __cdecl d2_MoveElement(short, short, int);
#define g_77e8a0 (*(int*)0x6faa60)
#define g_77e8c0 ((D2_ACTION_POPUP_SLOT*)0x6faa80)
#define g_6a4768 (*(int*)0x625718)
#define g_6a476c (*(int*)0x62571c)
#define d2_ScreenHeight g_00fb9070
#define g_1040494 g_00fb9072
#define POPUP_BAR_WINDOW_HANDLE (((GOLD_GUI_WINDOW*)0xf8f120)[d2_CurrentWindowId].id)
#define d2_PositionControl d2_MoveElement
#else
#define POPUP_BAR_WINDOW_HANDLE d2_WindowMetricsView[d2_CurrentWindowId].f270
#endif

/* ADDRESS: GOLD 0x0053dc50 */
/* ADDRESS: GOLDDE 0x0052c020 */
void __cdecl d2_ToggleActionPopupBar(int a)
{
	int i;

	if (g_6a476c != -1) {
		for (i = 0; i < 16; i++) {
			if (g_77e8c0[i].h != -1 && g_77e8c0[i].x8 != -1) {
				d2_SetFormVisibility(g_77e8c0[i].x8, 0);
			}
		}
		d2_SetForm(g_77e8a0, 0);
		d2_PositionControl(g_1040494 - 0x7d, d2_ScreenHeight - 0x21, POPUP_BAR_WINDOW_HANDLE);
		d2_SetFormVisibility(g_77e8a0, 0);
	}
	if (a != 0xffff) {
		d2_SetFormVisibility(g_77e8a0, 1);
		for (i = 0; i < 16; i++) {
			if (g_77e8c0[i].h == -1) {
				break;
			}
		}
		g_6a4768 = i;
		g_6a476c = g_77e8a0;
	} else {
		g_6a4768 = -1;
		g_6a476c = -1;
	}
}
