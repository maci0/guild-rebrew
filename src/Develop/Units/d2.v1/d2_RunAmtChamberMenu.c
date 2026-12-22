/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char g_14a9de8[];
extern char* d2_CurrentWindow;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* txt_TextEntries[];
/* clang-format on */
extern char s_6ac994[];
#if defined(REBREW_GOLD)
#define CHAMBER_FORM "special\\amt1"
#define CHAMBER_TITLES ((int*) ((char*) txt_TextEntries + 0x4ac8))
#else
#define CHAMBER_FORM s_6ac994
#define CHAMBER_TITLES ((int*) g_14a9de8)
#endif

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int, int, int, int);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_SetOverlayAnimation(int, int);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005cde50 */
/* ADDRESS: GOLDDETL 0x005af8e0 */
/* ADDRESS: GOLDDE 0x005c1b40 */
void d2_RunAmtChamberMenu(void* cb, int textId, int enableFirst)
{
	int btn[14];
	int dlg;
	int i;
	int sel;
	int id;

	btn[7] = 8;
	btn[8] = 6;
	btn[9] = 4;
	btn[10] = 5;
	btn[11] = 1;
	btn[12] = 2;
	btn[13] = 3;
	dlg = d2_LoadForm(0, 0, CHAMBER_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 2);
	if (textId) {
		io_AppendText((char*) (textId));
	}
	else {
		io_AppendText((char*) (0xa2));
	}
	d2_SetForm(dlg, 1);
	btn[0] = d2_AddElementToWindow(0x10f, 0x25, 0x599, d2_CurrentWindowId);
	btn[1] = d2_AddElementToWindow(0x10f, 0x93, 0x58d, d2_CurrentWindowId);
	btn[2] = d2_AddElementToWindow(0x69, 0xab, 0x590, d2_CurrentWindowId);
	btn[3] = d2_AddElementToWindow(0x1b5, 0xab, 0x58c, d2_CurrentWindowId);
	btn[4] = d2_AddElementToWindow(0x45, 0x125, 0x58a, d2_CurrentWindowId);
	btn[5] = d2_AddElementToWindow(0x10f, 0x125, 0x58f, d2_CurrentWindowId);
	btn[6] = d2_AddElementToWindow(0x1d9, 0x125, 0x58b, d2_CurrentWindowId);
	for (i = 0; i < 7; i++) {
		if (i != 0 || enableFirst != 0) {
			id = btn[i];
#if defined(REBREW_GOLD)
			d2_Controls[id].f4c = 1;
			d2_Controls[id].flags = 3;
#else
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].value_05c)) = 1;
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)) = 3;
#endif
		}
		id = btn[i];
#if defined(REBREW_GOLD)
		d2_Controls[id].font = 0x55;
		d2_ShowCenteredText(
			CHAMBER_TITLES[btn[i + 7]],
			d2_Controls[id].x - *(short*) (d2_CurrentWindow + 4) + 0x20,
			d2_Controls[id].y - *(short*) (d2_CurrentWindow + 6) - 0x19,
			200,
			0x55
		);
#else
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].font)) = 0x55;
		d2_ShowCenteredText(
			*(int*) ((int) &g_14a9de8 + btn[i + 7] * 4),
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].x)) - *(int*) (d2_CurrentWindow + 4) + 0x20,
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].y)) - *(int*) (d2_CurrentWindow + 8) - 0x19,
			200,
			0x55
		);
#endif
	}
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < 7; i++) {
				if (btn[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (cb != 0 && sel > -1 && sel < 7) {
				d2_SetFormVisibility(dlg, 0);
				((void (*)(int)) cb)(btn[sel + 7]);
				d2_SetFormVisibility(dlg, 1);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunAmtChamberMenu, 0x657c7) != 0);
	d2_DestroyForm(dlg);
}
