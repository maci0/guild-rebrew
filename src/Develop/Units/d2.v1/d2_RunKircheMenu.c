extern int d2_SelectedEntityUiFlags;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int sv_ClickedObjekt;
extern char io_LastKeyScancode;
extern int gm_AllEntitiesControllable;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
int gm_QueryEntities(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x00591790 */
/* ADDRESS: GOLDDE 0x005a3810 */
void d2_RunKircheMenu(char* e, int msg)
{
	int predigt;
	int weih;
	int beicht;
	int spende;

	beicht = 0;
	spende = 0;
	predigt = 0;
	weih = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunKircheMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			predigt = RegisterStatusText("contact_PREDIGT", (int) txt_TextEntries[6541], 0x16);
			weih = RegisterStatusText("ob_WEIHWASSERBECKEN", (int) txt_TextEntries[6517], 0x16);
		}
		if (*(unsigned short*) (e + 0x27) != gm_LocalPlayerSlot && *(unsigned short*) (e + 0x27) != 0xffff) {
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0xf2) != 0) {
				beicht = RegisterStatusText("ob_KIRCHE_BEICHTSTUHLRAUM", (int) txt_TextEntries[6526], 0x16);
			}
			else {
				beicht = 0;
			}
			spende = RegisterStatusText("ob_SPENDENKAESTCHEN", (int) txt_TextEntries[6533], 0x16);
			weih = RegisterStatusText("ob_WEIHWASSERBECKEN", (int) txt_TextEntries[6517], 0x16);
		}
		if (sv_ClickedObjekt != 0) {
			if (d2_SelectedEntityUiFlags & 0x200) {
				if (sv_ClickedObjekt == predigt) {
					d2_RunChurchSermonDialog(e);
				}
				else if (sv_ClickedObjekt == weih) {
					d2_RunTaufeDialog(e, msg);
				}
			}
			if (*(unsigned short*) (e + 0x27) != gm_LocalPlayerSlot) {
				if (sv_ClickedObjekt == beicht) {
					d2_OpenBeichteDialog(e);
				}
				if (sv_ClickedObjekt == spende) {
					d2_RunKircheSpendenDialog(e);
				}
				if (sv_ClickedObjekt == weih) {
					d2_RunTaufeDialog(e, msg);
				}
			}
		}
		else if (io_LastKeyScancode == 0x30 && gm_AllEntitiesControllable != 0) {
			d2_OpenBeichteDialog(e);
		}
	}
}
