/* clang-format off */
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_Z_s_2[];
extern char str_ia_s_N[];
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern int d2_CompletedTutorialFlags[5];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	char pad2c[0x48 - 0x2c];
	int value_058;
	char pad4c[0x1c0 - 0x4c];
	int flags_1d0;
	char pad1c4[0x2ec - 0x1c4];
} D2_CONTROL_TL;
#define d2_Controls ((char*) d2_Controls)
#endif
char* d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(char*);
void d2_DestroyForm(char*);
int d2_GetWindowListItem(char*, int, char*);
void d2_SetElementEnabled(int, int);
void d2_SetForm(char*, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(char*, int);
typedef struct {
	int i[0x2f4 / 4];
} Row_5845e0;

/* ADDRESS: GOLDTL 0x005845e0 */
/* ADDRESS: GOLDDETL 0x0056a350 */
/* ADDRESS: GOLDDE 0x0057bce0 */
int d2_ChooseTutorial(void)
{
	char* menu;
	char* item;
	int ids[5];
	int i;
	int k;
	int n;
	int index;
	int result;
	int result2;
	int flag;

	i = 0;
	flag = 0;
	menu = d2_LoadForm(0, 0, "tutorial\\CHOOSE_tutorial");
	d2_CenterDialogWindows(menu);
	d2_SetForm(menu, 1);
	io_AppendText((char*) &str_Z_s_2, 0x3f1a);
	d2_SetForm(menu, 2);
	for (; i < 5; i++) {
		item = io_AppendText((char*) &str_ia_s_N, 0x3f1b + i);
		item = d2_GetWindowListItem(menu, 2, item);
		ids[i] = (int) item;
		index = (int) item;
		(*&((D2_CONTROL_TL*) d2_Controls)[index].value_058) = 1;
		(*&((D2_CONTROL_TL*) d2_Controls)[index].value_038) = d2_CompletedTutorialFlags[i];
		(*&((D2_CONTROL_TL*) d2_Controls)[index].flags_1d0) &= -3;
	}
	item = io_AppendText((char*) &str_ia_s_N, 0x3f20);
	result = d2_GetWindowListItem(menu, 2, item);
	item = io_AppendText((char*) &str_ia_s_N, 0x3f21);
	result2 = d2_GetWindowListItem(menu, 2, item);
	d2_SetForm(menu, 2);

	if (main_RunFrameLoop((char*) d2_ChooseTutorial, 0x86) != 0) {
		do {
			n = k = 0;
			for (; k < 5; k++) {
				index = ids[k];
#if defined(REBREW_GOLD)
				index *= 0x2ec;
#else
				index = index * 0x40 - index;
				index = index * 0xc;
#endif
				if (*&((D2_CONTROL_TL*) (d2_Controls + index))->value_038 != 0) {
					d2_SetElementEnabled((char*) result, 1);
					break;
				}
				n++;
			}
			if (n == 5) {
				d2_SetElementEnabled((char*) result, 0);
			}
			if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1 || d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == result2) {
					d2_DialogCloseRequested = 1;
				}
				else if (d2_CurrentElementId == result) {
					d2_DialogCloseRequested = 1;
					n = 0;
					for (k = 0; k < 5; k++) {
						index = ids[k];
#if defined(REBREW_GOLD)
						index *= 0x2ec;
#else
						index = index * 0x40 - index;
						index = index * 0xc;
#endif
						if (*&((D2_CONTROL_TL*) (d2_Controls + index))->value_038 != 0) {
							n++;
							d2_CompletedTutorialFlags[k] = 1;
						}
						else {
							d2_CompletedTutorialFlags[k] = 0;
						}
					}
					if (n != 0) {
						flag = 1;
					}
				}
			}
		} while (main_RunFrameLoop((char*) d2_ChooseTutorial, 0x86) != 0);
	}
	d2_DestroyForm(menu);
	return flag;
}
