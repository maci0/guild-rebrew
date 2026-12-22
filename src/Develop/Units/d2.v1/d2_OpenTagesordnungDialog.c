#include "Develop/Units/d3/d3_object.h"
extern int g_14aa190;

void d2_RunAmtChamberMenu(void*, int, int);
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDDETL 0x005afb80 */
/* ADDRESS: GOLD 0x005c1f40 */
/* ADDRESS: GOLDDE 0x005c1df0 */
void d2_OpenTagesordnungDialog(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunTagesordnungDialog, g_14aa190, 1);
	d3_EndCameraAndUiMode();
}
