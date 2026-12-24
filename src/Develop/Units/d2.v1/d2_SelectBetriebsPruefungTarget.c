/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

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
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	int x64;
	char pad68[0x90];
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
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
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

/* ADDRESS: GOLDDETL 0x00594450 */
/* ADDRESS: GOLDDE 0x005a64d0 */
int d2_SelectBetriebsPruefungTarget(int unused, char* e)
{
	int btn1;
	Packet pkt;
	int i;
	int n;
	int dlg;
	int s;
	int btn2;

	if (e == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected) != 0) {
			break;
		}
	}
	if (i >= 768) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6750], 0);
		return 0;
	}
	if (e[0x5b] & 8) {
		d2_ShowModalMessageBox((int) txt_TextEntries[16348], 0);
		return 0;
	}
	dlg = d2_LoadForm(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a73), e);
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				memset(&pkt, 0, sizeof(pkt));
				pkt.type = 0x64;
				pkt.x8 = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id);
				pkt.xc = *(int*) (d2_VisitedBuilding + 1);
				pkt.name = (*&gm_GameTime);
				pkt.x36 = 1;
				pkt.x5c = *(int*) (e + 1);
				pkt.x60 = *(int*) (d2_VisitedBuilding + 1);
				pkt.x64 = *(int*) (sv_SelectedBuilding + 2);
				for (i = 0; i < 32; i++) {
					if (((Player**) ch_ContextCharacters)[i] != 0 && ((Player**) ch_ContextCharacters)[i]->x188 != 0) {
						pkt.x58 = ((Player**) ch_ContextCharacters)[i]->x4;
						cm_SendCopyEntityData(&pkt);
						d3snd_PlayWorkerOrderVoice();
						break;
					}
				}
				n = 0;
				for (i = 0; i < 32; i++) {
					if (((Player**) ch_ContextCharacters)[i] != 0 && ((Player**) ch_ContextCharacters)[i]->x188 != 0) {
						n++;
					}
				}
				if (n > 1) {
					d2_ShowModalMessageBox((int) txt_TextEntries[6772], 4);
				}
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_SelectBetriebsPruefungTarget, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}
