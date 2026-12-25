/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/client_types.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#include "Develop/Units/d2.v1/gold_window.h"
#endif
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/he_message_99.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */

#define CONTROLS ((D2_GUI_CONTROL*) d2_Controls)
#define WINDOW_WIDTH(n) (((WINDOW_BOUNDS*) ((char*) d2_Windows + (n) * D2_WINDOW_SIZE))->width)
#define D2_LAEHMUNG_PICKER_TITLE ((int) txt_TextEntries[16428])

/* The start of a d2_Windows record. */
typedef struct {
	int value_00;
	D2_COORD left;
	D2_COORD top;
	D2_COORD width;
	D2_COORD height;
} WINDOW_BOUNDS;

typedef struct {
	unsigned short id;
	char pad2[2];
	int entity_id;
	char rest[0x214];
} ENTITY_RECORD_d2_ShowCabinetSpyDialog;

typedef struct {
	char pad0[0x28];
	int f28;
} ENTITY_TABLE_ENTRY_d2_ShowCabinetSpyDialog;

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
} MSG_d2_ShowCabinetSpyDialog;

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

#if defined(REBREW_GOLD)
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x5c - 0x16];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL;

#endif
typedef struct {
	int f0;
	int f4;
	int pad8[2];
	int f10;
	int pad14[2];
	int f1c[8];
	int pad3c[5];
} ENTITY_QUERY_PARAMS;

typedef struct {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	int f64;
	int f68;
	int f6c;
	char pad70[0x88];
} FORGE_EVIDENCE_REQ;

#pragma pack(push, 1)
typedef struct FORGE_ENTITY {
	unsigned short slot;
	char pad02[2];
	int id;
	char pad08[0x15e];
	unsigned char role;
	char pad167[5];
	int f16c;
	int f170;
} FORGE_ENTITY;

typedef struct FORGE_BUILDING {
	char pad00[1];
	int id;
	char pad05[0x22];
	unsigned short owner;
} FORGE_BUILDING;

#pragma pack(pop)
typedef struct F8 {
	int mask;
	int b;
} F8;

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
	int f58;
	int f5c;
	int f60;
	int f64;
	int f68;
	int f6c;
	char pad70[0x88];
};

typedef struct {
	char p0[4];
	int f4;
	char p8[0x21c - 8];
} KABINETT_ENTITY_SLOT;

void d2_ShowModalMessageBox(int, int);

#if !defined(REBREW_GOLD)
extern char d2_Windows[];
#endif
extern pos14_7f4c00 gm_GameTime;

#if defined(REBREW_GOLD)
extern int gm_GameTimeHour;
#endif
int gm_CalcPersonWealth(unsigned short);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int gm_CheckEntityStock(char*, int, char);
ENTITY_TABLE_ENTRY_d2_ShowCabinetSpyDialog* gm_GetEntityTableEntry(char*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int ai_FindEntityInFavorRange(unsigned short*, int, int, int, float, float, int*);
int cm_SendCopyEntityData(MSG_d2_ShowCabinetSpyDialog*);
int main_RunFrameLoop(void*, int);
void d3snd_PlaySoundEffect(int, int, char*, int);
int d2_CheckActionBlocker(char*, int);
void gm_ModifyHealth(int, int);
PERSON* fcn_005c1280(void*, int, int, int);
static void d2_ShowCabinetSpyDialog_2(char*);
extern int d2_WindowMetricsView[1];
void* d2_OpenTargetPicker(void*, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
int RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(char*);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
unsigned int d2_RunProduktionDialog();
void cm_AppendPacketFieldDelta(int, int, int, int*);
int cm_RequestChangeAttribute(void);
void d2_RunDomizilKabinettDialog(int unused, char* p);
void d2_RunKanoneUI(int h);
void d2_RunDomizilKanoneMenu(int dlg, char* msg);

/* ADDRESS: GOLDDETL 0x0056f5b0 */
/* ADDRESS: GOLDDE 0x00580fe0 */
int he_HasNoActiveAssassinAction(void* entry)
{
	void* match;

	match = he_HasActiveAction0x99(*(int*) ((char*) entry + 1));
	if (match != 0) {
		d2_ShowModalMessageBox((int) txt_TextEntries[TXT_ASSASSIN_ACTION_ACTIVE_MESSAGE], 0);
	}
	return match == 0;
}

#if defined(REBREW_GOLD)
#define d2_Windows (*(char (*)[1]) d2_Windows)
#endif
#if !defined(REBREW_GOLD)
#define gm_GameTimeHour (*(int*) &gm_GameTimeHour)
#endif
/* ADDRESS: GOLD 0x005812e0 */
/* ADDRESS: GOLDDE 0x00581020 */
/* ADDRESS: GOLDDETL 0x0056f5f0 */
/* ADDRESS: GOLDTL 0x00589930 */
void d2_ShowCabinetSpyDialog(char* building)
{
	int count;
	int lst;
	int dismiss;
	int button;
	int amounts[3];
	MSG_d2_ShowCabinetSpyDialog m;
	ENTITY_TABLE_ENTRY_d2_ShowCabinetSpyDialog* p;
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
	i = d2_ShowTxt(0, 3, txt_TextEntries[0x4020], d2_CurrentWindowId);
	CONTROLS[i].value_06c = 1;
	CONTROLS[i].width = WINDOW_WIDTH(d2_CurrentWindowId);
	d2_SetElementFont(i, 0x54);
	lst = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(lst, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(
		lst,
		3,
		(int) txt_TextEntries[0x4021],
		(int) txt_TextEntries[0x4022],
		(int) txt_TextEntries[0x4023]
	);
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
				if (gm_CheckEntityStock(
						(char*) &((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
						amt,
						(*(char*) &gm_ActiveTownIndex)
					) &&
					he_HasNoActiveAssassinAction(building)) {
					p = gm_GetEntityTableEntry(
						(char*) &((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot]
					);
					if (p) {
						p->f28 += amt;
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						(*(char*) &gm_ActiveTownIndex),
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
					m.owner = ((ENTITY_RECORD_d2_ShowCabinetSpyDialog*)
								   gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)]
								  .entity_id;
					m.when_b = gm_GameTimeHour;
					target = *(int*) (building + 1);
					m.when_a = *(int*) &gm_GameTime;
					m.when_d = (*(unsigned short*) &gm_GameTimeTailWord);
					m.when_c = gm_GameTimeSliceDword;
					m.target = target;
					m.target_copy = target;
					filter.mask = 0x7b4c4a0;
					filter.b = 0;
					((int (*)(unsigned short*, int, FAVOR_MASK_FILTER, int, float, int*)) ai_FindEntityInFavorRange)(
						(unsigned short*) &(
							(ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable
						)[gm_LocalPlayerSlot],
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
#if !defined(REBREW_GOLD)
#undef gm_GameTimeHour
#endif
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

#if defined(REBREW_GOLD)
#define d2_Windows (*(char (*)[1]) d2_Windows)
#endif
#if !defined(REBREW_GOLD)
#define gm_GameTimeHour (*(int*) &gm_GameTimeHour)
#endif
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
	MSG_d2_ShowCabinetSpyDialog m;
	PERSON* p;
	ENTITY_TABLE_ENTRY_d2_ShowCabinetSpyDialog* q;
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
	p = fcn_005c1280(&mid, (int) txt_TextEntries[0x400d], 0, 0);
	if (p == 0) {
		return;
	}
	lst += gm_CalcPersonWealth(p->id);
	count = ((int (*)(unsigned char)) amt_GetRoleLevel)(p->role) / 3 + 2;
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
	i = d2_ShowTxt(0, 3, txt_TextEntries[0x4010], d2_CurrentWindowId);
	CONTROLS[i].value_06c = 1;
	CONTROLS[i].width = WINDOW_WIDTH(d2_CurrentWindowId);
	d2_SetElementFont(i, 0x54);
	lst = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(lst, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(
		lst,
		3,
		(int) txt_TextEntries[0x4011],
		(int) txt_TextEntries[0x4012],
		(int) txt_TextEntries[0x4013]
	);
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
						(char*) &((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
						amounts[j],
						(*(char*) &gm_ActiveTownIndex)
					) &&
					d2_CheckActionBlocker(
						(char*) &((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
						rolevals[j]
					) == 1 &&
					he_HasNoActiveAssassinAction(building)) {
					q = gm_GetEntityTableEntry(
						(char*) &((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot]
					);
					if (q != 0) {
						q->f28 += amounts[j];
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						(*(char*) &gm_ActiveTownIndex),
						amounts[j]
					);
					gm_ModifyHealth(
						((ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						-rolevals[j]
					);
					memset(&m, 0, sizeof(m));
					m.kind = 0x99;
					m.code = 2;
					m.f64 = -1;
					m.f68 = 2;
					m.selected = j;
					m.owner = ((ENTITY_RECORD_d2_ShowCabinetSpyDialog*)
								   gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)]
								  .entity_id;
					target = *(int*) (building + 1);
					m.when_a = *(int*) &gm_GameTime;
					m.when_b = gm_GameTimeHour;
					m.when_c = gm_GameTimeSliceDword;
					m.when_d = (*(unsigned short*) &gm_GameTimeTailWord);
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
							(unsigned short*) &(
								(ENTITY_RECORD_d2_ShowCabinetSpyDialog*) gm_EntitySlotTable
							)[gm_LocalPlayerSlot],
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
#if !defined(REBREW_GOLD)
#undef gm_GameTimeHour
#endif
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

/* ADDRESS: GOLDTL 0x00589d00 */
/* ADDRESS: GOLDDETL 0x0056f9c0 */
/* ADDRESS: GOLD 0x005816c0 */
/* ADDRESS: GOLDDE 0x00581400 */
void d2_RunBeweiseFaelschenDialog(FORGE_BUILDING* building)
{
	FORGE_ENTITY* selectedEntity; /* picked target */
	ENTITY_QUERY_PARAMS q;
	int amt[3];
	int dlg;
	int no;
	int yes;
	int ids[3];
	int total;
	int n;
	int elem;
	int btn;
	int sel;
	int pick;
	int id;
	FAVOR_MASK_FILTER f;

	total = gm_CalcPersonWealth(gm_LocalPlayerSlot);
	memset(&q, 0, sizeof(q));
	memset(q.f1c, -1, sizeof(q.f1c));
	q.f0 = 1;
	q.f4 = 0x400;
	q.f10 = 6;
	selectedEntity = d2_OpenTargetPicker(&q, (int) txt_TextEntries[0x400d], 0, 0);
	if (selectedEntity == 0) {
		return;
	}
	total += gm_CalcPersonWealth(selectedEntity->slot);
	n = amt_GetRoleLevel(selectedEntity->role) / 3 + 2;
	amt[0] = (float) n;
	amt[1] = (1.5f * (float) n);
	amt[2] = ((float) n + (float) n);
	ids[0] = (0.01f * (float) total);
	ids[1] = (0.015f * (float) total);
	ids[2] = ((float) total * 0.02f);
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett_spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	elem = d2_ShowTxt(0, 3, txt_TextEntries[0x4010], d2_CurrentWindowId);
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[elem].value_06c)) = 1;
#if defined(REBREW_GOLD)
	((D2_CONTROL_TL*) d2_Controls)[elem].width = *(short*) (d2_CurrentWindowId * 0x3c4 + (int) d2_WindowMetricsView);
#else
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[elem].width)) =
		*(int*) (d2_CurrentWindowId * 0x3cc + (int) d2_WindowMetricsView);
#endif
	d2_SetElementFont(elem, 0x54);
	elem = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(elem, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(
		elem,
		3,
		(int) txt_TextEntries[0x4011],
		(int) txt_TextEntries[0x4012],
		(int) txt_TextEntries[0x4013]
	);
	d2_SetForm(dlg, 3);
	btn = io_AppendText((char*) (0x4014));
	no = d2_GetWindowListItem(dlg, 3, btn);
	yes = d2_GetWindowListItem(dlg, 3, btn + 1);
	d2_DialogButtonAction = -1;
	do {
		sel = d2_GetControlValue(elem);
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x400e), 0x400c, selectedEntity->slot);
		io_AppendText((char*) (0x400f), amt[sel], ids[sel]);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			pick = d2_CurrentElementId;
			if (pick == no) {
				ENTITY_TABLE_ENTRY* p;

				if (gm_CheckEntityStock(
						(gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c),
						ids[sel],
						gm_ActiveTownIndex
					) != 0 &&
					d2_CheckActionBlocker((gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c), amt[sel]) ==
						1 &&
					he_HasNoActiveAssassinAction(building) != 0) {
					p = gm_GetEntityTableEntry((gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c));
					if (p != 0) {
						p->f_28 += ids[sel];
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c),
						gm_ActiveTownIndex,
						ids[sel]
					);
					gm_ModifyHealth(*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c), -amt[sel]);
					{
						FORGE_EVIDENCE_REQ req;
						memset(&req, 0, sizeof(req));
						req.kind = 0x99;
						req.code = 2;
						req.f64 = -1;
						req.f68 = 2;
						req.f6c = sel;
						req.owner = *(int*) (gm_EntityIdField + (unsigned int) building->owner * 0x21c);
						id = building->id;
						req.target = id;
						req.when = gm_GameTime;
						req.f5c = id;
						{
							int p170 = selectedEntity->f170;
							req.f60 = selectedEntity->id;
							if (p170 != 0) {
								req.f58 = *(int*) (p170 + 1);
							}
							else if (selectedEntity->f16c != 0) {
								req.f58 = *(int*) (selectedEntity->f16c + 1);
							}
							else {
								n = -1;
								f.mask = 0x7b4c4a0;
								f.b = 0;
								((int (*)(unsigned short*, int, FAVOR_MASK_FILTER, int, float, int*))
									 ai_FindEntityInFavorRange)(
									(unsigned short*) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c),
									0,
									f,
									0,
									100.0f,
									&n
								);
								req.f58 = n;
							}
						}
						id = cm_SendCopyEntityData(&req);
					}
					if (id != -1) {
						do {
							if (cm_GetCommandStatus(id) != 0) {
								break;
							}
							main_RunFrameLoop(0, 0x20007);
						} while (1);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (pick == yes) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunBeweiseFaelschenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((void* (*)(void*, char*, int, int) ) d2_OpenTargetPicker)
#endif
#if defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(void*)) cm_SendCopyEntityData)
#endif
#if defined(REBREW_GOLD)
#define d3snd_PlaySoundEffect ((int (*)(int, int, char*, int)) d3snd_PlaySoundEffect)
#endif
#if !defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((void* (*)(void*, char*, int, int) ) d2_OpenTargetPicker)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(void*)) cm_SendCopyEntityData)
#endif
#if !defined(REBREW_GOLD)
#define d3snd_PlaySoundEffect ((int (*)(int, int, char*, int)) d3snd_PlaySoundEffect)
#endif
/* Builds the stock-trade dialog for the selected building, pumps the dialog
 * message loop and hands the scene back to the shared frame function. */
/* ADDRESS: GOLD 0x00581c10 */
void d2_RunSpyCabinetDialog(int a0)
{
	int ids[3];
	int q[20];
	char* targetEntity;
	int dlg;
	int elem;
	int confirmButton;
	int cancelButton;
	int v16;
	int sel;
	int id;
	int i;
	int n;
	int cost;
	F8 f;
	char* linkedObject;

	for (i = 0; i < 20; i++) {
		q[i] = 0;
	}
	for (i = 7; i < 15; i++) {
		q[i] = -1;
	}
	q[0] = 1;
	q[1] = 0x400;
	q[4] = 6;
	targetEntity = d2_OpenTargetPicker(q, txt_TextEntries[0x3ffc], 0, 0);
	if (targetEntity == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	n = amt_GetRoleLevel(((ENTITY_SLOT*) targetEntity)->f_166.u8) / 3 + 2;
	ids[0] = n + 3;
	ids[1] = n + 5;
	ids[2] = n + 8;
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett_spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	elem = d2_ShowTxt(0, 3, txt_TextEntries[0x3fff], d2_CurrentWindowId);
	*(int*) ((char*) d2_Controls + elem * 0x2ec + 0x5c) = 1;
	*(short*) ((char*) d2_Controls + elem * 0x2ec + 0x14) = *((short*) &d2_Windows[d2_CurrentWindowId] + 4);
	d2_SetElementFont(elem, 0x54);
	elem = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(elem, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(elem, 3, txt_TextEntries[0x4000], txt_TextEntries[0x4001], txt_TextEntries[0x4002]);
	d2_SetForm(dlg, 3);
	v16 = io_AppendText((char*) (0x4003));
	confirmButton = d2_GetWindowListItem(dlg, 3, v16);
	cancelButton = d2_GetWindowListItem(dlg, 3, v16 + 1);
	d2_DialogButtonAction = -1;
	do {
		sel = d2_GetControlValue(elem);
		v16 = sel;
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x3ffd), 0x3ffb, ((ENTITY_SLOT*) targetEntity)->entity_index.u16, n);
		cost = ids[sel];
		io_AppendText((char*) (0x3ffe), cost);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == confirmButton) {
				if (d2_CheckActionBlocker(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c, cost) == 1 &&
					he_HasNoActiveAssassinAction((void*) a0) != 0) {
					gm_ModifyHealth(*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c + 4), -cost);
					{
						struct msg req;
						memset(&req, 0, sizeof(req));
						req.kind = 0x99;
						req.code = 2;
						req.f64 = -1;
						req.f68 = 1;
						req.owner = *(int*) (*(unsigned short*) (a0 + 0x27) * 0x21c + (int) gm_EntityIdField);
						req.target = *(int*) (a0 + 1);
						req.when = gm_GameTime;
						req.f5c = *(int*) (a0 + 1);
						linkedObject = ((ENTITY_SLOT*) targetEntity)->current_building.p;
						req.f60 = ((ENTITY_SLOT*) targetEntity)->entity_id.s32;
						req.f6c = v16;
						if (linkedObject != 0) {
							req.f58 = ((BUILDING_RECORD*) linkedObject)->entity_id.s32;
						}
						else if (((ENTITY_SLOT*) targetEntity)->home_building.s32 != 0) {
							req.f58 = *(int*) (((ENTITY_SLOT*) targetEntity)->home_building.s32 + 1);
						}
						else {
							v16 = -1;
							f.mask = 0x7b4c4a0;
							f.b = 0;
							((int (*)(unsigned short*, int, F8, int, float, int*)) ai_FindEntityInFavorRange)(
								(unsigned short*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c),
								0,
								f,
								0,
								100.0f,
								&v16
							);
							req.f58 = v16;
						}
						i = cm_SendCopyEntityData(&req);
					}
					while (i != -1 && cm_GetCommandStatus(i) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancelButton) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunSpyCabinetDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef d3snd_PlaySoundEffect
#endif
#if !defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if !defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif
#if defined(REBREW_GOLD)
#undef d3snd_PlaySoundEffect
#endif
#if defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((void* (*)(void*, char*, int, int) ) d2_OpenTargetPicker)
#endif
#if defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(void*)) cm_SendCopyEntityData)
#endif
#if defined(REBREW_GOLD)
#define d3snd_PlaySoundEffect ((int (*)(int, int, char*, int)) d3snd_PlaySoundEffect)
#endif
#if !defined(REBREW_GOLD)
#define d2_OpenTargetPicker ((void* (*)(void*, char*, int, int) ) d2_OpenTargetPicker)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(void*)) cm_SendCopyEntityData)
#endif
#if !defined(REBREW_GOLD)
#define d3snd_PlaySoundEffect ((int (*)(int, int, char*, int)) d3snd_PlaySoundEffect)
#endif
/* Builds the stock-trade dialog for the selected building, pumps the dialog
 * message loop and hands the scene back to the shared frame function. */
/* ADDRESS: GOLDTL 0x0058a250 */
/* ADDRESS: GOLDDETL 0x0056ff10 */
/* ADDRESS: GOLDDE 0x00581950 */
void d2_RunSpyCabinetDialog(int a0)
{
	int ids[3];
	int q[20];
	char* targetEntity;
	int dlg;
	int elem;
	int confirmButton;
	int cancelButton;
	int v16;
	int sel;
	int id;
	int i;
	int n;
	int cost;
	F8 f;
	char* linkedObject;

	for (i = 0; i < 20; i++) {
		q[i] = 0;
	}
	for (i = 7; i < 15; i++) {
		q[i] = -1;
	}
	q[0] = 1;
	q[1] = 0x400;
	q[4] = 6;
	targetEntity = d2_OpenTargetPicker(q, txt_TextEntries[0x3ffc], 0, 0);
	if (targetEntity == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	n = amt_GetRoleLevel(((ENTITY_SLOT*) targetEntity)->f_166.u8) / 3 + 2;
	ids[0] = n + 3;
	ids[1] = n + 5;
	ids[2] = n + 8;
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett_spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	elem = d2_ShowTxt(0, 3, txt_TextEntries[0x3fff], d2_CurrentWindowId);
	*(int*) (elem * 0x2f4 + (int) d2_Controls + 0x6c) = 1;
	*(int*) (elem * 0x2f4 + (int) d2_Controls + 0x18) =
		*(int*) (d2_CurrentWindowId * 0x3cc + (int) d2_WindowMetricsView);
	d2_SetElementFont(elem, 0x54);
	elem = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(elem, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(elem, 3, txt_TextEntries[0x4000], txt_TextEntries[0x4001], txt_TextEntries[0x4002]);
	d2_SetForm(dlg, 3);
	v16 = io_AppendText((char*) (0x4003));
	confirmButton = d2_GetWindowListItem(dlg, 3, v16);
	cancelButton = d2_GetWindowListItem(dlg, 3, v16 + 1);
	d2_DialogButtonAction = -1;
	do {
		sel = d2_GetControlValue(elem);
		v16 = sel;
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x3ffd), 0x3ffb, ((ENTITY_SLOT*) targetEntity)->entity_index.u16, n);
		cost = ids[sel];
		io_AppendText((char*) (0x3ffe), cost);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == confirmButton) {
				if (d2_CheckActionBlocker(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c, cost) == 1 &&
					he_HasNoActiveAssassinAction((void*) a0) != 0) {
					gm_ModifyHealth(*(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c + 4), -cost);
					{
						struct msg req;
						memset(&req, 0, sizeof(req));
						req.kind = 0x99;
						req.code = 2;
						req.f64 = -1;
						req.f68 = 1;
						req.owner = *(int*) (*(unsigned short*) (a0 + 0x27) * 0x21c + (int) gm_EntityIdField);
						req.target = *(int*) (a0 + 1);
						req.when = gm_GameTime;
						req.f5c = *(int*) (a0 + 1);
						linkedObject = ((ENTITY_SLOT*) targetEntity)->current_building.p;
						req.f60 = ((ENTITY_SLOT*) targetEntity)->entity_id.s32;
						req.f6c = v16;
						if (linkedObject != 0) {
							req.f58 = ((BUILDING_RECORD*) linkedObject)->entity_id.s32;
						}
						else if (((ENTITY_SLOT*) targetEntity)->home_building.s32 != 0) {
							req.f58 = *(int*) (((ENTITY_SLOT*) targetEntity)->home_building.s32 + 1);
						}
						else {
							v16 = -1;
							f.mask = 0x7b4c4a0;
							f.b = 0;
							((int (*)(unsigned short*, int, F8, int, float, int*)) ai_FindEntityInFavorRange)(
								(unsigned short*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c),
								0,
								f,
								0,
								100.0f,
								&v16
							);
							req.f58 = v16;
						}
						i = cm_SendCopyEntityData(&req);
					}
					while (i != -1 && cm_GetCommandStatus(i) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancelButton) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunSpyCabinetDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef d3snd_PlaySoundEffect
#endif
#if !defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if !defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif
#if defined(REBREW_GOLD)
#undef d3snd_PlaySoundEffect
#endif
#if defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if defined(REBREW_GOLD)
#undef d2_OpenTargetPicker
#endif

#endif
#if defined(REBREW_GOLD)
#define gm_GameTimeHour (*(unsigned short*) &gm_GameTimeHour)
#endif
/* ADDRESS: GOLDTL 0x0058a6b0 */
/* ADDRESS: GOLDDETL 0x00570370 */
/* ADDRESS: GOLDDE 0x00581db0 */
/* ADDRESS: GOLD 0x00582070 */
void d2_RunSchleichendeLaehmungDialog(int gebaeudeArg)
{
	int id;

	int dlg;
	int h2;
	int h1;
	struct {
		int kind, mask, pad[2], mode, pad2[2], slots[8], tail[5];
	} query;
	char text[0x400];
	int base;
	char* current;
	int price;
	char* sel;
	ENTITY_TABLE_ENTRY* rec;
	F8 f;
	char* gebaeude;

	gebaeude = (char*) gebaeudeArg;

	base = gm_CalcPersonWealth(gm_LocalPlayerSlot);
	memset(&query, 0, sizeof(query));
	memset(query.slots, 0xff, 8 * sizeof(int));
	query.kind = 1;
	query.mask = 0x400;
	query.mode = 6;
	sel = d2_OpenTargetPicker(&query.kind, D2_LAEHMUNG_PICKER_TITLE, 0, 0);
	if (he_HasNoActiveAction0x9b(sel) == 0) {
		((void (*)(char*, int, unsigned short))
			 io_FormatTextBuffer)(text, 0x4030, ((ENTITY_SLOT*) sel)->entity_index.u16);
		d2_ShowModalMessageBox(text, 0);
		return;
	}
	if (sel == 0) {
		return;
	}
	price = (gm_CalcPersonWealth(((ENTITY_SLOT*) sel)->entity_index.u16) + base) * 0.02f;
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText("$C");
	io_AppendText((char*) (0x402e), 0x402b, price, ((ENTITY_SLOT*) sel)->entity_index.u16);
	d2_SetForm(dlg, 2);
	h2 = io_AppendText((char*) (0x402f));
	h1 = d2_GetWindowListItem(dlg, 2, h2);
	h2 = d2_GetWindowListItem(dlg, 2, h2 + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == h1) {
				if (gm_CheckEntityStock(
						&((KABINETT_ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
						price,
						gm_ActiveTownIndex
					) != 0 &&
					d2_CheckActionBlocker(&((KABINETT_ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0x10) ==
						1 &&
					he_HasNoActiveAssassinAction(gebaeude) != 0) {
					rec = gm_GetEntityTableEntry(&((KABINETT_ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
					if (rec != 0) {
						rec->f_28 += price;
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						((KABINETT_ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4,
						gm_ActiveTownIndex,
						price
					);
					gm_ModifyHealth(((KABINETT_ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4, -0x10);
					{
						char msg[0xf8];

						memset(msg, 0, sizeof(msg));
						((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
							((KABINETT_ENTITY_SLOT*) gm_EntitySlotTable)[*(unsigned short*) (gebaeude + 0x27)].f4;
						((HE_MESSAGE_HEADER*) msg)->f_c.s32 = id = *(int*) (gebaeude + 1);
						((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
						((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
						((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
						((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
						msg[4] = 0x99;
						msg[0x36] = 2;
						((HE_MESSAGE_99*) msg)->f_60 = ((ENTITY_SLOT*) sel)->entity_id.s32;
						((HE_MESSAGE_99*) msg)->f_64 = -1;
						((HE_MESSAGE_99*) msg)->f_68 = 4;
						((HE_MESSAGE_99*) msg)->f_5c = id;
						current = ((ENTITY_SLOT*) sel)->current_building.p;
						((HE_MESSAGE_99*) msg)->f_6c = 0;
						if (current != 0) {
							((HE_MESSAGE_99*) msg)->f_58 = *(int*) (current + 1);
						}
						else if (((ENTITY_SLOT*) sel)->home_building.p != 0) {
							((HE_MESSAGE_99*) msg)->f_58 = *(int*) (((ENTITY_SLOT*) sel)->home_building.p + 1);
						}
						else {
							int tmp = -1;
							f.mask = 0x7b4c4a0;
							f.b = 0;
							((int (*)(KABINETT_ENTITY_SLOT* p, int kind, F8 f, int c, float r, int* out))
								 ai_FindEntityInFavorRange)(
								&((KABINETT_ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
								0,
								f,
								0,
								100.0f,
								&tmp
							);
							((HE_MESSAGE_99*) msg)->f_58 = tmp;
						}
						id = cm_SendCopyEntityData(msg);
					}
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", -1);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == h2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunSchleichendeLaehmungDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#if defined(REBREW_GOLD)
#undef gm_GameTimeHour
#endif

/* ADDRESS: GOLDDETL 0x00570790 */
/* ADDRESS: GOLDDE 0x005821d0 */
void d2_RunAlchemistMenu(char* a, char* b)
{
	int book;
	int alch;
	int x;
	int y;
	int contract;
	int store;
	int transport;
	int alchcontract;
	int r;

	contract = 0;
	store = 0;
	transport = 0;
	book = 0;
	alchcontract = 0;
	alch = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunAlchemistMenu, 0x67fff) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_SelectedEntityUiFlags & 0x200) {
			alch = RegisterStatusText("contact_REZEPTBUCH", (int) txt_TextEntries[16462], 0x16);
			book = RegisterStatusText("contact_PRODUKTION_ALCHIMIST", (int) txt_TextEntries[8054], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			contract = RegisterStatusText("contact_CONTRACT", (int) txt_TextEntries[16440], 0xe);
			store = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			alchcontract = RegisterStatusText("contact_ALCHIMISTENVERTRAG", (int) txt_TextEntries[16439], 0x16);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(a);
			}
			else if (sv_ClickedObjekt == store) {
				d2_ShowLagerOptions(a, *(int*) (a + 0x5d));
			}
			else if (*(int*) (b + 0x1c) != 0) {
				d2_RunDomizilKabinettDialog(a, b);
			}
			else if (sv_ClickedObjekt == book) {
				r = he_GetActionProgress(a, &y, (float*) &x, 0);
				if (r != 0) {
					d2_ShowModalMessageBox((int) txt_TextEntries[16812 + r], 0x100);
				}
				else {
					d2_RunProduktionDialog(a);
				}
			}
			else if (sv_ClickedObjekt == alch) {
				d2_ShowAlchemyFormulaBook((int) a);
			}
			else if (sv_ClickedObjekt == alchcontract) {
				d2_RunAlchemistryWorkshopDialog(a);
			}
			else if (sv_ClickedObjekt == contract) {
				d2_RunAlchemyDialog(a);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00570970 */
/* ADDRESS: GOLDDE 0x005823b0 */
void d2_RunDomizilKabinettDialog(int unused, char* p)
{
	int ok;
	int cancel;
	int b;
	int h;
	int s;
	int v;
	int id;

	b = *(int*) (p + 0x20);
	h = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText("$C");
	io_AppendText((char*) (0x407d), 0x4171, b);
	d2_SetForm(h, 2);
	s = io_AppendText((char*) (0x407e));
	ok = d2_GetWindowListItem(h, 2, s);
	cancel = d2_GetWindowListItem(h, 2, s + 1);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (d2_CheckActionBlocker(
						((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						b
					) == 1) {
					v = 0;
					gm_ModifyHealth(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id, -b);
					cm_BeginPacketFieldDelta(p, *(int*) (p + 2));
					cm_AppendPacketFieldDelta(4, 1, 0x1c, &v);
					cm_AppendPacketFieldDelta(4, 1, 0x20, &v);
					id = cm_RequestChangeAttribute();
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunDomizilKabinettDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x0058ae60 */
/* ADDRESS: GOLDDETL 0x00570b20 */
/* ADDRESS: GOLDDE 0x00582560 */
/* ADDRESS: GOLD 0x00582820 */
void d2_RunDomizilKanoneMenu(int dlg, char* msg)
{
	char* control;

	control = 0;
	d2_ClearStatusTextSlots();
	if (!main_RunFrameLoop((void*) d2_RunDomizilKanoneMenu, 0x67fff)) {
		return;
	}
	do {
		if (d2_SelectedEntityUiFlags & 0x400) {
			control = RegisterStatusText("contact_KANONE", txt_TextEntries[16477], 0x16);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (((char*) sv_ClickedObjekt) != 0) {
			if (*(int*) (msg + 0x1c) != 0) {
				d2_RunDomizilKabinettDialog(dlg, msg);
			}
			else if (((char*) sv_ClickedObjekt) == control) {
				d2_RunKanoneUI(dlg);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunDomizilKanoneMenu, 0x67fff));
}

/* ADDRESS: GOLDDETL 0x00570bc0 */
/* ADDRESS: GOLDDE 0x00582600 */
void d2_RunDomizilKabinettMenu(int entityId, char* msg)
{
	int k1;
	int k2;
	int k3;
	int k4;

	k1 = 0;
	k2 = 0;
	k3 = 0;
	k4 = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunDomizilKabinettMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x400) {
			k1 = RegisterStatusText("contact_VERGIFTEN", (int) txt_TextEntries[16378], 0x16);
			k2 = RegisterStatusText("contact_SPIONE_AUSSCHALTEN", (int) txt_TextEntries[16411], 0x16);
			k3 = RegisterStatusText("contact_SCHLEICHENDE_LAEHMUNG", (int) txt_TextEntries[16426], 0x16);
			k4 = RegisterStatusText("contact_BEWEISE_FAELSCHEN", (int) txt_TextEntries[16395], 0x16);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0) {
			if (*(int*) (msg + 0x1c) != 0) {
				d2_RunDomizilKabinettDialog(entityId, msg);
			}
			else if (sv_ClickedObjekt == k1) {
				d2_RunSpyCabinetDialog(entityId);
			}
			else if (sv_ClickedObjekt == k2) {
				d2_ShowCabinetSpyDialog((char*) entityId);
			}
			else if (sv_ClickedObjekt == k3) {
				d2_RunSchleichendeLaehmungDialog(entityId);
			}
			else if (sv_ClickedObjekt == k4) {
				d2_RunBeweiseFaelschenDialog(entityId);
			}
		}
	}
}
