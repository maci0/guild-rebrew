#include "Develop/Units/vfs/txt_text_ids.h"
extern char sv_ClickedObjekt[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(void*, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00575bc0 */
/* ADDRESS: GOLD 0x00587960 */
/* ADDRESS: GOLDDE 0x005876a0 */
void d2_RunFriedhofSeanceMenu(int a)
{
	int v;

	while (main_RunFrameLoop(d2_RunFriedhofSeanceMenu, 0x67fff)) {
		v = RegisterStatusText("contact_SEANCE", (int) txt_TextEntries[16745], 0x16);
		if (*(int*) &sv_ClickedObjekt != 0 && *(int*) &sv_ClickedObjekt == v) {
			d2_RunSeanceAction((char*) a);
		}
	}
}
