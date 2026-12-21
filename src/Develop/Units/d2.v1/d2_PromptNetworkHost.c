/* clang-format off */
#include <windows.h>
#include <string.h>
/* clang-format on */

extern char io_GameIniPath[];
/* clang-format off */
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_Menu_CHOOSENETWORK_IP[];
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(int (*)(void), int);
char* d2_GetControlValue(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00520fc0 */
/* ADDRESS: GOLDDE 0x00532c30 */
int d2_PromptNetworkHost(void)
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
		if ((d2_DialogButtonAction != -1 || io_LastKeyScancode == 0x1c) &&
			(d2_CurrentElementId == ok || io_LastKeyScancode == 0x1c)) {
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
