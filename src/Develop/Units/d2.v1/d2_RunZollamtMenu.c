extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
char* gm_QueryEntities(int, int, int, int, int);
void d2_ShowPersonalbuch(char*, char*);
void d2_SelectPatrolTarget(char*);
void d2_OpenMeisterbriefDialog(char*);

/* ADDRESS: GOLDDETL 0x00594720 */
/* ADDRESS: GOLDDE 0x005a67a0 */
void d2_RunZollamtMenu(char* building)
{
	int a;
	int b;
	int c;
	int d;
	int e;

	a = 0;
	b = 0;
	e = 0;
	c = 0;
	d = 0;
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunZollamtMenu, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("contact_PATROL", (int) txt_TextEntries[6759], 0x16);
				b = RegisterStatusText("ob_WACHPLAN", (int) txt_TextEntries[6766], 0x16);
				c = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
				d = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
				if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x147) != 0) {
					e = RegisterStatusText("ob_ZOLLKASSE", (int) txt_TextEntries[6769], 0x16);
				}
				else if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x148) != 0) {
					e = RegisterStatusText("ob_ZOLLKASSE_MIT_GEHEIMFACH", (int) txt_TextEntries[6769], 0x16);
				}
			}
			if ((d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == c) {
					d2_ShowPersonalbuch(building, "ob_PERSONALBUCH");
				}
				else if (sv_ClickedObjekt == a) {
					d2_ShowProductionSelection(building);
				}
				else if (sv_ClickedObjekt == b) {
					d2_SelectPatrolTarget(building);
				}
				else if (sv_ClickedObjekt == e) {
					d2_StartZollkasseTargetSelect((int) building);
				}
				else if (sv_ClickedObjekt == d) {
					d2_OpenMeisterbriefDialog(building);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunZollamtMenu, 0x67fff) != 0);
	}
}
