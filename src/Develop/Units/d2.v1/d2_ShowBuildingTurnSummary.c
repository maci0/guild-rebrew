typedef struct {
	unsigned char x0;
	char pad1[0x222];
	unsigned char x223;
	char pad224[0x29];
} Shop;
/* SIZE 0x24d */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char* d2_CurrentWindow;
extern char s_6a4320[];
extern char s_6a4310[];
extern char s_6a4304[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
/* Preserve the original declaration order for native register allocation. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

void gm_CalcBuildingRoundBalance(unsigned char*, int, int*);
int gm_GetEntityMood(unsigned char*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

void d2_ShowBuildingTurnSummary(unsigned char* a)
{
	int st[21];
	Shop* t;
	int dlg;

	t = &((Shop*) lpGebaeudePROT)[a[0]];
	dlg = d2_LoadForm(0x3c, 0, s_6a4320);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	*(int*) (d2_CurrentWindow + 0x28c) = 0x56;
	gm_GetBuildingTypeCategory(a[0]);
	gm_CalcBuildingRoundBalance(a, gm_LocalPlayerSlot, st);
	if (a[5] != 0) {
		io_AppendText((char*) ((int) s_6a4310), a[0] * 14 + 0x48e, a + 5);
	}
	else {
		io_AppendText((char*) ((int) s_6a4304), a[0] * 14 + 0x48e);
	}
	io_AppendText((char*) (0xa3), gm_GetEntityMood(a));
	if (st[0] != 0) {
		io_AppendText((char*) (0xa4), st[0]);
	}
	if (st[2] != 0) {
		io_AppendText((char*) (0xa5), st[2]);
	}
	if (st[6] != 0) {
		io_AppendText((char*) (0xa6), t->x223 + 0x130, st[6]);
	}
	{
		int sum45;
		sum45 = st[4] + st[5];
		if (sum45 != 0) {
			io_AppendText((char*) (0xa7), sum45);
		}
	}
	if (st[8] != 0) {
		io_AppendText((char*) (0xa8), st[8]);
	}
	if (st[12] != 0) {
		io_AppendText((char*) (0xa9), st[12]);
	}
	if (st[15] != 0) {
		io_AppendText((char*) (0xaa), st[15]);
	}
	if (st[13] != 0) {
		io_AppendText((char*) (0xab), st[13]);
	}
	if (st[14] != 0) {
		io_AppendText((char*) (0xac), st[14]);
	}
	if (st[19] != 0) {
		io_AppendText((char*) (0xad), st[19]);
	}
	if (st[18] != 0) {
		if (t->x0 == 4 || t->x0 == 0x10 || t->x0 == 0x13) {
			io_AppendText((char*) (0xb3), st[18]);
		}
		else {
			io_AppendText((char*) (0xae), st[18]);
		}
	}
	if (st[1] != 0) {
		io_AppendText((char*) (0xaf), st[1]);
	}
	if (st[20] > 0) {
		io_AppendText((char*) (0xb0), st[20]);
	}
	else if (st[20] < 0) {
		io_AppendText((char*) (0xb1), st[20] + st[18]);
	}
	if (main_RunFrameLoop((void*) d2_ShowBuildingTurnSummary, 0x677c7) != 0) {
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowBuildingTurnSummary, 0x677c7) != 0);
	}
	d2_DestroyForm(dlg);
}
