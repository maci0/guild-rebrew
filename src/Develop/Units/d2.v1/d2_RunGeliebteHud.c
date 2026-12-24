int main_RunFrameLoop(void*, const char*);
int RegisterStatusText(const char*, int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/txt_text_ids.h"
extern int sv_ClickedObjekt;

/* ADDRESS: GOLDTL 0x005a0250 */
/* ADDRESS: GOLDDETL 0x005850d0 */
/* ADDRESS: GOLDDE 0x00596f90 */
/* ADDRESS: GOLD 0x00597070 */
void d2_RunGeliebteHud(int building)
{
	int status;
	int value;

	status = main_RunFrameLoop((void*) d2_RunGeliebteHud, (const char*) 0x67fff);
	if (status == 0) {
		return;
	}
	while (status != 0) {
		value = RegisterStatusText("contact_GELIEBTE", (int) txt_TextEntries[6734], 0x16);
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == value) {
			d2_ShowGeliebteDialog((char*) building);
		}
		status = main_RunFrameLoop((void*) d2_RunGeliebteHud, (const char*) 0x67fff);
	}
}
