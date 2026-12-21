#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_Locations_Friedhof_RentAGrave2[];
#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);

/* ADDRESS: GOLDDETL 0x005720d0 */
/* ADDRESS: GOLDDE 0x00583b70 */
int d2_CreateRentAGraveDialog(int* dialogState, int locationText)
{
	if (dialogState[7] == 0) {
		return 0;
	}
	dialogState[0] = d2_LoadForm(0, 0, str_Locations_Friedhof_RentAGrave2);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialogState[0]);
	d2_SetForm(dialogState[0], 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialogState[0], 1);
	dialogState[1] = d2_CurrentWindowId;
	io_AppendText(str_CZ_s, locationText);
	d2_SetForm(dialogState[0], 2);
	dialogState[2] = d2_CurrentWindowId;
	d2_SetForm(dialogState[0], 3);
	dialogState[4] = d2_CurrentWindowId;
	d2_SetForm(dialogState[0], 5);
	dialogState[5] = d2_CurrentWindowId;
	d2_SetForm(dialogState[0], 4);
	dialogState[6] = d2_CurrentWindowId;
	io_AppendText(str_dollar_C);
	d2_RenderCandidateStatCards(dialogState);
	return 1;
}
