#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* txt_TextEntries[];
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/client_types.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#else
extern Win_1015f40 d2_Windows[0x60];
#endif

struct loan_offer {
	int image;
	int text;
	char* line;
};

int d2_CreateRadioGroup(int, ...);
int d2_CreateChildWindow(D2_COORD, D2_COORD, D2_COORD, D2_COORD, int, int);
void d2_CloseWindow(int);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_SetFormVisibility(int, int);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
int main_RunFrameLoop(void*, int);

extern List8c_102cbc8 d2_RadioGroupItems[];

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[0x10];
	short style;
	char pad12[0x27c - 0x12];
	short font;
	char pad27e[0x398 - 0x27e];
	int margin[4];
	char pad3a8[0x3c4 - 0x3a8];
} LOAN_WIN;
#define CURRENT_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#else
typedef struct {
	char pad0[0x18];
	int style;
	char pad1c[0x28c - 0x1c];
	int font;
	char pad290[0x3a8 - 0x290];
	int margin[4];
	char pad3b8[0x3cc - 0x3b8];
} LOAN_WIN;
#define CURRENT_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#endif

/* Inferred name and source home; the native registry selects this callback. */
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
	int k;
	int n;
	int count;
	int prev;
	int first;
	int refresh;
	int second;
	int dialog;
	int blocked;

	first = -1;
	second = -1;
	count = 0;
	refresh = 1;
	prev = -1;
	for (k = 0; k < 9; k++) {
		rows[k].image = -1;
		rows[k].text = -1;
		rows[k].line = 0;
	}
	dialog = d2_LoadForm(0, 0, "locations\\geldleihe\\geldleihe_kreditaufnehmen");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[0] = 0x18;
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[1] = 0x18;
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[2] = 0x18;
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[3] = 0x18;
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (0x18c9), *(unsigned short*) (gm_TownRegionTable + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(d2_ShowLoanDialog, 0x677c7) != 0) {
		if (refresh) {
			for (k = 0; k < 9; k++) {
				if (rows[k].image != -1) {
					d2_CloseWindow(rows[k].image);
					d2_DestroyElement(rows[k].text);
					rows[k].image = -1;
					rows[k].text = -1;
					rows[k].line = 0;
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
			else if (count == 0) {
				io_AppendText((char*) (0x18cd), *(unsigned short*) (p + 0x27), p);
				blocked = 0;
			}
			else {
				io_AppendText((char*) (0x18ca), *(unsigned short*) (p + 0x27), p, count, n);
				blocked = 0;
			}
			d2_SetForm(dialog, 3);
			io_AppendText(str_dollar_C);
			if (blocked == 0) {
				d2_CreateButtonRow(
					d2_CurrentWindowId,
					0,
					sel,
					2,
					(int) txt_TextEntries[6350],
					(int) txt_TextEntries[6351]
				);
				first = sel[0];
				second = sel[1];
			}
			else {
				d2_CreateButtonRow(d2_CurrentWindowId, 0, sel, 1, (int) txt_TextEntries[6351]);
				first = -1;
				second = sel[0];
			}
			h = *(short*) (d2_FileObjTable + 0x269da);
			w = *(short*) (d2_FileObjTable + 0x269d8);
			for (i = 0; i < count; i++) {
				d2_SetForm(dialog, 2);
				rows[i].text =
					d2_AddElementToWindow((CURRENT_WINDOW_WIDTH - w) >> 1, i * (h + 8), 0x75a, d2_CurrentWindowId);
				rows[i].image =
					d2_CreateChildWindow((CURRENT_WINDOW_WIDTH - w) >> 1, i * (h + 8), w, h, 0x10, d2_CurrentWindowId);
				rows[i].line = lines[i];
				((LOAN_WIN*) d2_Windows)[rows[i].image].font = 0x56;
				((LOAN_WIN*) d2_Windows)[rows[i].image].style = 0x10;
				io_AppendText(
					(char*) (0x18d6),
					*(int*) (rows[i].line + 0xb4),
					*(int*) (rows[i].line + 0xc0),
					rows[i].line + 0xc4
				);
			}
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
			refresh = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (second != -1) {
			if (count > 0) {
				if (d2_RadioGroupItems[prev].n != -1) {
					d2_SetElementEnabled(second, 1);
				}
				else {
					d2_SetElementEnabled(second, 0);
				}
			}
			else {
				d2_SetElementEnabled(second, 0);
			}
		}
		/* NOLINTNEXTLINE(misc-redundant-expression): the redundant test reproduces the native code */
		if (d2_DialogButtonAction != -1 && d2_DialogButtonAction == D2_ACTION_CONFIRM) {
			if (d2_CurrentElementId == first && first != -1) {
				d2_SetFormVisibility(dialog, 0);
				d2_ChooseNewLoan(p);
				d2_SetFormVisibility(dialog, 1);
				refresh = 1;
			}
			else if (d2_CurrentElementId == second && second != -1) {
				d2_SetFormVisibility(dialog, 0);
				d2_AcceptLoanOffer(p, rows[d2_RadioGroupItems[prev].n].line);
				refresh = 1;
				d2_SetFormVisibility(dialog, refresh);
			}
		}
	}
	d2_DestroyForm(dialog);
	if (prev != -1) {
		d2_ClearRadioGroup(prev);
	}
	return d3_EndCameraAndUiMode();
}
