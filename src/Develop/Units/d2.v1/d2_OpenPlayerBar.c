/* Twin of GOLDTL 0x52a0c0; GOLD has 0x2ec-byte entities (fields 0x10 lower), 0x3c4-byte slots and a 16-bit base value at 0xfb9072. */

// SIZE 0x3c4
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_gui.h"


// SIZE 0x2ec
typedef struct {
	char pad0[0x4c];
	int f5c;
	char pad50[0x1c0 - 0x50];
	int f1d0;
	char pad1c4[0x1e0 - 0x1c4];
	int owner;
	char pad1e4[0x2ec - 0x1e4];
} Ent;

// SIZE 0x28
typedef struct {
	int a;
	int pad4;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	char pad20[8];
} Row;

// SIZE 0x21c
typedef struct {
	char pad0[0x164];
	char group;
	char pad165[0x188 - 0x165];
	char marked;
	char pad189[0x21c - 0x189];
} Obj;

extern int d2_PlayerBarFormId;
extern int d2_InfoPanelFormId;
extern char d2_PlayerBarEntityFilterMode;
extern char main_ResolutionIndex;
extern char str_Misc_PlayerBar_1[];
extern char str_Misc_PlayerBar[];
extern int d2_CurrentWindowId;
#include "Develop/client_types.h"
extern Slot_f8f110 g_f8f110[];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern Row d2_PlayerBarWorkerSlots[32];
extern Obj gm_EntitySlotTable[];

int __cdecl d2_LoadForm(short a, int b, char* s);
void __cdecl d2_SetForm(int h, int mode);
int __cdecl d2_GetWindowListItem(int h, int a, int b);
void __cdecl d2_SetFormVisibility(int h, int v);

void __cdecl d2_OpenPlayerBar(int unused, char arg)
{
	int owner;
	int id;
	int i;

	if (d2_PlayerBarFormId == -1) {
		d2_PlayerBarEntityFilterMode = arg;
		if (main_ResolutionIndex == 0) {
			d2_PlayerBarFormId = d2_LoadForm((d2_ViewportWidth - 0x68), 0x106, str_Misc_PlayerBar);
		} else {
			d2_PlayerBarFormId = d2_LoadForm((d2_ViewportWidth - 0x68), 0x106, str_Misc_PlayerBar_1);
		}
		d2_SetForm(d2_PlayerBarFormId, 1);
		owner = d2_CurrentWindowId;
		d2_SetForm(d2_PlayerBarFormId, 2);
		id = d2_GetWindowListItem(d2_PlayerBarFormId, 2, 0);
		((Ent*)d2_Controls)[id].f1d0 = 3;
		((GOLD_GUI_WINDOW*) ((char*) g_f8f110 + 0x10))[d2_CurrentWindowId].child[0] = id;
		((Ent*)d2_Controls)[id].owner = owner;
		id = d2_GetWindowListItem(d2_PlayerBarFormId, 2, 1);
		((Ent*)d2_Controls)[id].f1d0 = 3;
		((GOLD_GUI_WINDOW*) ((char*) g_f8f110 + 0x10))[d2_CurrentWindowId].child[1] = id;
		((Ent*)d2_Controls)[id].owner = owner;
		((GOLD_GUI_WINDOW*) ((char*) g_f8f110 + 0x10))[owner].step = 0x4e;
		if (d2_PlayerBarFormId != -1) {
			if (d2_InfoPanelFormId != -1) {
				d2_SetFormVisibility(d2_InfoPanelFormId, 0);
			}
			d2_SetForm(d2_PlayerBarFormId, 1);
			for (i = 0; i < 32; i++) {
				d2_PlayerBarWorkerSlots[i].a = -1;
				d2_PlayerBarWorkerSlots[i].b = -1;
				d2_PlayerBarWorkerSlots[i].c = -1;
				d2_PlayerBarWorkerSlots[i].d = 0xffff;
				d2_PlayerBarWorkerSlots[i].e = -1;
				d2_PlayerBarWorkerSlots[i].f = -1;
				d2_PlayerBarWorkerSlots[i].g = 0;
			}
			d2_SetForm(d2_PlayerBarFormId, 2);
			id = d2_AddWindowImage(0x11, 4, 0x51d, d2_CurrentWindowId, -2);
			((Ent*)d2_Controls)[id].f5c = 1;
			((Ent*)d2_Controls)[id].f1d0 = 3;
			for (i = 0; i < 768; i++) {
				if (gm_EntitySlotTable[i].marked != 0 && gm_EntitySlotTable[i].group != 0) {
					gm_EntitySlotTable[i].marked = 0;
				}
			}
		}
	}
}
