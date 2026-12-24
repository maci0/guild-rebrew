#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/vfs/txt_text_ids.h"
int d2_CheckOwnerBlocked(char* obj);
void d2_InitPlayerBar(char* obj, int a);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_ShowModalMessageBox(int a, int b);
void cm_SendCopyEntityData(int packet);
void d3snd_PlayWorkerOrderVoice(void);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);
void d3_EndCameraAndUiMode(void);

/* ADDRESS: GOLDTL 0x005ae000 */
/* ADDRESS: GOLD 0x005a4ce0 */
/* ADDRESS: GOLDDE 0x005a4b90 */
/* ADDRESS: GOLDDETL 0x00592b10 */
void d2_ShowTaschendiebstahlDialog(char* obj)
{
	char packet[0xf8];
	int* ids;
	char* e;
	int dlg;
	int n;
	int i;
	int r;
	int idx;

	r = d2_CheckOwnerBlocked(obj);
	if (r != 0) {
		return;
	}
	d2_InitPlayerBar(obj, 0);
	dlg = d2_LoadForm(0, 0, "locations\\diebesgilde\\taschendiebstahl");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x19f0));
	d2_DialogButtonAction = -1;
	ids = (int*) (packet + 0x38);
	for (i = 0; i < 6; i++) {
		ids[i] = -1;
	}
	n = 0;
	do {
		d2_UpdateBuildingWorkerSlots(obj);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				for (e = (char*) ch_ContextCharacters; (int) e < (int) (ch_ContextCharacters + 32) && n < 6; e += 4) {
					char* p;

					p = *(char**) e;
					if (p != 0 && p[0x188] != 0) {
						ids[n] = *(int*) (p + 4);
						n++;
					}
				}
				if (n != 0) {
					idx = *(unsigned short*) (obj + 0x27);
					packet[4] = 0x61;
					((HE_MESSAGE_HEADER*) packet)->f_8.s32 =
						*(int*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]) + 4);
					((HE_MESSAGE_HEADER*) packet)->f_c.s32 = *(int*) (obj + 1);
					((HE_MESSAGE_HEADER*) packet)->game_time = gm_GameTime.a;
					((HE_MESSAGE_HEADER*) packet)->game_time_hour.s32 = gm_GameTime.b;
					((HE_MESSAGE_HEADER*) packet)->game_time_slice = gm_GameTime.c;
					((HE_MESSAGE_HEADER*) packet)->game_time_tail.u16 = gm_GameTime.d;
					packet[0x36] = 1;
					*(int*) (packet + 0x80) = *(int*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]) + 4);
					cm_SendCopyEntityData((int) packet);
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[6627], 0);
				}
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowTaschendiebstahlDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	d3_EndCameraAndUiMode();
}
