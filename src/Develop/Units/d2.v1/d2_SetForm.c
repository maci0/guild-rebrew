#include <stdio.h>

#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/Units/Error/error_message.h"
#include "d2_plot_radius.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

typedef D2_FORM_RECORD Obj;

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[]; /* 0x00f8f120 */
#endif
#ifdef REBREW_GOLD
extern GuiObj d2_Forms[]; /* 0x00fb1020 */
#endif
extern int d2_CurrentFormIndex; /* 0x006ed958 */
extern int d2_CurrentWindowId; /* 0x006ed938 */
#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW* d2_CurrentWindow; /* 0x006ed980 */
#endif
extern char s_005feaf4[]; /* 0x005feaf4 */

#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
extern char s_67d54c[];
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif
#ifndef REBREW_GOLD
extern char* d2_CurrentWindow;
#endif
extern char s_67d7d0[];

void __cdecl d3_SafeReleaseSceneResource(void* tex);
void* __cdecl d3_LoadTextureWithDefaultTint(const char* name, int a2);
void __cdecl d2_LockSurface(void*);
int __cdecl d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, void* s);
void __cdecl d2_UnlockSurface(void*);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475f60 */
int __cdecl d2_SetForm(int k, int i)
{
	if (k) {
		d2_CurrentFormIndex = k;
	} else {
		k = d2_CurrentFormIndex;
	}
	if (i > d2_Forms[k].count || i < 0) {
		ReportClientMessage(s_005feaf4);
		return 0;
	}
	d2_CurrentWindowId = d2_Forms[k].wins[i];
	d2_CurrentWindow = &d2_Windows[d2_CurrentWindowId];
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x004727a0 */
/* ADDRESS: GOLDDE 0x00465960 */
int __cdecl d2_SetForm(int k, int i)
{
	if (k) {
		d2_CurrentFormIndex = k;
	} else {
		k = d2_CurrentFormIndex;
	}
	if (i > d2_Forms[k].count || i < 0) {
		ReportClientMessage(s_67d7d0);
		return 0;
	}
	d2_CurrentWindowId = d2_Forms[k].wins[i];
	(*(D2_WIN**)&d2_CurrentWindow) = &((D2_WIN*)d2_Windows)[d2_CurrentWindowId];
	return 1;
}
#endif
