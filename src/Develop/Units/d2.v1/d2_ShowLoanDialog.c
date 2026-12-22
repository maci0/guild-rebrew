/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern char* d2_CurrentWindow;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
/* clang-format on */
extern int g_14ab658;
extern int g_14ab65c;
extern int d2_RadioGroupItems[1];

struct loan_offer {
	int image;
	int text;
	char* line;
};

int d2_CreateRadioGroup(int, ...);
int d2_CreateChildWindow(int, int, int, int, int, int);
void d2_CloseWindow(int);
int d2_AddElementToWindow(int, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetFormVisibility(int, int);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
int main_RunFrameLoop(void*, int);

/* Inferred name and source home; the native registry selects this callback. */
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5891a0: addresses read from its body */
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#define ADDR_10162EC ((int) d2_Windows + 0x3ac)
#define ADDR_10162F0 ((int) d2_Windows + 0x3b0)
#define ADDR_10162F4 ((int) d2_Windows + 0x3b4)
#define ADDR_10161CC ((int) d2_Windows + 0x28c)
#define ADDR_1015F58 ((int) d2_Windows + 0x18)
#else
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#define ADDR_10162EC ((int) d2_Windows + 0x3ac)
#define ADDR_10162F0 ((int) d2_Windows + 0x3b0)
#define ADDR_10162F4 ((int) d2_Windows + 0x3b4)
#define ADDR_10161CC ((int) d2_Windows + 0x28c)
#define ADDR_1015F58 ((int) d2_Windows + 0x18)
#endif
/* ADDRESS: GOLDTL 0x005a4490 */
/* ADDRESS: GOLD 0x0059b2b0 */
/* ADDRESS: GOLDDE 0x0059b160 */
/* ADDRESS: GOLDDETL 0x005891a0 */
void d2_ShowLoanDialog(char* p)
{
	struct loan_offer rows[9];
	char* lines[9];
	int sel[4];
	int w;
	int h;
	int i;
	int count;
	int n;
	int prev;
	int first;
	int second;
	int refresh;
	int dialog;
	int slot;
	int arg;
	int blocked;
	char* line;

	slot = -1;
	first = -1;
	second = -1;
	count = 0;
	refresh = 1;
	prev = -1;
	for (i = 0; i < 9; i++) {
		rows[i].image = -1;
		rows[i].text = -1;
		rows[i].line = 0;
	}
	dialog = d2_LoadForm(0, 0, "locations\\geldleihe\\geldleihe_kreditaufnehmen");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	arg = d2_CurrentWindowId * 0x3cc;
	*(int*) (arg + ADDR_10162E8) = 0x18;
	*(int*) (arg + ADDR_10162EC) = 0x18;
	*(int*) (arg + ADDR_10162F0) = 0x18;
	*(int*) (arg + ADDR_10162F4) = 0x18;
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (0x18c9), *(unsigned short*) (gm_TownRegionTable + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(d2_ShowLoanDialog, 0x677c7) != 0) {
		if (refresh) {
			for (i = 0; i < 9; i++) {
				if (rows[i].image != -1) {
					d2_CloseWindow(rows[i].image);
					d2_DestroyElement(rows[i].text);
					rows[i].image = -1;
					rows[i].text = -1;
					rows[i].line = 0;
				}
			}
			n = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, lines);
			count = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, p, lines);
			d2_SetForm(dialog, 4);
			io_AppendText(str_dollar_C);
			if (count >= 9) {
				io_AppendText((char*) (0x18cb));
				blocked = 1;
			}
			else if (count >= 3) {
				io_AppendText((char*) (0x18cc));
				blocked = 1;
			}
			else {
				if (count == 0) {
					io_AppendText((char*) (0x18cd), *(unsigned short*) (p + 0x27), p);
				}
				else {
					io_AppendText((char*) (0x18ca), *(unsigned short*) (p + 0x27), p, count, n);
				}
				blocked = 0;
			}
			d2_SetForm(dialog, 3);
			io_AppendText(str_dollar_C);
			if (blocked == 0) {
				d2_CreateButtonRow(d2_CurrentWindowId, 0, sel, 2, g_14ab658, g_14ab65c);
				first = sel[0];
				second = sel[1];
			}
			else {
				d2_CreateButtonRow(d2_CurrentWindowId, 0, sel, 1, g_14ab65c);
				first = -1;
				second = sel[0];
			}
			h = *(short*) (d2_FileObjTable + 0x269da);
			w = *(short*) (d2_FileObjTable + 0x269d8);
			for (i = 0; i < count; i++) {
				d2_SetForm(dialog, 2);
				rows[i].text = d2_AddElementToWindow(
					(*(int*) (d2_CurrentWindow + 0xc) - w) >> 1,
					i * (h + 8),
					0x75a,
					d2_CurrentWindowId
				);
				rows[i].image = d2_CreateChildWindow(
					(*(int*) (d2_CurrentWindow + 0xc) - w) >> 1,
					i * (h + 8),
					w,
					h,
					0x10,
					d2_CurrentWindowId
				);
				line = lines[i];
				rows[i].line = line;
				*(int*) (rows[i].image * 0x3cc + ADDR_10161CC) = 0x56;
				*(int*) (rows[i].image * 0x3cc + ADDR_1015F58) = 0x10;
				io_AppendText(
					(char*) (0x18d6),
					*(unsigned int*) (line + 0xb4),
					*(unsigned int*) (line + 0xc0),
					line + 0xc4
				);
			}
			refresh = 0;
			if (prev != -1) {
				d2_ClearRadioGroup(prev);
				prev = -1;
			}
			switch (count) {
			case 1:
				prev = d2_CreateRadioGroup(1, rows[0].text);
				break;
			case 2:
				prev = d2_CreateRadioGroup(2, rows[0].text, rows[1].text);
				break;
			case 3:
				prev = d2_CreateRadioGroup(3, rows[0].text, rows[1].text, rows[2].text);
				break;
			}
			slot = prev;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (second != -1) {
			if (count > 0 && *(int*) (slot * 0x8c + (int) d2_RadioGroupItems) != -1) {
				d2_SetElementEnabled(second, 1);
			}
			else {
				d2_SetElementEnabled(second, 0);
			}
		}
		if (d2_DialogButtonAction != -1 && d2_DialogButtonAction == 2) {
			if (d2_CurrentElementId == first && first != -1) {
				d2_SetFormVisibility(dialog, 0);
				d2_ChooseNewLoan(p);
				d2_SetFormVisibility(dialog, 1);
				refresh = 1;
			}
			else if (d2_CurrentElementId == second && second != -1) {
				d2_SetFormVisibility(dialog, 0);
				d2_AcceptLoanOffer(p, rows[*(int*) (slot * 0x8c + (int) d2_RadioGroupItems)].line);
				refresh = 1;
				d2_SetFormVisibility(dialog, 1);
			}
		}
	}
	d2_DestroyForm(dialog);
	if (slot != -1) {
		d2_ClearRadioGroup(slot);
	}
	return d3_EndCameraAndUiMode();
}
