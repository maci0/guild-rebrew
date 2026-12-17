/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
#pragma intrinsic(memset)

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern __int64 gm_TargetPersonTypeMask;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char str_misc_perga_rolle[];

int d2_CheckActionBlocker(void*, int);
void io_FormatTextBuffer(void*, int, ...);
unsigned short* d2_OpenTargetPicker(int*, char*, int, int);
int CountMatchingStraftatEntries(int, unsigned short);
void d2_ShowModalMessageBox(char*, int);
int d2_LoadForm(int, int, void*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void*, int);
void cm_SendCopyEntityData(char* msg);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005a2ed0 */
void d2_ShowAnschwaerzenDialog(int selected_obj)
{
	int cancel_btn;
	int confirm_btn;
	int msg[0x14];
	char buf[0x40];
	char text[0x200];
	unsigned short* accused;
	unsigned short* judge;
	int crime_count;
	int dlg;
	int text_idx;
	int judge_id;

	if (d2_CheckActionBlocker(&((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 2) == 0) {
		return;
	}
	if (selected_obj == 0) {
		return;
	}
	memset(msg, 0, sizeof(msg));
	msg[1] = 0x400;
	msg[4] = 6;
	msg[2] = (*(int*) &gm_TargetPersonTypeMask);
	msg[3] = gm_TargetPersonFilter;
	io_FormatTextBuffer(buf, 0x175f);
	accused = d2_OpenTargetPicker(msg, buf, 0, 0);
	if (accused == 0) {
		return;
	}
	io_FormatTextBuffer(buf, 0x1760, *accused);
	judge = d2_OpenTargetPicker(msg, buf, 0, 0);
	if (judge == 0) {
		return;
	}
	crime_count = CountMatchingStraftatEntries(((ENTITY_SLOT*) accused)->entity_id.s32, gm_LocalPlayerSlot);
	if (crime_count <= 0) {
		io_FormatTextBuffer(text, 0x1756, *accused);
		d2_ShowModalMessageBox(text, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	if (d2_CheckActionBlocker(&((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 3) == 0) {
		d3_EndCameraAndUiMode();
		return;
	}
	dlg = d2_LoadForm(0, 0, str_misc_perga_rolle);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	text_idx = io_AppendText((char*) 0x1761, crime_count, (crime_count != 1) + 0x1752, *judge, *accused);
	confirm_btn = d2_GetWindowListItem(dlg, 1, text_idx);
	cancel_btn = d2_GetWindowListItem(dlg, 1, text_idx + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == confirm_btn) {
				char ev[0xf8];

				judge_id = ((ENTITY_SLOT*) judge)->entity_id.s32;
				((HE_MESSAGE_HEADER*) ev)->f_8.s32 = judge_id;
				((HE_MESSAGE_HEADER*) ev)->f_c.s32 = judge_id;
				*(int*) (ev + 0x5c) = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (ev + 0x60) = judge_id;
				*(int*) (ev + 0x58) = ((ENTITY_SLOT*) accused)->entity_id.s32;
				ev[4] = 0x2f;
				ev[0x36] = 9;
				cm_SendCopyEntityData(ev);
				cm_RequestModifyHealth(((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id, -3);
				io_FormatTextBuffer(text, 0x1762, *judge);
				d2_ShowModalMessageBox(text, 0);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel_btn) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowAnschwaerzenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
