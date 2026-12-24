/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_RunAction0x35Dialog(unsigned short* obj);

/* clang-format off */
#include <string.h>
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);
void d2_OpenTargetPicker(void*, void*, int, int);

/* ADDRESS: GOLDTL 0x005c1090 */
/* ADDRESS: GOLDDETL 0x005a34d0 */
/* ADDRESS: GOLDDE 0x005b5610 */
void d2_OpenDuelTargetPicker(int enabled)
{
	char buf[0x90];

	if (enabled == 0) {
		return;
	}
	memset(buf, 0, 0x50);
	*(int*) (buf + 4) = 0x400;
	*(int*) (buf + 0x10) = 6;
	*(int*) (buf + 8) = (*(int*) &gm_TargetPersonTypeMask);
	*(int*) (buf + 0xc) = ((int*) &gm_TargetPersonTypeMask)[1];
	io_FormatTextBuffer(buf + 0x50, 0x190d);
	d2_OpenTargetPicker(buf, buf + 0x50, 0, (int) d2_RunAction0x35Dialog);
	d3_EndCameraAndUiMode();
}
