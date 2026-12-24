#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_RunSoeldnerbuchDialog();
void d2_RunEquipmentDialog(int);

/* ADDRESS: GOLDDETL 0x00580460 */
/* ADDRESS: GOLDDE 0x00592320 */
void d2_RunWacheInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWacheInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("ob_SOELDNERBUCH", (int) txt_TextEntries[138], 0xc);
			y = RegisterStatusText("ub_STAENDER_WAFFEN", (int) txt_TextEntries[8062], 0xd);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_RunSoeldnerbuchDialog(a, "ob_SOELDNERBUCH");
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunEquipmentDialog(a);
			}
		}
	}
}
