/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */
typedef struct PickResult PickResult;
void d2_RunGraveyardPickerDialog(
	PickResult* result,
	char* graveyard,
	int titleId,
	int mode,
	void (*callback)(char*, PickResult*)
);

/* ADDRESS: GOLD 0x00587480 */
/* ADDRESS: GOLDTL 0x0058fa20 */
/* ADDRESS: GOLDDETL 0x005756e0 */
/* ADDRESS: GOLDDE 0x005871c0 */
void d2_RunLiegeplanDialog(int p)
{
	d2_RunGraveyardPickerDialog(0, (char*) p, (int) txt_TextEntries[16644], 0, 0);
	d3_EndCameraAndUiMode();
}
