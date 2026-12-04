#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	int btn;
	int bar;
	int value_text;
	int name_text;
	int value;
	unsigned char* e;
} Row5c89;
// SIZE 0x18

typedef struct {
	char pad[0x14];
	short w;
	char pad2[0x2ec - 0x16];
} Font5c89;
// SIZE 0x2ec

extern Row5c89 d2_MeisterListeRows[128];
extern int d2_ScrollbarDownButtonId;
extern int d2_ScrollbarUpButtonId;
extern int d2_ScrollbarCountLabelId;
extern char g_f8f368[];
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_panel_meister_liste_2[];
extern char str_s_tilde_s[];
extern char str_pct_T[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetFormWindow(int, int);
void __cdecl d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3);
unsigned char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
unsigned char* __cdecl gm_FindNextFilteredEntity(void);
char* __cdecl gm_FindBuildingOwner(unsigned char*);
int __cdecl d2_AddElementToWindow(short x, short y, int id, int win);
void __cdecl io_FormatTextBuffer(char*, char*, ...);

void __cdecl d2_AssignElementFont(int, int);
int __cdecl d2_AddWindowInputIcon(int x, int y, int a3, int a4, int a5, int win);
int __cdecl gm_AmountToUnits(int, unsigned char);
#include "Develop/Units/d2.v1/d2_gui.h"
int __cdecl d2_GetControlValue(int);
void __cdecl d2_DestroyForm(int);

int __cdecl d2_InitMeisterListeDialog(void)
{
	int n;
	char* m;
	char buf[0x100];
	int h;
	int k;
	unsigned char* e;

	n = 0;
	h = d2_LoadForm(0, 0, str_panel_meister_liste_2);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1934));
	for (k = 0; k < 128; k++) {
		d2_MeisterListeRows[k].btn = -1;
		d2_MeisterListeRows[k].bar = -1;
		d2_MeisterListeRows[k].value_text = -1;
		d2_MeisterListeRows[k].name_text = -1;
		d2_MeisterListeRows[k].value = 0;
	}
	d2_SetForm(h, 0);
	d2_CreateWindowScrollbar(0x206, 0x167, d2_CurrentWindowId, d2_GetFormWindow(h, 2), 0x3e, &d2_ScrollbarDownButtonId, &d2_ScrollbarUpButtonId, &d2_ScrollbarCountLabelId);
	*(int*) (g_f8f368 + d2_CurrentWindowId * 0x3c4 + 0x160) = -1;
	*(int*) (g_f8f368 + d2_CurrentWindowId * 0x3c4 + 0x164) = -1;
	d2_SetForm(h, 3);
	io_AppendText((char*) (0x1935));
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1936));
	d2_SetForm(h, 2);
	e = gm_StartFilteredEntitySearch(1, 4, gm_LocalPlayerSlot);
	if (e != 0) {
		do {
			m = gm_FindBuildingOwner(e);
			if (m != 0 && ((ENTITY_SLOT*) m)->entity_index.u16 != gm_LocalPlayerSlot) {
				d2_SetForm(h, 2);
				d2_MeisterListeRows[n].btn = d2_AddElementToWindow(0, n * 0x3e, *e + 0x427, d2_CurrentWindowId);
				io_FormatTextBuffer(buf, str_s_tilde_s, *e * 14 + 0x48e, e + 5);
				d2_MeisterListeRows[n].name_text = d2_ShowTxt(0x40, n * 0x3e + 8, buf, d2_CurrentWindowId);
				((Font5c89*)d2_Controls)[d2_MeisterListeRows[n].name_text].w = 0xa0;
				d2_AssignElementFont(d2_MeisterListeRows[n].name_text, 0x54);
				io_FormatTextBuffer(buf, str_pct_T, ((ENTITY_SLOT*) m)->f_1b8);
				d2_MeisterListeRows[n].value_text = d2_ShowTxt(0x180, n * 0x3e + 0x14, buf, d2_CurrentWindowId);
				d2_MeisterListeRows[n].bar = d2_AddWindowInputIcon(0xea, n * 0x3e + 0x14, 0x40, 0x40, 0x82, d2_CurrentWindowId);
				d2_SetElementValue(d2_MeisterListeRows[n].bar, 0x3e8, 0x2328, gm_AmountToUnits(((BUILDING_RECORD*) e)->f_39, gm_ActiveTownIndex));
				d2_MeisterListeRows[n].value = d2_GetControlValue(d2_MeisterListeRows[n].bar);
				d2_MeisterListeRows[n].e = e;
				n++;
			}
			e = gm_FindNextFilteredEntity();
		} while (e != 0);
	}
	if (n == 0) {
		d2_DestroyForm(h);
		return -1;
	}
	return h;
}
