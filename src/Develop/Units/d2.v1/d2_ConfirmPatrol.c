/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"


#include <string.h>
/* clang-format on */

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37;
	int ids[6];
	char pad50[8];
	char str[0x20];
	int x78;
	int x7c;
	char pad80[0x78];
} Packet;
/* SIZE 0xf8 */

typedef struct {
	int x0;
	int x4;
	char pad8[0x180];
	unsigned char x188;
	char pad189[0x93];
} Player;
/* SIZE 0x21c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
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

/* ADDRESS: GOLDDETL 0x005941f0 */
/* ADDRESS: GOLDDE 0x005a6270 */
int d2_ConfirmPatrol(int unused, char* str)
{
	int btn2;
	int btn1;
	Packet pkt;
	int i;
	int n;
	int dlg;
	int s;

	if (str == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((Player*) gm_EntitySlotTable)[i].x188 != 0) {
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
	s = io_AppendText((char*) (0x1a70));
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				pkt.type = 0x65;
				pkt.x8 = ((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot].x4;
				pkt.xc = *(int*) (d2_VisitedBuilding + 1);
				pkt.name = (*&gm_GameTime);
				pkt.x36 = 2;
				strcpy(pkt.str, str);
				for (i = 0; i < 6; i++) {
					pkt.ids[i] = -1;
				}
				n = 0;
				pkt.x78 = *(int*) (d2_VisitedBuilding + 1);
				pkt.x7c = *(int*) (sv_SelectedBuilding + 2);
				for (i = 0; i < 32; i++) {
					if (n >= 6) {
						break;
					}
					if (((Player**) ch_ContextCharacters)[i] != 0 && ((Player**) ch_ContextCharacters)[i]->x188 != 0) {
						pkt.ids[n] = ((Player**) ch_ContextCharacters)[i]->x4;
						n++;
					}
				}
				if (n != 0) {
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
				}
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ConfirmPatrol, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}
