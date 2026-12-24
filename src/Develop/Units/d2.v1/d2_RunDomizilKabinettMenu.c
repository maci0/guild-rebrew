extern int d2_SelectedEntityUiFlags;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int sv_ClickedObjekt;

int main_RunFrameLoop(void (*)(int, char*), int);
int RegisterStatusText(char*, int, int);
void d2_RunDomizilKabinettDialog(int, char*);
void d2_RunBeweiseFaelschenDialog(int);

/* ADDRESS: GOLDDETL 0x00570bc0 */
/* ADDRESS: GOLDDE 0x00582600 */
void d2_RunDomizilKabinettMenu(int entityId, char* msg)
{
	int k1;
	int k2;
	int k3;
	int k4;

	k1 = 0;
	k2 = 0;
	k3 = 0;
	k4 = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunDomizilKabinettMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x400) {
			k1 = RegisterStatusText("contact_VERGIFTEN", (int) txt_TextEntries[16378], 0x16);
			k2 = RegisterStatusText("contact_SPIONE_AUSSCHALTEN", (int) txt_TextEntries[16411], 0x16);
			k3 = RegisterStatusText("contact_SCHLEICHENDE_LAEHMUNG", (int) txt_TextEntries[16426], 0x16);
			k4 = RegisterStatusText("contact_BEWEISE_FAELSCHEN", (int) txt_TextEntries[16395], 0x16);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0) {
			if (*(int*) (msg + 0x1c) != 0) {
				d2_RunDomizilKabinettDialog(entityId, msg);
			}
			else if (sv_ClickedObjekt == k1) {
				d2_RunSpyCabinetDialog(entityId);
			}
			else if (sv_ClickedObjekt == k2) {
				d2_ShowCabinetSpyDialog((char*) entityId);
			}
			else if (sv_ClickedObjekt == k3) {
				d2_RunSchleichendeLaehmungDialog(entityId);
			}
			else if (sv_ClickedObjekt == k4) {
				d2_RunBeweiseFaelschenDialog(entityId);
			}
		}
	}
}
