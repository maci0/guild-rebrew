#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
void __cdecl d2_RunGraveyardPickerDialog(int, int, int, int, int);

/* ADDRESS: GOLD 0x00587480 */
/* ADDRESS: GOLDTL 0x0058fa20 */
/* ADDRESS: GOLDDE 0x005756e0 */
void __cdecl d2_RunLiegeplanDialog(int p)
{
	d2_RunGraveyardPickerDialog(0, p, g_14b5730, 0, 0);
	d3_EndCameraAndUiMode();
}
