/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

/* SIZE 0xf8 */
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37;
	int field;
	char pad3c[0x20];
	int who;
	unsigned char slot;
	char pad61[0x97];
};

extern pos14_7f4c00 gm_GameTime;

/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

void d2_ShowGreenMessageBox(int, int, int);
void d2_InitPlayerBar(char*, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_ShowModalMessageBox(int, int);
int cm_SendCopyEntityData(struct msg*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00572e40 */
/* ADDRESS: GOLDDE 0x00584900 */
int d2_ConfirmGrabpflege(char* who, char* request)
{
	int r;
	int ok;
	int cancel;
	struct msg m;
	int h;
	int s;
	int i;
	int id;
	ENTITY_RECORD* hh;

	r = 0;
	if (he_HasActiveGrabpflege(who, *(int*) (request + 4), *(unsigned char*) (request + 8)) != 0) {
		d2_ShowGreenMessageBox((int) txt_TextEntries[TXT_GRABPFLEGE_TITLE], (int) txt_TextEntries[16671], 0);
		return 0;
	}
	d2_InitPlayerBar(who, 0);
	h = d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x4120), 0x411e, 0x228);
	d2_SetForm(h, 2);
	s = io_AppendText((char*) (0x4121));
	ok = d2_GetWindowListItem(h, 2, s);
	cancel = d2_GetWindowListItem(h, 2, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				hh = 0;
				for (i = 0; i < 768; i++) {
					if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
						hh = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
						break;
					}
				}
				if (hh == 0) {
					d2_ShowModalMessageBox((int) txt_TextEntries[16531], 0);
				}
				else {
					memset(&m, 0, sizeof(m));
					m.kind = 0x8d;
					m.code = 1;
					m.owner = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (who + 0x27)].entity_id;
					m.target = *(int*) (who + 1);
					m.when = gm_GameTime;
					m.who = *(int*) (request + 4);
					m.slot = request[8];
					m.field = hh->entity_id;
					id = cm_SendCopyEntityData(&m);
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					r = 1;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_ConfirmGrabpflege, 0x677c7) != 0);
	d2_DestroyForm(h);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	return r;
}
