/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
int d2_GetControlValue(int);
int d2_CheckActionBlocker(ENTITY_RECORD*, int);
void gm_ModifyHealth(int, int);
void gs_ClearTargetStraftaten(int, int);
int d2_ShowModalMessageBox(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00590ae0 */
/* ADDRESS: GOLDDE 0x005a2b60 */
void d2_OpenBeichteDialog(unsigned char* e)
{
	int flag;
	int btnA;
	int btnB;
	int btnC;
	int dlg;
	int amt;
	int v;
	ENTITY_RECORD* me;

	flag = 0;
	btnA = -1;
	btnC = -1;
	btnB = -1;
	if (*(unsigned short*) (e + 0x27) == 0xffff) {
		return;
	}
	amt = gm_CountStraftatenForEntity(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id);
	dlg = d2_LoadForm(0, 0, "Locations\\Kirche\\Beichte");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x197f));
	if (amt != 0) {
		btnB = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1981), amt));
		d2_SetElementValue(btnB, 2, 6, 2);
		btnA = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1982)));
		btnC = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1983)));
		flag = 1;
	}
	else {
		io_AppendText((char*) (0x1980));
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && flag != 0) {
			if (d2_CurrentElementId == btnA) {
				me = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
				v = d2_GetControlValue(btnB);
				if (d2_CheckActionBlocker(me, v) != 0) {
					gm_ModifyHealth(me->entity_id, -v);
					if (*(unsigned short*) (e + 0x27) != 0xffff &&
						*(unsigned short*) (e + 0x27) != gm_LocalPlayerSlot) {
						gm_ModifyHealth(
							((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (e + 0x27)].entity_id,
							1
						);
						he_NotifyConfession(
							((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
							((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*)
													gm_EntitySlotTable)[*(unsigned short*) (e + 0x27)]),
							(int) e
						);
					}
					gs_ClearTargetStraftaten(me->entity_id, v / 2);
					d2_ShowModalMessageBox((int) txt_TextEntries[6532], 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == btnC) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenBeichteDialog, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dlg);
}
