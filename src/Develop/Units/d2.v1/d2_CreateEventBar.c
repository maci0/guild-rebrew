#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CurrentWindowId;
extern int d2_ScreenHeight;
extern int g_1040494;

// SIZE 0xc

#include "Develop/client_types.h"
extern D2_ACTION_POPUP_SLOT g_77e8c0[16];

// SIZE 0x3cc

extern s_1015f4c d2_WindowMetricsView[];



int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_PositionControl(int, int, int);
void __cdecl d2_SetFormVisibility(int, int);

#if defined(REBREW_GOLD)
void __cdecl d2_MoveElement(short, short, int);
#define g_77e8a0 (*(int*)0x6faa60)
#define g_77e8c0 ((D2_ACTION_POPUP_SLOT*)0x6faa80)
#define d2_CurrentWindowId (*(int*)0x6ed938)
#define d2_ScreenHeight (*(short*)0xfb9070)
#define g_1040494 (*(short*)0xfb9072)
#define EVENT_BAR_FORM ((char*)0x6266ec)
#define EVENT_BAR_WINDOW_HANDLE (*(int*)(0xf8f38c + d2_CurrentWindowId * 0x3c4))
#define d2_PositionControl d2_MoveElement
#else
#define EVENT_BAR_FORM "Panel\\Event_Leiste"
#define EVENT_BAR_WINDOW_HANDLE d2_WindowMetricsView[d2_CurrentWindowId].f270
#endif

/* ADDRESS: GOLD 0x0053db90 */
/* ADDRESS: GOLDDE 0x0052bf60 */
void __cdecl d2_CreateEventBar(void)
{
	int i;

	g_77e8a0 = d2_LoadForm(0, 0, EVENT_BAR_FORM);
	d2_SetForm(g_77e8a0, 0);
	d2_PositionControl(g_1040494 - 0x7d, d2_ScreenHeight - 0x21, EVENT_BAR_WINDOW_HANDLE);
	for (i = 0; i < 16; i++) {
		g_77e8c0[i].h = -1;
	}
	d2_SetFormVisibility(g_77e8a0, 0);
}
