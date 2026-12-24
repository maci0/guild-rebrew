typedef struct {
	char b[14];
} Name14;
/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	Name14 name;
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet;
/* SIZE 0xf8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* SIZE 0x21c */

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* clang-format off */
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
int io_FormatTextBuffer(char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005af550 */
/* ADDRESS: GOLDDETL 0x00593f50 */
/* ADDRESS: GOLDDE 0x005a5fd0 */
/* ADDRESS: GOLD 0x005a6120 */
int d2_RunStadtwacheDispatchDialog(int unused, char* param)
{
	Packet pkt;
	char buf[0x400];
	int flag;
	int count;
	int btn2;
	int btn1;
	int dlg;
	int btn;
	int i;
	int n;

	flag = 0;
	if (param == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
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
	btn = io_AppendText((char*) (0x1a6d), param);
	btn1 = d2_GetWindowListItem(dlg, 1, btn);
	btn2 = d2_GetWindowListItem(dlg, 1, btn + 1);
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
					if (n >= 6) {
						break;
					}
					if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
						pkt.ids[n] = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id;
						n++;
					}
				}
				if (n != 0) {
					count = 0;
					pkt.type = 0x44;
					pkt.x8 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					pkt.x36 = 2;
					pkt.x58 = *(int*) (param + 1);
					pkt.x5c = *(int*) (d2_VisitedBuilding + 1);
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
					flag = 1;
					for (i = 0; i < 768; i++) {
						if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
							count++;
						}
					}
					if (count > 6) {
						io_FormatTextBuffer(buf, 0x19ef, 6);
						d2_ShowModalMessageBox((int) buf, 0);
					}
				}
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunStadtwacheDispatchDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return flag;
}
