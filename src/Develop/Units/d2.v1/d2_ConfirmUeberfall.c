/* clang-format off */
#include "Develop/client_types.h"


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
	int ids[8];
	char str[0x20];
	char pad78[0x80];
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
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
char* he_StartHandlungSearch(int, int, int, int, int, int, int);
char* he_fn_Handlung(void);
int cm_SendCopyEntityData(Packet*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00582080 */
/* ADDRESS: GOLDDE 0x00593f40 */
int d2_ConfirmUeberfall(char* name)
{
	int btn2;
	int dlg;
	int btn1;
	Packet pkt;
	int r;
	int s;
	char* p;
	int* q;
	int i;

	r = 0;
	if (name == 0) {
		return 0;
	}
	dlg = d2_LoadForm(0, 0, "locations\\diebesgilde\\diebesgilde_einbruch");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a95));
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				for (p = he_StartHandlungSearch(
						 3,
						 0,
						 0x48,
						 2,
						 *(unsigned short*) (((char*) d2_InteriorBuilding) + 0x27),
						 3,
						 *(int*) (((char*) d2_InteriorBuilding) + 1)
					 );
					 p != 0;
					 p = he_fn_Handlung()) {
					if (strcmp(p + 0xac, name) == 0) {
						break;
					}
				}
				if (p == 0) {
					pkt.type = 0x48;
					pkt.x8 = (*&(
									(ENTITY_RECORD_VIEW*) gm_EntitySlotTable
					)[*(unsigned short*) (((char*) d2_InteriorBuilding) + 0x27)]
									.entity_id);
					pkt.xc = *(int*) (((char*) d2_InteriorBuilding) + 1);
					pkt.name = (*&gm_GameTime);
					pkt.x36 = 2;
					strcpy(pkt.str, name);
					for (i = 0; i < 8; i++) {
						pkt.ids[i] = -1;
					}
					d3snd_PlayWorkerOrderVoice();
					q = pkt.ids;
					for (i = 0; i < 32; i++) {
						if (((Player**) ch_ContextCharacters)[i] != 0 &&
							((Player**) ch_ContextCharacters)[i]->x188 != 0) {
							*q = ((Player**) ch_ContextCharacters)[i]->x4;
							q++;
						}
					}
					cm_SendCopyEntityData(&pkt);
				}
				sv_ClearObjectSelection();
				r = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ConfirmUeberfall, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}
