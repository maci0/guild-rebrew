

// SIZE 0x3cc
#include "Develop/Units/d2.v1/d2_window_view.h"





// SIZE 0x2f4
typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x2f4 - 0x60];
} Ent;

extern int d2_InfoPanelFormId;
#ifndef REBREW_GOLD
extern int d2_ViewportWidth;
#endif
extern char str_panel_infopanel_transporter[];
extern char str_Z_2N1_A_s[];
extern int d2_CurrentWindowId;
#include "Develop/client_types.h"

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int g_14b5e84;
extern int d2_InfoPanelTradeRouteBtnId;
extern int d2_CurrentValueBar;
extern int d2_TransporterPanelWinId;
extern int g_6b5c48;

unsigned short* __cdecl gm_ResolveParentEntity(unsigned short* e);
#ifdef REBREW_GOLD
int __cdecl d2_LoadForm(short a, int b, char* s);
#else
int __cdecl d2_LoadForm(int a, int b, char* s);
#endif
void __cdecl d2_SetForm(int h, int mode);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddElementToWindow(int x, int y, int kind, int owner);
int __cdecl d2_CreateWindowTextButton(int x, int y, int z);
int __cdecl d2_AddWindowValueGauge(int a, int b, int c, int d, int e, int f, int g, int h);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	char pad50[0x2ec - 0x50];
} D2_CONTROL_TL;
#define FORM_BASE_X d2_ViewportWidth
#else
#define FORM_BASE_X d2_ViewportWidth
#endif

/* ADDRESS: GOLDDE 0x00516de0 */
void __cdecl d2_OpenTransporterInfoPanel(unsigned short* e)
{
	unsigned short* parent;
	int x;
	int id;

	if (d2_InfoPanelFormId == -1) {
		parent = gm_ResolveParentEntity(e);
		if (parent != 0) {
			d2_InfoPanelFormId = d2_LoadForm(FORM_BASE_X - 0x68, 0x106, str_panel_infopanel_transporter);
			d2_SetForm(d2_InfoPanelFormId, 1);
			io_AppendText(str_Z_2N1_A_s, *parent, *e * 2 + 0x9a8);
			d2_SetForm(d2_InfoPanelFormId, 0);
			x = ((((D2_WIN*)d2_Windows)[d2_CurrentWindowId].width - 0x30) >> 1) - 1;
			id = d2_AddElementToWindow(x, 0x30, *e + 0xdf, d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[id].value_05c = 1;
			if (*parent == gm_LocalPlayerSlot) {
				d2_InfoPanelTradeRouteBtnId = d2_CreateWindowTextButton(x, 0xac, g_14b5e84);
			}
			d2_CurrentValueBar = d2_AddWindowValueGauge(0x18, 0x66, 0x30, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
			d2_SetElementValue(d2_CurrentValueBar, 0, 0x64, *((unsigned char*) e + 0x12));
			d2_SetForm(d2_InfoPanelFormId, 2);
			d2_TransporterPanelWinId = d2_CurrentWindowId;
			g_6b5c48 = *(int*) ((char*) e + 0x3b);
		}
	}
}
