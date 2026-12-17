#include <stdio.h>

/* SIZE 0x3cc */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_window_view.h"

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int linked;
	char pad60[0x2f0 - 0x60];
	char* owner;
} Ctl;

extern int d2_PersonPanelPortraitId;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern int g_14b5f10;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char str_panel_infopanel_personen[];
extern char str_s_i_pct[];

#if defined(REBREW_GOLD)
int d2_LoadForm(short a, int b, char* s); /* Gold computes the x position in 16 bits */
#else
int d2_LoadForm(int a, int b, char* s);
#endif
void d2_SetForm(int h, int mode);
int gm_GetEntityRelation(int a, int b);
int gm_MapEntityToCategorySlot(int k);
void io_FormatEntityNameMarkup(int entityIndex, int name_variant, int format, char* out);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int x, int y, int kind, int owner);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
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
	void* associated_object;
} D2_CONTROL_TL;
#endif

#if defined(REBREW_GOLD)
/* Gold's window records are 0x3c4 bytes with a short width (the array at GOLD 0x00f8f128 starts at
 * that field) and its control records 0x2ec bytes; Gold_TL's are 0x3cc and 0x2f4 */
typedef struct {
	short width;
	char pad[0x3c4 - 0x2];
} D2_INFOPANEL_WIN_GOLD;

typedef struct {
	char pad0[0x4c];
	int value_04c;
	char pad50[0x2e8 - 0x50];
	void* associated_object;
} D2_INFOPANEL_CTL_GOLD;

extern D2_INFOPANEL_WIN_GOLD g_f8f128[];
extern int g_623870;    /* GOLD 0x00623870: the panel's value gauge */
extern char* g_144adb0; /* GOLD 0x0144adb0: text shown after the person count */
#endif

/* ADDRESS: GOLDDETL 0x00517140 */
/* ADDRESS: GOLD 0x00529130 */
void d2_OpenPersonInfoPanel(char* e)
{
	char buf[512];
	int rel;
	int kind;
	int pct;
	int x;
	int v;

#if defined(REBREW_GOLD)
	if (d2_InfoPanelFormId != -1) {
		return;
	}
	d2_InfoPanelFormId = d2_LoadForm(*(short*) &d2_ViewportWidth - 0x68, 0x106, str_panel_infopanel_personen);
	d2_SetForm(d2_InfoPanelFormId, 1);
	if (e != 0 && sv_SelectedPersonCount < 2) {
		rel = gm_GetEntityRelation(gm_LocalPlayerSlot, *(unsigned short*) e);
		kind = 0;
		if (*(unsigned char*) (e + 0x165) != 0) {
			kind = gm_MapEntityToCategorySlot(*(unsigned char*) (e + 0x165));
		}
		pct = (int) (gm_GetEntityHealthRatio(e) * 100.0);
		io_FormatEntityNameMarkup(*(unsigned short*) e, 1, 4, buf);
		io_AppendText(str_s_i_pct, buf, pct);
		d2_SetForm(d2_InfoPanelFormId, 0);
		x = (g_f8f128[d2_CurrentWindowId].width - 0x30) >> 1;
		g_623870 = d2_AddWindowValueGauge(0x18, 0x6c, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
		d2_SetElementValue(g_623870, -0x7f, 0x7f, rel);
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
		sprintf(buf, "%i %s", sv_SelectedPersonCount, g_144adb0);
		io_AppendText(buf);
	}
	d2_SetForm(d2_InfoPanelFormId, 0);
	x = (g_f8f128[d2_CurrentWindowId].width - 0x30) >> 1;
	if (e != 0) {
		d2_PersonPanelPortraitId = d2_AddElementToWindow(x, 0x38, *(int*) (e + 0x18c), d2_CurrentWindowId);
		((D2_INFOPANEL_CTL_GOLD*) d2_Controls)[d2_PersonPanelPortraitId].associated_object = e;
		((D2_INFOPANEL_CTL_GOLD*) d2_Controls)[d2_PersonPanelPortraitId].value_04c = 1;
	}
	else {
		d2_AddElementToWindow(x, 0x38, 0x521, d2_CurrentWindowId);
	}
#else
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
		x = (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1;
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
	x = (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1;
	if (e != 0) {
		d2_PersonPanelPortraitId = d2_AddElementToWindow(x, 0x38, *(int*) (e + 0x18c), d2_CurrentWindowId);
		(*(char**) &((D2_CONTROL_TL*) d2_Controls)[d2_PersonPanelPortraitId].associated_object) = e;
		(*&((D2_CONTROL_TL*) d2_Controls)[d2_PersonPanelPortraitId].value_05c) = 1;
	}
	else {
		d2_AddElementToWindow(x, 0x38, 0x521, d2_CurrentWindowId);
	}
#endif
}
