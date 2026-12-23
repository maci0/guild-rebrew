#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
#include <string.h>

/* SIZE 0x21c */
typedef struct House {
	char pad0[2];
	char kind;
	char pad3;
	int f4;
	char pad8[0x4c];
	int f54;
	char pad58[0x1c4];
} House;

/* SIZE 0x2f4 */

/* SIZE 0x80 */
typedef struct Chat {
	int names[8];
	char text[0x60];
} Chat;

extern unsigned char d2_ChatFilterChannelFlags[8];
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
extern char str_empty[];
extern char lb_QuickChatBuffer[];

int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/d2_gui.h"
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementFont(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int main_RunFrameLoop(void*, int);
char* d2_GetControlValue(int);
void cm_RequestSendChat(Chat*);
void d2_DestroyForm(int);

/* ADDRESS: GOLD 0x0052fe40 */
/* ADDRESS: GOLDDE 0x0052fe10 */
/* ADDRESS: GOLDDETL 0x0051e1d0 */
void d2_RunChatConsole(void)
{
	int ids[8];
	Chat chat;
	int dlg;
	int win;
	int edit;
	int n;
	int i;

	ids[0] = -1;
	ids[1] = -1;
	ids[2] = -1;
	ids[3] = -1;
	ids[4] = -1;
	ids[5] = -1;
	ids[6] = -1;
	ids[7] = -1;
	d2_QuickChatLastTick = 0;
	dlg = d2_LoadForm(0, 0, "misc\\chatconsole");
	d2_CenterForm(dlg, 3);
	d2_SetForm(dlg, 3);
	n = 0;
	for (i = 0; i < 768; i++) {
		if (((House*) gm_EntitySlotTable)[i].kind == 7) {
			ids[n] =
				d2_AddElementToWindow(n * 0x30 + 0x64, 4, ((House*) gm_EntitySlotTable)[i].f54, d2_CurrentWindowId);
			((D2_GUI_CONTROL*) d2_Controls)[ids[n]].value_058 = 1;
			((D2_GUI_CONTROL*) d2_Controls)[ids[n]].associated_object = &((House*) gm_EntitySlotTable)[i];
			d2_SetElementValue(ids[n], d2_ChatFilterChannelFlags[n]);
			n++;
		}
	}
	win = d2_AddWindowTextButton(0, 0, 0xc5, (int) txt_TextEntries[7362], d2_CurrentWindowId);
	d2_SetElementFont(win, 0x54);
	d2_SetForm(dlg, 2);
	edit = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1cc3), str_empty));
	d2_SetBildArgument(edit, 0x60);
	while (main_RunFrameLoop(d2_RunChatConsole, 0x657c7)) {
		d2_SetForm(dlg, 1);
		io_AppendText((char*) ((int) "$C"));
		io_AppendText((char*) ((int) lb_QuickChatBuffer));
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		d2_SelectControl(edit);
		if ((d2_DialogButtonAction != -1 || io_LastKeyScancode == 0x1c) &&
			(d2_CurrentElementId == win || io_LastKeyScancode == 0x1c)) {
			for (i = 0; i < 8; i++) {
				if (ids[i] != -1 && d2_GetControlValue(ids[i]) != 0) {
					chat.names[i] = ((House*) ((D2_GUI_CONTROL*) d2_Controls)[ids[i]].associated_object)->f4;
				}
			}
			sprintf(chat.text, "$%iFF ", ((House*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f54 - 0x59a);
			strcat(chat.text, d2_GetControlValue(edit));
			strcat(chat.text, "$A");
			d2_SetElementValue(edit, str_empty);
			cm_RequestSendChat(&chat);
			d2_DialogCloseRequested = 1;
		}
	}
	for (i = 0; i < 8; i++) {
		if (ids[i] != -1) {
			d2_ChatFilterChannelFlags[i] = (unsigned char) d2_GetControlValue(ids[i]);
		}
	}
	d2_DestroyForm(dlg);
	io_LastKeyScancode = 0;
}
