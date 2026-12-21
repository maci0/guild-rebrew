/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0xf8 */
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37;
	int ids[4];
	char pad48[0xb0];
};

/* SIZE 0x21c */
typedef struct {
	int f0;
	int f4;
	char pad8[0x180];
	char b188;
	char pad189[0x93];
} House;

extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
extern char s_6ad434[];
extern char s_6811b0[];
extern int g_14b5ac0;
extern int g_14b5ac4;
extern int g_14b5ac8;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

void d2_InitPlayerBar(char*, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
void d2_ShowModalMessageBox(int, int);
void cm_SendCopyEntityData(struct msg*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005c7910 */
/* ADDRESS: GOLDDE 0x005d9890 */
void d2_OpenBlutracheDialog(char* e)
{
	int ids[2];
	int list[4];
	struct msg m;
	int dlg;
	int n;
	int i;

	d2_InitPlayerBar(e, 0);
	dlg = d2_LoadForm(0, 0, s_6ad434);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) ((int) s_6811b0));
	io_AppendText((char*) (0x41e7), 0x41e6, 0xed6);
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, g_14b5ac0, g_14b5ac4);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[0]) {
				n = 0;
				for (i = 0; i < 768; i++) {
					if (n >= 4) {
						break;
					}
					if (((House*) gm_EntitySlotTable)[i].b188 != 0) {
						list[n] = i;
						n++;
					}
				}
				if (n != 0) {
					memset(&m, 0, sizeof(m));
					m.b4 = 0xa1;
					m.b36 = 1;
					m.f8 = ((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f4;
					m.fc = *(int*) (e + 1);
					m.pos = gm_GameTime;
					for (i = 0; i < n; i++) {
						m.ids[i] = ((House*) gm_EntitySlotTable)[list[i]].f4;
					}
					cm_SendCopyEntityData(&m);
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_ShowModalMessageBox(g_14b5ac8, 0);
				}
			}
			else if (d2_CurrentElementId == ids[1]) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenBlutracheDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	d3_EndCameraAndUiMode();
}
