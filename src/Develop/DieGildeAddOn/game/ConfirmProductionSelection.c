/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	char padc[0x2a];
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	char pad60[0x10];
	int ids[4];
	char pad80[0x78];
} Packet;
/* SIZE 0xf8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */

int d2_ShowModalMessageBox(int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int cm_SendCopyEntityData(Packet*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* Inferred name from the selection dialog and production-command packet. */
/* ADDRESS: GOLDDETL 0x00593cf0 */
/* ADDRESS: GOLDDE 0x005a5d70 */
int ConfirmProductionSelection(int unused, char* a)
{
	int btn1;
	Packet pkt;
	int i;
	int n;
	int dlg;
	int s;
	int btn2;

	if (a == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[12] != 0) {
			break;
		}
	}
	if (i >= 768) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6750], 0);
		return 0;
	}
	dlg = d2_LoadForm(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a69));
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				n = 0;
				memset(pkt.ids, 0xff, sizeof(pkt.ids));
				for (i = 0; i < 768; i++) {
					if (n >= 4) {
						break;
					}
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[12] != 0) {
						pkt.ids[n] = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id;
						n++;
					}
				}
				if (n != 0) {
					pkt.type = 0x43;
					pkt.x36 = 2;
					pkt.x8 = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					pkt.x58 = *(int*) (a + 1);
					pkt.x5c = *(int*) (d2_VisitedBuilding + 1);
					for (; n < 4; n++) {
						pkt.ids[n] = -1;
					}
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
				}
				sv_ClearObjectSelection();
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) ConfirmProductionSelection, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
	return 1;
}
