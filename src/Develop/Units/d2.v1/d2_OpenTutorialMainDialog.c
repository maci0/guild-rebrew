/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int* d2_TutorialState;
extern char str_tutorial_main[];
extern char str_Z_s_2[];

void d2_CreateActionPopupSlot(int, int, int, char*, int);
void d2_CenterForm(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);

/* ADDRESS: GOLDDETL 0x00565d70 */
/* ADDRESS: GOLDDE 0x00577740 */
int d2_OpenTutorialMainDialog(void)
{
	int o;
	int v;

	o = d2_TutorialState[7];
	if (o == 0) {
		return -4;
	}
	if (*(int*) (o + 0x74) != 0) {
		return -4;
	}
	d2_CreateActionPopupSlot(o, 0, 0, str_tutorial_main, 0x5ec);
	v = *(int*) (d2_TutorialState[7] + 0x74);
	if (v == 0) {
		return -1;
	}
	d2_CenterForm(*(int*) (v + 8), 3);
	d2_CenterDialogWindows(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8));
	d2_SetForm(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8), 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8), 3);
	d2_TutorialState[8] =
		d2_GetWindowListItem(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8), 3, io_AppendText(str_Z_s_2, 0x7d));
	return 0;
}
