#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/client_types.h"

#include <string.h>
extern int d2_WindowMetricsView[1];
extern char str_KOMMENTARE[11];
#ifdef REBREW_GOLD
#endif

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

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_Locations_Domizil_kabinett_spy[31];
extern pos14_7f4c00 gm_GameTime;
extern unsigned char g_slot_table[];

void* d2_OpenTargetPicker(void*, char*, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void d2_SetValueGaugeStepLabels(int, int, ...);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int d2_CheckActionBlocker(char*, int);
void gm_ModifyHealth(int, int);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int cm_SendCopyEntityData(void*);
int main_RunFrameLoop(void*, int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void d2_DestroyForm(int);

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
	dlg = d2_LoadForm(0, 0, str_Locations_Domizil_kabinett_spy);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	elem = d2_ShowTxt(0, 3, txt_TextEntries[0x3fff], d2_CurrentWindowId);
	*(int*) ((char*) d2_Controls + elem * 0x2ec + 0x5c) = 1;
	*(short*) ((char*) d2_Controls + elem * 0x2ec + 0x14) =
		*((short*) &d2_Windows[d2_CurrentWindowId] + 4);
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
					d3snd_PlaySoundEffect(-7, 0, str_KOMMENTARE, 0);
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
#else
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/client_types.h"

#include <string.h>
extern int d2_WindowMetricsView[1];
extern char str_KOMMENTARE[11];
#ifdef REBREW_GOLD
#endif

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

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_Locations_Domizil_kabinett_spy[31];
extern pos14_7f4c00 gm_GameTime;
extern unsigned char g_slot_table[];

void* d2_OpenTargetPicker(void*, char*, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void d2_SetValueGaugeStepLabels(int, int, ...);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int d2_CheckActionBlocker(char*, int);
void gm_ModifyHealth(int, int);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int cm_SendCopyEntityData(void*);
int main_RunFrameLoop(void*, int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void d2_DestroyForm(int);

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
	dlg = d2_LoadForm(0, 0, str_Locations_Domizil_kabinett_spy);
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
				if (d2_CheckActionBlocker(g_slot_table + gm_LocalPlayerSlot * 0x21c, cost) == 1 &&
					he_HasNoActiveAssassinAction((void*) a0) != 0) {
					gm_ModifyHealth(*(int*) (g_slot_table + gm_LocalPlayerSlot * 0x21c + 4), -cost);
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
								(unsigned short*) (g_slot_table + gm_LocalPlayerSlot * 0x21c),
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
					d3snd_PlaySoundEffect(-7, 0, str_KOMMENTARE, 0);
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
#endif
