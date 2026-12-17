/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#pragma pack(push, 1)
/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x222];
	unsigned char level;
	char pad224[0x29];
} Office;

/* SIZE 0x25 */
typedef struct {
	unsigned char office;
	char pad1[4];
	char name[0x20];
} Player;
#pragma pack(pop)

/* SIZE 0x290 */
typedef struct {
	char pad0[0x28c];
	int style;
} Dialog;

extern char* d2_CurrentWindow;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);

int gm_CalcBuildingRoundBalance(Player*, int, int*);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

void d2_ShowGebaeudeRoundBalance(Player* p)
{
	int st[21];
	Office* o;
	int box;

	o = (Office*) (lpGebaeudePROT + p->office * sizeof(Office));
	box = d2_LoadForm(0x3c, 0, "Runden\\Spielerrunde_Ende_geb");
	d2_CenterDialogWindows(box);
	d2_SetForm(box, 1);
	((Dialog*) d2_CurrentWindow)->style = 0x55;
	gm_GetBuildingTypeCategory(p->office);
	if (gm_CalcBuildingRoundBalance(p, (unsigned short) (*(int*) &gm_LocalPlayerSlot), st) != 0) {
		if (p->name[0] != 0) {
			io_AppendText("$A$Z%1s >%s<$2A", p->office * 14 + 0x48e, p->name);
		}
		else {
			io_AppendText("$A$Z%1s$2A", p->office * 14 + 0x48e);
		}
		if (st[0] != 0) {
			io_AppendText((char*) 0x2039, st[0]);
		}
		if (st[2] != 0) {
			io_AppendText((char*) 0x203a, st[2]);
		}
		if (st[6] != 0) {
			io_AppendText((char*) 0x203b, o->level + 0x130, st[6]);
		}
		if (st[4] + st[5] != 0) {
			io_AppendText((char*) 0x203c, st[4] + st[5]);
		}
		if (st[8] != 0) {
			io_AppendText((char*) 0x203d, st[8]);
		}
		if (st[12] != 0) {
			io_AppendText((char*) 0x203e, st[12]);
		}
		if (st[15] != 0) {
			io_AppendText((char*) 0x203f, st[15]);
		}
		if (st[13] != 0) {
			io_AppendText((char*) 0x2040, st[13]);
		}
		if (st[14] != 0) {
			io_AppendText((char*) 0x2041, st[14]);
		}
		if (st[19] != 0) {
			io_AppendText((char*) 0x2042, st[19]);
		}
		if (st[18] != 0) {
			if (o->kind == 4 || o->kind == 0x10 || o->kind == 0x13) {
				io_AppendText((char*) 0x2043, st[18]);
			}
			else {
				io_AppendText((char*) 0x2044, st[18]);
			}
		}
		if (st[1] != 0) {
			io_AppendText((char*) 0x2045, st[1]);
		}
		if (st[20] > 0) {
			io_AppendText((char*) 0x2046, st[20]);
		}
		else if (st[20] < 0) {
			io_AppendText((char*) 0x2047, st[20] + st[18]);
		}
	}
	while (main_RunFrameLoop(d2_ShowGebaeudeRoundBalance, 0x24087) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(box);
}
