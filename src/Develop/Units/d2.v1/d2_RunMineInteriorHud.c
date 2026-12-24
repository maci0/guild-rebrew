extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

void d2_ClearStatusTextSlots(void);
int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_RunProductionTradeDialog(int);

/* ADDRESS: GOLDDETL 0x00581a00 */
/* ADDRESS: GOLDDE 0x005938c0 */
void d2_RunMineInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunMineInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("contact_SUCHEN_ERZ", (int) txt_TextEntries[8132], 0x16);
			y = RegisterStatusText("contact_ABBAUEN", (int) txt_TextEntries[8122], 0xa);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_ShowProductionDialog((char*) a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunProductionTradeDialog(a);
			}
		}
	}
}
