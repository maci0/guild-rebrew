#include <stdio.h>

// SIZE 0x3cc
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


// SIZE 0x2f4
typedef struct {
	char pad0[0x5c];
	int linked;
	char pad60[0x2f0 - 0x60];
	char* owner;
} Ctl;

extern int d2_PersonPanelPortraitId;
#ifndef REBREW_GOLD
extern int d2_ViewportWidth;
#endif
extern int g_14b5f10;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char str_panel_infopanel_personen[];
extern char str_s_i_pct[];

int __cdecl d2_LoadForm(int a, int b, char* s);
void __cdecl d2_SetForm(int h, int mode);
int __cdecl gm_GetEntityRelation(int a, int b);
int __cdecl gm_MapEntityToCategorySlot(int k);
void __cdecl io_FormatEntityNameMarkup(int id, int a, int b, char* out);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddElementToWindow(int x, int y, int kind, int owner);
int __cdecl d2_AddWindowValueGauge(int a, int b, int c, int d, int e, int f, int g, int h);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x0c];
	int width;
	char pad10[0x3cc - 0x10];
} D2_WIN;
typedef struct D2_CONTROL_TL {
	char pad00[0x5c];
	int value_05c;
	char pad60[0x2f0 - 0x60];
	void *associated_object;
} D2_CONTROL_TL;
#endif

/* ADDRESS: GOLDDE 0x00517140 */
void __cdecl d2_OpenPersonInfoPanel(char* e)
{
	char buf[512];
	int rel;
	int kind;
	int pct;
	int x;
	int v;

	if (d2_InfoPanelFormId != -1) {
		return;
	}
	d2_InfoPanelFormId = d2_LoadForm(d2_ViewportWidth - 0x68, 0x106, str_panel_infopanel_personen);
	d2_SetForm(d2_InfoPanelFormId, 1);
	if (e != 0 && sv_SelectedPersonCount < 2) {
		rel = gm_GetEntityRelation(gm_LocalPlayerSlot, *(unsigned short*) e);
		kind = 0;
		if (*(unsigned char*) (e + 0x165) != 0) {
			kind = gm_MapEntityToCategorySlot(*(unsigned char*) (e + 0x165));
		}
		pct = (gm_GetEntityHealthRatio(e) * 100.0);
		io_FormatEntityNameMarkup(*(unsigned short*) e, 1, 4, buf);
		io_AppendText(str_s_i_pct, buf, pct);
		d2_SetForm(d2_InfoPanelFormId, 0);
		x = (((D2_WIN*)d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1;
		d2_CurrentValueBar = d2_AddWindowValueGauge(0x18, 0x6c, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
		d2_SetElementValue(d2_CurrentValueBar, -0x7f, 0x7f, rel);
		if (e[2] == 5 || e[2] == 6 || e[2] == 7) {
			d2_AddElementToWindow(x - 8, 0x30, *(int*) (e + 0x54), d2_CurrentWindowId);
		}
		if (kind == 0xb || kind == 0xc || kind == 0xa) {
			v = *(unsigned char*) (e + 0x82);
			d2_AddElementToWindow(0x19, 0x7e, 0x5df, d2_CurrentWindowId);
			d2_DrawSegmentedBar(0x29, 0x7e, v, 0x4f1);
			d2_AddElementToWindow(0x19, 0x8c, 0x5e0, d2_CurrentWindowId);
			d2_DrawSegmentedBar(0x29, 0x8c, *(unsigned char*) (e + 0x83), 0x4f1);
		}
	}
	else {
		sprintf(buf, "%i %s", sv_SelectedPersonCount, g_14b5f10);
		io_AppendText(buf);
	}
	d2_SetForm(d2_InfoPanelFormId, 0);
	x = (((D2_WIN*)d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1;
	if (e != 0) {
		d2_PersonPanelPortraitId = d2_AddElementToWindow(x, 0x38, *(int*) (e + 0x18c), d2_CurrentWindowId);
		(*(char**)&((D2_CONTROL_TL*)d2_Controls)[d2_PersonPanelPortraitId].associated_object) = e;
		(*&((D2_CONTROL_TL*)d2_Controls)[d2_PersonPanelPortraitId].value_05c) = 1;
	}
	else {
		d2_AddElementToWindow(x, 0x38, 0x521, d2_CurrentWindowId);
	}
}
