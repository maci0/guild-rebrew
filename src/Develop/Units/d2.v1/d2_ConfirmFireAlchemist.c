/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char str_Locations_Domizil_skill[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
/* clang-format on */

char* ahm_GetWorkshopOwner(char*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(int (*)(char*), int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0056c740 */
/* ADDRESS: GOLDDE 0x0057e0e0 */
int d2_ConfirmFireAlchemist(char* a, int* unused)
{
	int result;
	int h;
	int s;
	int b1;
	int b2;
	char* p;

	result = 0;
	if (ahm_GetWorkshopOwner(a) == 0) {
		return 0;
	}
	h = d2_LoadForm(0, 0, str_Locations_Domizil_skill);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x403d), 0x182);
	d2_SetForm(h, 2);
	s = io_AppendText((char*) (0x403e));
	b1 = d2_GetWindowListItem(h, 2, s);
	b2 = d2_GetWindowListItem(h, 2, s + 1);
	d2_DialogButtonAction = -1;
	do {
		p = ahm_GetWorkshopOwner(a);
		if (p == 0) {
			d2_DialogCloseRequested = 1;
			main_RunFrameLoop(d2_ConfirmFireAlchemist, 0x20007);
			d2_DestroyForm(h);
			return 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b1) {
				result = 1;
				he_CancelErforschenActions(a);
				ahm_SendFireCommand(p);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_ConfirmFireAlchemist, 0x677c7) != 0);
	d2_DestroyForm(h);
	return result;
}
