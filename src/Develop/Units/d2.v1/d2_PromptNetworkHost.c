#include <windows.h>
#include <string.h>

extern char io_GameIniPath[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_Menu_CHOOSENETWORK_IP[];
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_GetWindowListItem(int, int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(int (__cdecl*)(void), int);
char* __cdecl d2_GetControlValue(int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x00520fc0 */
int __cdecl d2_PromptNetworkHost(void)
{
	int ok;
	char buf[0x104];
	int result;
	int h;
	int e;

	result = 0;
	GetPrivateProfileStringA("Network", "Host", "127.0.0.1", buf, 0x104, io_GameIniPath);
	h = d2_LoadForm(0, 0, str_Menu_CHOOSENETWORK_IP);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x1cae));
	d2_SetForm(h, 0);
	e = d2_GetWindowListItem(h, 0, 0);
	d2_SetElementValue(e, buf);
	d2_SetForm(h, 1);
	ok = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x1cb0)));
	while (main_RunFrameLoop(d2_PromptNetworkHost, 0x24087) != 0) {
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if ((d2_DialogButtonAction != -1 || io_LastKeyScancode == 0x1c) && (d2_CurrentElementId == ok || io_LastKeyScancode == 0x1c)) {
			result = 1;
			strcpy(buf, d2_GetControlValue(e));
			strcpy(nt_IniHostName, buf);
			WritePrivateProfileStringA("Network", "Host", buf, io_GameIniPath);
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
	return result;
}
