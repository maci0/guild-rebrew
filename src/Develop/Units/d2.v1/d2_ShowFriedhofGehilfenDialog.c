/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	int* x0;
	int x4;
	unsigned char x8;
	int* xc;
	int x10;
} Req;
/* SIZE 0x14 */

/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

int gv_CanHireGraveyardWorker(int, int*);
void io_FormatTextBuffer(void*, int, ...);
void d2_ShowModalMessageBox(char*, int);
int d2_LoadForm(int, int, int);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
char* cm_GetCommandResult(int);
int sprintf(char*, const char*, ...);
int evt_LoadGfxScript(char*);
void evt_CallScriptFunction(int, int, char*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005730b0 */
/* ADDRESS: GOLDDE 0x00584b70 */
int d2_ShowFriedhofGehilfenDialog(int a1, Req* request)
{
	int cancel;
	int info;
	int ok;
	char line[0x40];
	char buf[0x200];
	int result;
	int status;
	int dlg;
	int id;
	int h;
	char* p;

	result = 0;
	status = gv_CanHireGraveyardWorker(a1, &info);
	if (status != 1) {
		if (status == 0) {
			io_FormatTextBuffer(buf, 0x4135, info, 0x229, a1);
			d2_ShowModalMessageBox(buf, 0);
		}
		return 0;
	}
	dlg = d2_LoadForm(0, 0, (int) "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x4132), 0x4131, 0x229);
	d2_SetForm(dlg, 2);
	id = io_AppendText((char*) (0x4133));
	ok = d2_GetWindowListItem(dlg, 2, id);
	cancel = d2_GetWindowListItem(dlg, 2, id + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (*request->xc == -1) {
					d2_DialogCloseRequested = 1;
				}
				else {
					h = gv_SendAllocGraveyardWorker((char*) a1, *request->x0, request->x8, request->x10, 0x1c);
					while (h != -1 && (status = cm_GetCommandStatus(h)) == 0) {
						main_RunFrameLoop((void*) status, 0x20007);
					}
					p = cm_GetCommandResult(h);
					if (p != 0) {
						sprintf(line, "sp_%u", *(int*) (p + 4));
						id = evt_LoadGfxScript("LOCATIONS\\FRIEDHOF\\Gehilfen_erschaffen_FRIEDHOF.esc");
						evt_CallScriptFunction(id, 1, line);
					}
					result = 1;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowFriedhofGehilfenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
