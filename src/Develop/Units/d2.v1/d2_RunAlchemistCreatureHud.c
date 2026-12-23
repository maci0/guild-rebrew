#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLDDETL 0x005841c0 */
/* ADDRESS: GOLDDE 0x00596080 */
void d2_RunAlchemistCreatureHud(int entity, int mode)
{
	int option;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunAlchemistCreatureHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			RegisterStatusText("ob_FLIEGENGLAS", (int) txt_TextEntries[2918], 0x16);
			RegisterStatusText("ob_TERRARIUM", (int) txt_TextEntries[2926], 0x16);
			option = RegisterStatusText("ob_TEICH", (int) txt_TextEntries[2916], 0x16);
			if (sv_ClickedObjekt == option) {
				d2_RunHandelSuchenDialog(entity, mode);
			}
		}
	}
}
