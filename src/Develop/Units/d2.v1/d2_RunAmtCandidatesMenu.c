#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern int g_14a5550;

void __cdecl d2_RunAmtCandidatesDialog(void);

/* ADDRESS: GOLDDE 0x005af8c0 */
void __cdecl d2_RunAmtCandidatesMenu(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunAmtCandidatesDialog, g_14a5550, 1);
	d3_EndCameraAndUiMode();
}
