#if defined(REBREW_GOLD)
#include <string.h>

extern unsigned short gm_LocalPlayerSlot;
extern __int64 gm_TargetPersonTypeMask;
extern int d2_CurrentWindowId;
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern unsigned char g_slot_table[];
extern char str_dollar_C[];
extern char str_Locations_zigeuner_blutrache[29];
extern int d2_DialogCloseRequested;
extern int g_144a9dc[];

void fcn_00521440(int, int, int);
char* fcn_005c1280(void*, int, int, int);
void d3_EndCameraAndUiMode(void);
int d2_LoadForm(short, short, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterTopLevelWindows(int);
int d2_SetForm(int, int);
void d2_UpdateWindowSpriteBounds(int);
int d2_AddWindowSlider(int, int, int, int, int, int, int, int);
void d2_SetElementValue(int, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_GetControlValue(int);
int io_AppendText(char*, ...);
int d2_CheckActionBlocker(void*, int);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_ModifyHealth(int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int main_RunFrameLoop(void*, unsigned int);
void d2_FreeWindowSlot(int);
/* ADDRESS: GOLD 0x005d96f0 */
void d2_RunEhrerbietungDialog(char* entity)
{
	int ids[2];
	struct {
		int kind;
		int flags;
		int mask;
		int filter;
		int type;
		int pad[2];
		int ids[8];
		int tail[5];
	} query;
	char text[1024];
	char* target;
	int dialog;
	int control;
	int amount;

	if (*(unsigned short*) (entity + 0x27) == 0xffff) {
		d3_EndCameraAndUiMode();
		return;
	}
	if (*(unsigned char*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 0x1cc) & 0x20) {
		fcn_00521440(g_144a9dc[0], g_144a9dc[1], 0);
		return;
	}
	memset(&query, 0, sizeof(query));
	memset(query.ids, -1, sizeof(query.ids));
	query.mask = *(int*) &gm_TargetPersonTypeMask;
	query.kind = 1;
	query.flags = 0x400;
	query.type = 6;
	query.filter = ((int*) &gm_TargetPersonTypeMask)[1];
	target = fcn_005c1280(&query, g_144a9dc[2], 0, 0);
	if (target == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	dialog = d2_LoadForm(0, 0, str_Locations_zigeuner_blutrache);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterTopLevelWindows(dialog);
	d2_SetForm(dialog, 0);
	d2_UpdateWindowSpriteBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 2);
	control = d2_AddWindowSlider(0x57, 7, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(control, 2, 8, 2, 1);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, g_144a9dc[5], g_144a9dc[6]);
	do {
		amount = d2_GetControlValue(control);
		d2_SetForm(dialog, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) 0x420a, 0x4207, *(unsigned short*) target, amount);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				if (d2_CheckActionBlocker((void*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c), amount) == 1) {
					cm_RequestChangeBits(
						*(int*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 4),
						0x1cc,
						4,
						0x20,
						0
					);
					gm_ModifyHealth(*(int*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 4), -amount);
					cm_RequestCopyEntityData(
						*(int*) (g_slot_table + (int) gm_LocalPlayerSlot * 0x21c + 4),
						*(int*) (target + 4),
						amount * 5,
						1
					);
					if (target[2] == 6 || target[2] == 7) {
						io_FormatTextBuffer(text, 0x420e, gm_LocalPlayerSlot);
						he_PostEntityMessage(*(int*) (target + 4), -1, text, 0, 0x5f0, "_NACHRICHTEN_ZIGEUNER_04");
					}
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunEhrerbietungDialog, 0x677c7) != 0);
	d2_FreeWindowSlot(dialog);
	d3_EndCameraAndUiMode();
}
#else
#include <string.h>

/* Entity query */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#if defined(REBREW_GOLDDETL)
#define EHRE_TEXT_BASE 0x145aa9c
#else
#define EHRE_TEXT_BASE 0x14b5b3c
#endif
#if defined(REBREW_GOLDDETL)
#define g_EhreTexts g_145aa9c
#else
#define g_EhreTexts g_14b5b3c
#endif
extern int g_EhreTexts[];
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
#include "d2_gui.h"

extern int gm_TargetPersonTypeMask;
extern int gm_TargetPersonFilter;
extern int io_RightButtonReleased;
#include "Develop/DieGildeAddOn/game/entity_record.h"
void d2_ShowGreenMessageBox(int, int, int);
int d2_OpenTargetPicker(char*, int, int, void*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_GetControlValue(int);
int io_AppendText(char*, ...);
int d2_CheckActionBlocker(void*, int);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_ModifyHealth(int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, int, int, char*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005e6360 */
/* ADDRESS: GOLDDETL 0x005c7620 */
void d2_RunEhrerbietungDialog(char* entity)
{
	int ids[2];
	struct {
		int kind;
		int flags;
		int mask;
		int filter;
		int type;
		int pad[2];
		int ids[8];
		int tail[5];
	} query;
	char text[1024];
	char* target;
	int dialog;
	int control;
	int amount;

	if (*(unsigned short*) (entity + 0x27) == 0xffff) {
		d3_EndCameraAndUiMode();
		return;
	}
	if (*(unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_flags & 0x20) {
		d2_ShowGreenMessageBox(*(int*) (EHRE_TEXT_BASE + 0), *(int*) (EHRE_TEXT_BASE + 4), 0);
		return;
	}
	memset(&query, 0, sizeof(query));
	memset(query.ids, -1, sizeof(query.ids));
	query.mask = gm_TargetPersonTypeMask;
	query.kind = 1;
	query.flags = 0x400;
	query.type = 6;
	query.filter = gm_TargetPersonFilter;
	target = (char*) d2_OpenTargetPicker((char*) &query, g_EhreTexts[2], 0, 0);
	if (target == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	dialog = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 2);
	control = d2_AddWindowValueGauge(0x57, 7, 200, 0, 100, 0x7b, 2, d2_CurrentWindowId);
	d2_SetElementValue(control, 2, 8, 2, 1);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, *(int*) (EHRE_TEXT_BASE + 20), *(int*) (EHRE_TEXT_BASE + 24));
	do {
		amount = d2_GetControlValue(control);
		d2_SetForm(dialog, 1);
		io_AppendText((char*) ((int) str_dollar_C));
		io_AppendText((char*) (0x420a), 0x4207, ((ENTITY_SLOT*) target)->entity_index.u16, amount);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				if (d2_CheckActionBlocker((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], amount) ==
					1) {
					cm_RequestChangeBits(
						((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						0x1cc,
						4,
						0x20,
						0
					);
					gm_ModifyHealth(((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id, -amount);
					cm_RequestCopyEntityData(
						((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						((ENTITY_SLOT*) target)->entity_id.s32,
						amount * 5,
						1
					);
					if (target[2] == 6 || target[2] == 7) {
						io_FormatTextBuffer(text, 0x420e, gm_LocalPlayerSlot);
						he_PostEntityMessage(
							((ENTITY_SLOT*) target)->entity_id.s32,
							-1,
							text,
							0,
							0x5f0,
							"_NACHRICHTEN_ZIGEUNER_04"
						);
					}
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunEhrerbietungDialog, 0x677c7) != 0);
	d2_DestroyForm(dialog);
	d3_EndCameraAndUiMode();
}
#endif
