#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SelectedEntityUiFlags;
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* sv_ClickedObjekt;

char* RegisterStatusText(char* name, char* path, int arg);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_RunDomizilKabinettDialog(int unused, char* p);
void d2_RunKanoneUI(int h);
void d2_RunDomizilKanoneMenu(int dlg, char* msg);

/* ADDRESS: GOLDTL 0x0058ae60 */
/* ADDRESS: GOLDDETL 0x00570b20 */
/* ADDRESS: GOLDDE 0x00582560 */
/* ADDRESS: GOLD 0x00582820 */
void d2_RunDomizilKanoneMenu(int dlg, char* msg)
{
	char* control;

	control = 0;
	d2_ClearStatusTextSlots();
	if (!main_RunFrameLoop((void*) d2_RunDomizilKanoneMenu, 0x67fff)) {
		return;
	}
	do {
		if (d2_SelectedEntityUiFlags & 0x400) {
			control = RegisterStatusText("contact_KANONE", txt_TextEntries[16477], 0x16);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0) {
			if (*(int*) (msg + 0x1c) != 0) {
				d2_RunDomizilKabinettDialog(dlg, msg);
			}
			else if (sv_ClickedObjekt == control) {
				d2_RunKanoneUI(dlg);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunDomizilKanoneMenu, 0x67fff));
}
