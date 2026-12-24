#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"

void d2_RunAmtCandidatesDialog(int office);

/* ADDRESS: GOLDDETL 0x005af8c0 */
/* ADDRESS: GOLD 0x005c1c70 */
/* ADDRESS: GOLDDE 0x005c1b20 */
void d2_RunAmtCandidatesMenu(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunAmtCandidatesDialog, (int) txt_TextEntries[140], 1);
	d3_EndCameraAndUiMode();
}
