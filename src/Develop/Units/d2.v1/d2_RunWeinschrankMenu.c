#include "Develop/Units/d2.v1/d2_gui.h"
extern void d2_RunWeinschrankMenu(void);
#ifdef REBREW_GOLD
#define VA_5A4030 ((int) d2_RunWeinschrankMenu)
#else
#define VA_5A4030 ((int) d2_RunWeinschrankMenu)
#endif

#include "Develop/Units/vfs/txt_text_ids.h"
extern char sv_ClickedObjekt[];
int main_RunFrameLoop(int handler_fn, int flags);
int RegisterStatusText(char* s, int a, int b);

/* ADDRESS: GOLD 0x0059ae50 */
/* ADDRESS: GOLDTL 0x005a4030 */
/* ADDRESS: GOLDDETL 0x00588d40 */
/* ADDRESS: GOLDDE 0x0059ad00 */
void d2_RunWeinschrankMenu(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunWeinschrankMenu, 0x67fff) != 0) {
		int v;
		int cur;

		v = RegisterStatusText("contact_WEINSCHRANK", (int) txt_TextEntries[6731], 0x16);
		cur = *(int*) &sv_ClickedObjekt;
		if (cur != 0 && cur == v) {
			d2_RunWeinkellerDialog();
		}
	}
}
