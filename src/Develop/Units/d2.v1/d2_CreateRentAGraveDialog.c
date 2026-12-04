#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_Locations_Friedhof_RentAGrave2[];
#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl io_AppendText(char*, ...);

/* ADDRESS: GOLDDE 0x005720d0 */
int __cdecl d2_CreateRentAGraveDialog(int* s, int a2)
{
	if (s[7] == 0) {
		return 0;
	}
	s[0] = d2_LoadForm(0, 0, str_Locations_Friedhof_RentAGrave2);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(s[0]);
	d2_SetForm(s[0], 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(s[0], 1);
	s[1] = d2_CurrentWindowId;
	io_AppendText(str_CZ_s, a2);
	d2_SetForm(s[0], 2);
	s[2] = d2_CurrentWindowId;
	d2_SetForm(s[0], 3);
	s[4] = d2_CurrentWindowId;
	d2_SetForm(s[0], 5);
	s[5] = d2_CurrentWindowId;
	d2_SetForm(s[0], 4);
	s[6] = d2_CurrentWindowId;
	io_AppendText(str_dollar_C);
	d2_RenderCandidateStatCards(s);
	return 1;
}
