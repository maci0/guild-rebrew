#include "Develop/Units/d3/d3_object.h"
extern int g_14aa190;

void __cdecl d2_RunAmtChamberMenu(void*, int, int);
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDDE 0x005afb80 */
void __cdecl d2_OpenTagesordnungDialog(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunTagesordnungDialog, g_14aa190, 1);
	d3_EndCameraAndUiMode();
}
