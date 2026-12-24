typedef struct {
	char pad0[0xd];
	unsigned char xd;
	char pade[0x1ba];
	int x1c8;
	char pad1cc[0x50];
} Player;
/* SIZE 0x21c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLDDETL 0x0058e760 */
/* ADDRESS: GOLDDE 0x005a07d0 */
void d2_RunRathausCouncilMenu(int building)
{
	int a;
	int b;
	int c;
	int d;
	int e;

	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunRathausCouncilMenu, 0x67fff) != 0) {
		do {
			if (d2_IsTutorialActionAllowed(0x1000) == 1) {
				a = RegisterStatusText("ob_GESETZBUCH_STEUERN", (int) txt_TextEntries[5108], 0xc);
				b = RegisterStatusText("ob_GESETZBUCH_STRAFRECHT", (int) txt_TextEntries[5109], 0xc);
				c = RegisterStatusText("ob_GESETZBUCH_VERFASSUNG", (int) txt_TextEntries[5107], 0xc);
			}
			else {
				c = 0;
				b = 0;
				a = 0;
			}
			if (d2_IsTutorialActionAllowed(0x8000) == 1) {
				e = RegisterStatusText("contact_BEWERBEN", (int) txt_TextEntries[8136], 0x16);
			}
			else {
				e = 0;
			}
			if ((((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot].x1c8 & 0x4000) &&
				((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot].xd == 1 && d2_IsTutorialActionAllowed(0x2000) == 1) {
				d = RegisterStatusText("contact_BUERGERRECHT", (int) txt_TextEntries[8138], 0x16);
			}
			else {
				d = 0;
			}
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == a) {
					d2_RunGesetzbuchDialog(0x112);
				}
				else if (sv_ClickedObjekt == b) {
					d2_RunGesetzbuchDialog(0x111);
				}
				else if (sv_ClickedObjekt == c) {
					d2_RunGesetzbuchDialog(0x113);
				}
				else if (sv_ClickedObjekt == d) {
					d2_RunBuergerrechtDialog((char*) building);
				}
				else if (sv_ClickedObjekt == e) {
					d2_ShowOfficeApplicationDialog();
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunRathausCouncilMenu, 0x67fff) != 0);
	}
}
