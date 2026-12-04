// SIZE 0x3cc
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


#ifndef REBREW_GOLD
extern int d2_ViewportWidth;
#endif
extern char str_panel_infopanel_standard[];
extern char str_panel_infopanel_gebaeude[];
extern char str_Z_s_A_s_A_s_2[];
extern int g_14ad0c8;
extern int g_14ad0cc;
extern int g_14ad0d0;
extern int g_14ad0dc;
extern int d2_InfoPanelBuildBtnId;
extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelPlantingBtnId;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"


#ifdef REBREW_GOLD
int __cdecl d2_LoadForm(short a, int b, char* s);
#define FORM_BASE_X d2_ViewportWidth
#else
int __cdecl d2_LoadForm(int a, int b, char* s);
#define FORM_BASE_X d2_ViewportWidth
#endif
void __cdecl d2_SetForm(int h, int mode);
int __cdecl d2_CreateWindowTextButton(int x, int y, int z);
int __cdecl gm_GetEntityMood(unsigned char* s);
void __cdecl io_FormatEntityNameMarkup(int id, int a, int b, char* out);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddElementToWindow(int x, int y, int kind, int owner);
int __cdecl d2_AddWindowValueGauge(int a, int b, int c, int d, int e, int f, int g, int h);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;
#endif

/* ADDRESS: GOLDDE 0x00516f30 */
void __cdecl d2_OpenBuildingInfoPanel(void)
{
	char name[128];
	int pct;

	if (d2_InfoPanelFormId != -1) {
		return;
	}
	if (d2_InteriorBuilding == 0) {
		if (((unsigned char*)d2_VisitedBuilding) != 0) {
			return;
		}
		d2_InfoPanelFormId = d2_LoadForm(FORM_BASE_X - 0x68, 0x106, str_panel_infopanel_standard);
		d2_SetForm(d2_InfoPanelFormId, 0);
		d2_InfoPanelBuildBtnId = d2_CreateWindowTextButton(0, 0x8c, g_14ad0c8);
		d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, g_14ad0dc);
		return;
	}
	if (*(unsigned short*) (d2_InteriorBuilding + 0x27) != gm_LocalPlayerSlot) {
		return;
	}
	pct = gm_GetEntityMood(d2_InteriorBuilding);
	d2_InfoPanelFormId = d2_LoadForm(FORM_BASE_X - 0x68, 0x106, str_panel_infopanel_gebaeude);
	d2_SetForm(d2_InfoPanelFormId, 0);
	d2_SetForm(d2_InfoPanelFormId, 1);
	io_FormatEntityNameMarkup(*(unsigned short*) (d2_InteriorBuilding + 0x27), 2, 1, name);
	io_AppendText(str_Z_s_A_s_A_s_2, name, *d2_InteriorBuilding * 14 + 0x48e, d2_InteriorBuilding + 5);
	d2_SetForm(d2_InfoPanelFormId, 0);
	d2_AddElementToWindow(((((D2_WIN*)d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1) - 1, 0x4c, *d2_InteriorBuilding + 0x427, d2_CurrentWindowId);
	d2_CurrentValueBar = d2_AddWindowValueGauge(0x15, 0x7a, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
	d2_SetElementValue(d2_CurrentValueBar, 0, 0x64, pct);
	d2_InfoPanelTopButtonId = d2_CreateWindowTextButton(0, 0x8c, g_14ad0cc);
	if (*d2_InteriorBuilding == 0x1e) {
		d2_InfoPanelPlantingBtnId = d2_CreateWindowTextButton(0, 0xa6, g_14ad0d0);
	} else {
		d2_InfoPanelPickerBtnId = d2_CreateWindowTextButton(0, 0xa6, g_14ad0dc);
	}
}
