

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_Gesetze_Antrag_Fehler[];
extern char str_CEingabefehler_Quick_and_Dirty[];
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

void __cdecl d2_ShowApplicationError(char* text)
{
	int h;

	h = d2_LoadForm(0, 0, str_Gesetze_Antrag_Fehler);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	if (text != 0) {
		io_AppendText(text);
	}
	else {
		io_AppendText(str_CEingabefehler_Quick_and_Dirty);
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowApplicationError, 0x677c7) != 0);
	d2_DestroyForm(h);
}
