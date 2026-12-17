#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern int g_14a5550;

void d2_RunAmtCandidatesDialog(int office);

/* ADDRESS: GOLDDETL 0x005af8c0 */
void d2_RunAmtCandidatesMenu(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunAmtCandidatesDialog, g_14a5550, 1);
	d3_EndCameraAndUiMode();
}
