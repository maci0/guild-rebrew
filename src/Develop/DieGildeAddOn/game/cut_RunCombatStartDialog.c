/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int cut_CombatResolved;
extern unsigned short* cut_CombatAttackerEntity;
extern unsigned short* cut_CombatDefenderEntity;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int cut_PlunderedAmount;
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern double dbl_0_75;
extern double dbl_0_8;

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void* gm_StartFilteredEntitySearch(int, int, int);
int cut_GetBuildingCombatType(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int gm_GetScaledEntitySkill(char*, int);
int main_RunFrameLoop(void*, int);
int gm_QueryEntities(int, int, ...);
int gm_SearchTable67(int);
int gm_FindRecordById(int);
int gm_CalcEntityInventoryStats(char*, int*);
float gm_GetSeasonPrice(int id, unsigned char a);
int d2_GetWindowListItem(int, int, int);
void d2_SetSlotVisibility(int, int);
int gm_RandomMod(int);
void io_FormatTextBuffer(void*, int, ...);
void d2_DestroyForm(int);

/* Record buffer filled by gm_CalcEntityInventoryStats: two counts, a per-entry value table,
 * the id table and the weight table. */
struct item_table {
	int count_a;
	int count_b;
	int values[16];
	unsigned short ids[16];
	int weights[16];
	int sum1;
	int sum2;
	int acc;
	int last;
};

/* Modal sub-dialog for picking the guard shift. The first block drives the
 * generic selection page, the second the concrete shift of one guard. */
#if defined(REBREW_GOLD)
#define COMBAT_START_ACCEPT_ACTION 0
#else
#define COMBAT_START_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x004d5940 */
/* ADDRESS: GOLDDETL 0x004c2890 */
unsigned int cut_RunCombatStartDialog(int dialogState)
{
	char str[1024];
	char text[1024];
	struct item_table items;
	int total;
	int t;
	int win;
	unsigned int answer;
	int count;
	float v;
	int sel;
	int id;
	int rec;
	int k;
	int r;
	int n;
	int t4;
	int clicked;
	int* p;
	int i;

	answer = 1;
	count = 0;
	sel = 0;
	win = d2_LoadForm(0, 0, "cutscenes\\combat_start");
	d2_CenterForm(win, 3);
	cut_CombatResolved = 0;
	id = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x14));
	rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
	k = cut_GetBuildingCombatType(rec);
	d2_SetForm(win, 1);
	if (*((char*) cut_CombatDefenderEntity + 2) == 6) {
		if (*(unsigned char*) (dialogState + 0x7c) & 2) {
			io_AppendText((char*) (0x1138), k + 0x1125, rec, *cut_CombatAttackerEntity, id);
			d2_SetForm(win, 2);
			sel = io_AppendText((char*) (0x113a), *cut_CombatAttackerEntity, id);
		}
		else if (*(unsigned char*) (dialogState + 0x7c) & 1) {
			p = (int*) (dialogState + 0x100);
			i = 3;
			do {
				if (*p != -1) {
					count += 1;
				}
				p++;
				i--;
			} while (i);
			v = gm_GetEntitySkill((char*) cut_CombatDefenderEntity, 3);
			io_AppendText((char*) (0x112e), rec, *cut_CombatAttackerEntity);
			d2_SetForm(win, 2);
			io_AppendText((char*) (0x112f), count, 0xc10);
			if (v >= 0.5) {
				if (*(int*) (dialogState + 0x110)) {
					io_AppendText((char*) (0x1134));
				}
				else {
					io_AppendText((char*) (0x1135));
				}
			}
			if (v >= dbl_0_75) {
				t = gm_GetScaledEntitySkill((char*) cut_CombatAttackerEntity, 3);
				t = ((float) t * 0.023809524f);
				if (t > 4) {
					t = 4;
				}
				io_AppendText((char*) (0x1131), (t < 0 ? 0 : t) + 0x1128);
			}
			if (!*((char*) cut_CombatAttackerEntity + 9)) {
				sel = io_AppendText((char*) (0x1133), 0x1136);
			}
			else {
				sel = io_AppendText((char*) (0x1133), 0x1137);
			}
		}
		else if (*(unsigned char*) (dialogState + 0x7c) & 4) {
			io_AppendText((char*) (0x113b), rec, *cut_CombatAttackerEntity);
			d2_SetForm(win, 2);
			sel = io_AppendText((char*) (0x113c), *cut_CombatAttackerEntity, id);
		}
		d2_SetForm(win, 1);
		io_AppendText((char*) (0x1132));
		d2_DrawCombatParticipants((char*) (dialogState + 0xc0), 0, 0xb4);
		d2_GetWindowListItem(win, 2, sel);
		d2_GetWindowListItem(win, 2, sel + 1);
		t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		while (t) {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
				cut_CombatResolved = 1;
				answer = 0;
			}
			if (d2_DialogButtonAction == COMBAT_START_ACCEPT_ACTION) {
				answer = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction == 1) {
				cut_CombatResolved = 1;
				answer = 0;
				d2_DialogCloseRequested = 1;
			}

			t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		}
	}
	if ((*(unsigned char*) (dialogState + 0x7c) & 1) && *((char*) cut_CombatAttackerEntity + 2) == 6 &&
		!cut_CombatResolved) {

		items.count_a = 0;
		total = 0;
		p = &items.count_b;
		sel = 0x2d;
		while (sel) {
			*p = 0;
			p++;
			sel--;
		}
		p = (int*) (dialogState + 0x100);
		i = 3;
		do {
			if (*p != -1) {
				count += 1;
			}
			p++;
			i--;
		} while (i);
		sel = *(int*) (gm_QueryEntities(0, 2, 7, 1, *(int*) (dialogState + 0x100)) + 0x24);
		d2_SetForm(win, 1);
		io_AppendText((char*) ((int) &str_dollar_C));
		if (sel) {
			sel = gm_SearchTable67(*(unsigned int*) (sel + 0xb4));
			r = 0;
			p = (int*) (dialogState + 0xc0);
			i = 0x10;
			do {
				if (*p != -1) {
					r += 1;
				}
				p++;
				i--;
			} while (i);
			if (sel) {
				io_AppendText((char*) (0x113d), count, 0xc10, sel, *cut_CombatDefenderEntity, r);
			}
		}
		t = gm_GetScaledEntitySkill((char*) cut_CombatAttackerEntity, 3);
		t = ((float) t * 0.023809524f);
		if (t > 4) {
			t = 4;
		}
		if (*(int*) (dialogState + 0x110)) {
			io_AppendText((char*) (0x113e), (t < 0 ? 0 : t) + 0x1128);
		}
		else {
			io_AppendText((char*) (0x113f));
		}
		d2_DrawPartyStoreItems(0x10, 0x96, 0);
		p = (int*) (dialogState + 0x100);
		i = 3;
		do {
			if (*p != -1) {
				sel = gm_FindRecordById(*p);
				if (sel) {
					gm_CalcEntityInventoryStats((char*) sel, (int*) &items);
					sel = 0;
					if (0 < items.count_b) {
						do {
							total =
								(gm_GetSeasonPrice(items.ids[sel], gm_ActiveTownIndex) * (float) items.weights[sel] +
								 (float) total);
							sel++;
						} while (sel < items.count_b);
					}
				}
			}
			p++;
			i--;
		} while (i);
		d2_SetForm(win, 2);
		io_AppendText((char*) ((int) &str_dollar_C));
		t = io_AppendText((char*) (0x1141), (int) (total * 0.1), (int) (total * 0.5), (int) (total * dbl_0_8));
		sel = d2_GetWindowListItem(win, 2, t);
		r = d2_GetWindowListItem(win, 2, t + 1);
		n = d2_GetWindowListItem(win, 2, t + 2);
		clicked = 0;
		p = (int*) (dialogState + 0x80);
		i = 0x10;
		do {
			if (*p != -1) {
				clicked += 1;
			}
			p++;
			i--;
		} while (i);
		t4 = d2_GetWindowListItem(win, 2, t + 3);
		if (!clicked) {
			d2_SetSlotVisibility(t4, 0);
		}
		t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		while (t) {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
				answer = 0;
			}
			if (d2_DialogButtonAction != -1) {
				clicked = d2_CurrentElementId;
				if (clicked == t4) {
					d2_DialogCloseRequested = 1;
					answer = 1;
				}
				else if (clicked == sel || clicked == r || clicked == n) {
					count = 0;
					if (clicked == sel) {
						count = 10;
					}
					else if (clicked == r) {
						count = 0x32;
					}
					else if (clicked == n) {
						count = 0x5a;
					}
					if ((gm_RandomMod(0x5a) & 0xffff) + 10 <= count) {
						rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
						io_FormatTextBuffer(text, 0x1142);
						d2_ShowMessageBox(text, 0);
						d2_DialogCloseRequested = 1;
						answer = 0;
						cut_CombatResolved = 1;
						cut_PlunderedAmount = cut_PlunderBuildingCarts(
							(int*) cut_ActiveBattleContext,
							(char*) rec,
							(int*) cut_CombatDefenderEntity,
							(int) cut_CombatAttackerEntity,
							(float) count * 0.01
						);
					}
					else {
						io_FormatTextBuffer(str, 0x1143);
						d2_ShowMessageBox(str, 0);
						d2_DialogCloseRequested = 1;
						answer = 1;
					}
				}
			}
			t = main_RunFrameLoop((void*) cut_RunCombatStartDialog, 0x7d6c6);
		}
	}
	else if (
		(*(unsigned char*) (dialogState + 0x7c) & 1) && *((char*) cut_CombatAttackerEntity + 2) != 6 &&
		!cut_CombatResolved
	) {

		clicked = 0;
		p = (int*) (dialogState + 0x80);
		i = 0x10;
		do {
			if (*p != -1) {
				clicked += 1;
			}
			p++;
			i--;
		} while (i);
		if (!clicked || (gm_RandomMod(5) & 0xffff) > *(int*) (dialogState + 0x110)) {
			count = 0;
			t = gm_RandomMod(4) & 0xffff;
			if (t == 0) {
				count = 10;
			}
			else if (t == 1) {
				count = 0x5a;
			}
			else if (t >= 2) {
				count = 0x32;
			}
			if ((gm_RandomMod(0x5a) & 0xffff) + 10 <= count) {
				rec = (int) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (dialogState + 0x10c));
				answer = 0;
				cut_CombatResolved = 1;
				cut_PlunderedAmount = cut_PlunderBuildingCarts(
					(int*) cut_ActiveBattleContext,
					(char*) rec,
					(int*) cut_CombatDefenderEntity,
					(int) cut_CombatAttackerEntity,
					(float) count * 0.01
				);
			}
			else {
				cut_PlunderedAmount = -1;
				answer = 1;
			}
		}
	}

	if (win != -1) {
		d2_DestroyForm(win);
	}
	return answer;
}
