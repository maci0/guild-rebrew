#include "Develop/Units/d2.v1/d2_gui.h"
void d2_RunGraveyardPickerDialog(int, int, int, int, int);
void d3_EndCameraAndUiMode(void);

/* ADDRESS: GOLD 0x00587480 */
/* ADDRESS: GOLDTL 0x0058fa20 */
/* ADDRESS: GOLDDE 0x005756e0 */
void d2_RunLiegeplanDialog(int p)
{
	d2_RunGraveyardPickerDialog(0, p, g_14b5730, 0, 0);
	d3_EndCameraAndUiMode();
}
