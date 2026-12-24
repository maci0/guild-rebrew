extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_OpenMeisterbriefDialog(int);
void d2_ShowPersonalbuch(int, char*);

/* ADDRESS: GOLDDETL 0x00581fc0 */
/* ADDRESS: GOLDDE 0x00593e80 */
void d2_RunGildeInfoHud(int a)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunGildeInfoHud, 0x67fff) != 0) {
		z = RegisterStatusText("contact_INFORMATION", (int) txt_TextEntries[TXT_DIEBESGILDE_INFO], 0xc);
		x = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
		y = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenMeisterbriefDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_ShowPersonalbuch(a, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == z) {
				d2_RunDiebesgildeInfoDialog((char*) a);
			}
		}
	}
}
