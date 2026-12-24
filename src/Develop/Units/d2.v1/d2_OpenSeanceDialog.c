/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x1c4];
	unsigned char flags;
	char pad1cd[0x4f];
};

/* SIZE 0x44 */
struct rec44 {
	int v[0x11];
};

/* SIZE 0x58 */
struct result {
	int kind;
	int cost;
	int f8;
	unsigned char fc;
	char padd[3];
	int f10;
	struct rec44 rec;
};

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

void d2_ShowGreenMessageBox(int, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_CheckActionBlocker(struct house*, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00573c70 */
/* ADDRESS: GOLDDE 0x00585750 */
int d2_OpenSeanceDialog(int a1, char* s, struct result* out)
{
	int b8;
	int price[3];
	int r;
	int h;
	int b4;
	int b6;
	int cancel;
	int k;
	struct rec44* p;

	r = 0;
	out->cost = 0;
	out->kind = 0;
	out->f8 = *(int*) (s + 0x20);
	out->fc = s[0x24];
	price[0] = 4;
	price[1] = 6;
	price[2] = 8;
	out->f10 = **(int**) (s + 0x2c + *(int*) (s + 0x88) * 0xc);
	p = *(struct rec44**) (s + 0x2c + *(int*) (s + 0x88) * 0xc);
	out->rec = *p;
	if ((((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot].flags & 8) != 0) {
		d2_ShowGreenMessageBox((int) txt_TextEntries[16588], (int) txt_TextEntries[16589], 0);
		return 0;
	}
	h = d2_LoadForm(0, 0, "Locations\\Friedhof\\Seance");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x40ce), 0x40cc);
	d2_SetForm(h, 2);
	b4 = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40cf), 4));
	b6 = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40d0), 6));
	b8 = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40d1), 8));
	cancel = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x40d2)));
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
			else {
				if (d2_CurrentElementId == b4) {
					k = d2_CheckActionBlocker(&((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 4);
				}
				else if (d2_CurrentElementId == b6) {
					k = d2_CheckActionBlocker(&((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 6) * 2;
				}
				else if (d2_CurrentElementId == b8) {
					k = d2_CheckActionBlocker(&((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 8) * 3;
				}
				else {
					continue;
				}
				if (k != 0) {
					out->kind = k;
					out->cost = price[k - 1];
					r = 1;
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop(d2_OpenSeanceDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	return r;
}
