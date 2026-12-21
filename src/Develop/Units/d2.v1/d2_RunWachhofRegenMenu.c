/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int g_14ad168;
extern char str_ob_ZIELSCHEIBE[];
extern char str_contact_NACHT[];
extern char str_contact_REGENERATION[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_RunWorkerTrainingDialog(unsigned char* obj);

/* ADDRESS: GOLDDETL 0x00594a10 */
/* ADDRESS: GOLDDE 0x005a6a90 */
void d2_RunWachhofRegenMenu(int building)
{
	int x;
	int y;
	int z;

	x = 0;
	y = 0;
	z = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWachhofRegenMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText(str_ob_ZIELSCHEIBE, g_14abc2c, 0xc);
			y = RegisterStatusText(str_contact_NACHT, g_14abc30, 0xc);
			z = RegisterStatusText(str_contact_REGENERATION, g_14ad168, 0x17);
		}
		if ((d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt != 0 &&
			(sv_ClickedObjekt == x || sv_ClickedObjekt == y || sv_ClickedObjekt == z)) {
			d2_RunWorkerTrainingDialog(building);
		}
	}
}
