#if defined(REBREW_GOLD)
#include <string.h>

typedef struct {
	char pad00[0x14];
	unsigned short width;
	char pad16[0x46];
	int value;
	char pad60[0x28c];
} CTRL;

typedef struct {
	unsigned short id;
	char pad2[2];
	int entity_id;
	char rest[0x214];
} ENTITY_RECORD;

typedef struct {
	char pad0[0x28];
	int f28;
} ENTITY_TABLE_ENTRY;

typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	int f18;
	int arr[8];
	char pad3c[0x14];
} MID;

typedef struct {
	int f0;
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	int when_a;
	int when_b;
	int when_c;
	unsigned short when_d;
	unsigned char code;
	char pad37[0x21];
	int favored;
	int target_copy;
	int f60;
	int f64;
	int f68;
	int selected;
	char pad70[0x88];
} MSG;

typedef struct {
	unsigned short id;
	char pad2[2];
	int f4;
	char pad8[0x15e];
	unsigned char role;
	char pad167[5];
	char* p16c;
	char* p170;
} PERSON;

typedef struct {
	int mask;
	int b;
} FAVOR_MASK_FILTER;

extern unsigned short gm_LocalPlayerSlot;
extern char gm_ActiveTownIndex;
extern int d2_CurrentWindowId;
extern CTRL* d2_Controls;
extern int g_f8f128[];
extern int d2_DialogButtonAction;
extern int io_RightButtonReleased;
extern int d2_CurrentElementId;
extern int d2_DialogCloseRequested;
extern ENTITY_RECORD gm_EntitySlotTable[];
extern int gm_CurrentYear;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern unsigned short gm_GameTimeTailWord;
extern char* g_144a240;
extern int g_144a244;
extern int g_144a248;
extern int g_144a24c;
extern char* g_144a200;
extern int g_144a204;
extern int g_144a208;
extern int g_144a20c;
extern int g_144a1f4;
extern char str_dollar_C[];

int gm_CalcPersonWealth(unsigned short);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int d2_ShowTxt(int, int, char*, int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void d2_SetElementValue(int, int, int, int, int);
void d2_SetValueGaugeStepLabels(int, int, int, int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int gm_CheckEntityStock(char*, int, char);
int he_HasNoActiveAssassinAction(char*);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int ai_FindEntityInFavorRange(unsigned short*, int, int, int, float, float, int*);
int cm_SendCopyEntityData(MSG*);
int cm_GetCommandStatus(int);
int main_RunFrameLoop(void*, int);
void d3snd_PlaySoundEffect(int, int, char*, int);
void d2_DestroyForm(int);
void d3_EndCameraAndUiMode(void);
int amt_GetRoleLevel(unsigned char);
int d2_CheckActionBlocker(char*, int);
void gm_ModifyHealth(int, int);
PERSON* fcn_005c1280(void*, int, int, int);
void d2_ShowCabinetSpyDialog(char*);
static void d2_ShowCabinetSpyDialog_2(char*);
/* ADDRESS: GOLD 0x005812e0 */
void d2_ShowCabinetSpyDialog(char* building)
{
	int count;
	int lst;
	int dismiss;
	int button;
	int amounts[3];
	MSG m;
	ENTITY_TABLE_ENTRY* p;
	int dlg;
	int btn;
	int i;
	int amt;
	int j;
	int target;
	float f;
	FAVOR_MASK_FILTER filter;

	count = gm_CalcPersonWealth(gm_LocalPlayerSlot);
	f = (float) count;
	amounts[0] = (int) (f * 0.01f);
	amounts[1] = (int) (f * 0.015f);
	amounts[2] = (int) (f * 0.0199999996f);
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett_spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	i = d2_ShowTxt(0, 3, g_144a240, d2_CurrentWindowId);
	d2_Controls[i].value = 1;
	d2_Controls[i].width = *(unsigned short*) &g_f8f128[d2_CurrentWindowId * 0xf1];
	d2_SetElementFont(i, 0x54);
	lst = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(lst, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(lst, 3, g_144a244, g_144a248, g_144a24c);
	d2_SetForm(dlg, 3);
	btn = io_AppendText((char*) 0x4024);
	button = d2_GetWindowListItem(dlg, 3, btn);
	dismiss = d2_GetWindowListItem(dlg, 3, btn + 1);
	d2_DialogButtonAction = -1;
	do {
		j = d2_GetControlValue(lst);
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) 0x401e, 0x401c);
		amt = amounts[j];
		io_AppendText((char*) 0x401f, amt);
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == button) {
				if (gm_CheckEntityStock((char*) &gm_EntitySlotTable[gm_LocalPlayerSlot], amt, gm_ActiveTownIndex) &&
					he_HasNoActiveAssassinAction(building)) {
					p = gm_GetEntityTableEntry((char*) &gm_EntitySlotTable[gm_LocalPlayerSlot]);
					if (p) {
						p->f28 += amt;
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						gm_EntitySlotTable[gm_LocalPlayerSlot].entity_id,
						gm_ActiveTownIndex,
						amt
					);
					memset(&m, 0, sizeof(m));
					m.kind = 0x99;
					m.code = 2;
					m.f60 = -1;
					m.f64 = -1;
					m.f68 = 3;
					m.selected = j;
					count = -1;
					m.owner = gm_EntitySlotTable[*(unsigned short*) (building + 0x27)].entity_id;
					m.when_b = gm_GameTimeHour;
					target = *(int*) (building + 1);
					m.when_a = gm_CurrentYear;
					m.when_d = gm_GameTimeTailWord;
					m.when_c = gm_GameTimeSliceDword;
					m.target = target;
					m.target_copy = target;
					filter.mask = 0x7b4c4a0;
					filter.b = 0;
					((int (*)(unsigned short*, int, FAVOR_MASK_FILTER, int, float, int*)) ai_FindEntityInFavorRange)(
						(unsigned short*) &gm_EntitySlotTable[gm_LocalPlayerSlot],
						0,
						filter,
						0,
						100.0f,
						&count
					);
					m.favored = count;
					i = cm_SendCopyEntityData(&m);
					while (i != -1 && !cm_GetCommandStatus(i)) {
						main_RunFrameLoop((void*) 0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == dismiss) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowCabinetSpyDialog, 0x677c7));
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}

static void d2_ShowCabinetSpyDialog_2(char* building)
{
	int count;
	int lst;
	int amounts[3];
	int dismiss;
	int button;
	int dlg;
	int rolevals[3];
	MID mid;
	MSG m;
	PERSON* p;
	ENTITY_TABLE_ENTRY* q;
	int j;
	int i;
	int btn;
	int target;
	float f;

	lst = gm_CalcPersonWealth(gm_LocalPlayerSlot);
	memset(&mid, 0, sizeof(mid));
	memset(mid.arr, -1, sizeof(mid.arr));
	mid.f0 = 1;
	mid.f4 = 0x400;
	mid.f10 = 6;
	p = fcn_005c1280(&mid, g_144a1f4, 0, 0);
	if (p == 0) {
		return;
	}
	lst += gm_CalcPersonWealth(p->id);
	count = amt_GetRoleLevel(p->role) / 3 + 2;
	f = (float) count;
	rolevals[0] = (int) f;
	rolevals[1] = (int) (f * 1.5f);
	rolevals[2] = (int) (f + f);
	f = (float) lst;
	amounts[0] = (int) (f * 0.01f);
	amounts[1] = (int) (f * 0.015f);
	amounts[2] = (int) (f * 0.0199999996f);
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett_spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	i = d2_ShowTxt(0, 3, g_144a200, d2_CurrentWindowId);
	d2_Controls[i].value = 1;
	d2_Controls[i].width = *(unsigned short*) &g_f8f128[d2_CurrentWindowId * 0xf1];
	d2_SetElementFont(i, 0x54);
	lst = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(lst, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(lst, 3, g_144a204, g_144a208, g_144a20c);
	d2_SetForm(dlg, 3);
	btn = io_AppendText((char*) 0x4014);
	button = d2_GetWindowListItem(dlg, 3, btn);
	dismiss = d2_GetWindowListItem(dlg, 3, btn + 1);
	d2_DialogButtonAction = -1;
	do {
		j = d2_GetControlValue(lst);
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) 0x400e, 0x400c, p->id);
		io_AppendText((char*) 0x400f, rolevals[j], amounts[j]);
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == button) {
				if (gm_CheckEntityStock(
						(char*) &gm_EntitySlotTable[gm_LocalPlayerSlot],
						amounts[j],
						gm_ActiveTownIndex
					) &&
					d2_CheckActionBlocker((char*) &gm_EntitySlotTable[gm_LocalPlayerSlot], rolevals[j]) == 1 &&
					he_HasNoActiveAssassinAction(building)) {
					q = gm_GetEntityTableEntry((char*) &gm_EntitySlotTable[gm_LocalPlayerSlot]);
					if (q != 0) {
						q->f28 += amounts[j];
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						gm_EntitySlotTable[gm_LocalPlayerSlot].entity_id,
						gm_ActiveTownIndex,
						amounts[j]
					);
					gm_ModifyHealth(gm_EntitySlotTable[gm_LocalPlayerSlot].entity_id, -rolevals[j]);
					memset(&m, 0, sizeof(m));
					m.kind = 0x99;
					m.code = 2;
					m.f64 = -1;
					m.f68 = 2;
					m.selected = j;
					m.owner = gm_EntitySlotTable[*(unsigned short*) (building + 0x27)].entity_id;
					target = *(int*) (building + 1);
					m.when_a = gm_CurrentYear;
					m.when_b = gm_GameTimeHour;
					m.when_c = gm_GameTimeSliceDword;
					m.when_d = gm_GameTimeTailWord;
					m.target = target;
					m.target_copy = target;
					m.f60 = p->f4;
					if (p->p170 != 0) {
						m.favored = *(int*) (p->p170 + 1);
					}
					else if (p->p16c != 0) {
						m.favored = *(int*) (p->p16c + 1);
					}
					else {
						count = -1;
						ai_FindEntityInFavorRange(
							(unsigned short*) &gm_EntitySlotTable[gm_LocalPlayerSlot],
							0,
							0x7b4c4a0,
							0,
							0.0f,
							100.0f,
							&count
						);
						m.favored = count;
					}
					i = cm_SendCopyEntityData(&m);
					while (i != -1 && !cm_GetCommandStatus(i)) {
						main_RunFrameLoop((void*) 0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == dismiss) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowCabinetSpyDialog_2, 0x677c7));
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#else
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/client_types.h"

#include <string.h>
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x214];
};
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x5c - 0x16];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL;
#endif
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int favored_entity_count;
	int target_entity_id_copy;
	int f60;
	int f64;
	int f68;
	int selected_offer_index;
	char pad70[0x88];
};

struct CABINET_SPY_DIALOG_CONTROLS {
	int count;
	int offer_list_control_id;
	int dismiss_button_id;
	int offer_button_id;
	int offer_amounts[3];
};

#include "Develop/DieGildeAddOn/game/client_data.h"
int gm_CalcPersonWealth(unsigned short);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int gm_CheckEntityStock(char*, int, char);
int he_HasNoActiveAssassinAction(void*);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int ai_FindEntityInFavorRange(unsigned short*, int, int, int, float, float, int*);
int cm_SendCopyEntityData(struct msg*);
void d3snd_PlaySoundEffect(int, int, char*, int);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* txt_TextEntries[];
extern char str_KOMMENTARE[11];
extern char str_Locations_Domizil_kabinett_spy[31];
void d2_ShowCabinetSpyDialog(char*, char*);
#define CABINET_CALLBACK ((int) d2_ShowCabinetSpyDialog)
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x56f5f0: addresses read from its body (D18) */
#define CABINET_TEXT_TABLE ((int) txt_TextEntries + 0x10080)
#else
#define CABINET_TEXT_TABLE ((int) txt_TextEntries + 0x10080)
#endif
/* ADDRESS: GOLDTL 0x00589930 */
/* ADDRESS: GOLDDETL 0x0056f5f0 */
/* ADDRESS: GOLDDE 0x00581020 */
void d2_ShowCabinetSpyDialog(char* building)
{
	struct CABINET_SPY_DIALOG_CONTROLS act;
	struct msg m;
	ENTITY_TABLE_ENTRY* p;
	int dlg;
	int lst;
	int btn;
	int i;
	int amt;
	int j;
	int target;
	float f;

	act.count = gm_CalcPersonWealth(*&gm_LocalPlayerSlot);
	f = act.count;
	act.offer_amounts[0] = (f * 0.01f);
	act.offer_amounts[1] = (f * 0.015f);
	act.offer_amounts[2] = (f * 0.0199999996f);
	dlg = d2_LoadForm(0, 0, str_Locations_Domizil_kabinett_spy);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	i = d2_ShowTxt(0, 3, *(char**) CABINET_TEXT_TABLE, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) d2_Controls)[i].value_06c = 1;
	((D2_CONTROL_TL*) d2_Controls)[i].width = ((int*) &d2_WindowMetricsView)[*&d2_CurrentWindowId * 0xf3];
	d2_SetElementFont(i, 0x54);
	lst = d2_AddWindowValueGauge(0x57, 0x14, 200, 0, 100, 0x7b, 2, *&d2_CurrentWindowId);
	act.offer_list_control_id = lst;
	d2_SetElementValue(lst, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(
		lst,
		3,
		*(int*) (CABINET_TEXT_TABLE + 4),
		*(int*) (CABINET_TEXT_TABLE + 8),
		*(int*) (CABINET_TEXT_TABLE + 12)
	);
	d2_SetForm(dlg, 3);
	btn = io_AppendText((char*) (0x4024));
	act.offer_button_id = d2_GetWindowListItem(dlg, 3, btn);
	act.dismiss_button_id = d2_GetWindowListItem(dlg, 3, btn + 1);
	*&d2_DialogButtonAction = -1;
	do {
		j = d2_GetControlValue(lst);
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x401e), 0x401c);
		amt = act.offer_amounts[j];
		io_AppendText((char*) (0x401f), amt);
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (*&d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == act.offer_button_id) {
				if (gm_CheckEntityStock(
						(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot]

						,
						amt,
						*(char*) &gm_ActiveTownIndex
					) &&
					he_HasNoActiveAssassinAction(building)) {
					p = gm_GetEntityTableEntry(
						(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot]

					);
					if (p) {
						p->f_28 += amt;
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id

						,
						*(char*) &gm_ActiveTownIndex,
						amt
					);
					memset(&m, 0, sizeof(m));
					m.kind = 0x99;
					m.code = 2;
					m.f64 = -1;
					m.f60 = -1;
					m.selected_offer_index = j;
					m.f68 = 3;
					act.count = -1;
					m.f60 = -1;
					m.f64 = -1;
					m.f68 = 3;
					m.owner = ((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)].entity_id;
					*(int*) ((char*) &m.when + 4) = *(int*) ((char*) &gm_GameTime + 4);
					target = *(int*) (building + 1);
					*(int*) ((char*) &m.when) = *(int*) ((char*) &gm_GameTime);
					*(short*) ((char*) &m.when + 12) = *(short*) ((char*) &gm_GameTime + 12);
					*(int*) ((char*) &m.when + 8) = *(int*) ((char*) &gm_GameTime + 8);
					m.target = target;
					m.target_entity_id_copy = target;
					ai_FindEntityInFavorRange(
						(unsigned short*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot]

						,
						0,
						0x7b4c4a0,
						0,
						0.0f,
						100.0f,
						&act.count
					);
					m.favored_entity_count = act.count;
					i = cm_SendCopyEntityData(&m);
					while (i != -1 && !cm_GetCommandStatus(i)) {
						main_RunFrameLoop(0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, str_KOMMENTARE, 0);
					lst = act.offer_list_control_id;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == act.dismiss_button_id) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) CABINET_CALLBACK, 0x677c7));
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#endif
