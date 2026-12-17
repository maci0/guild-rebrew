#include "Develop/Units/d3/d3_object_view_tl.h"

#if defined(REBREW_GOLDDETL)
#define STATUS_TEXT_TABLE_VA 0x78c800
#else
#define STATUS_TEXT_TABLE_VA 0x7e46c0
#endif

/* ADDRESS: GOLDTL 0x005338a0 */
/* ADDRESS: GOLDDETL 0x0051c190 */
void d2_ClearStatusTextSlots(void)
{
	int a;

	for (a = STATUS_TEXT_TABLE_VA; a < STATUS_TEXT_TABLE_VA + 0x1900; a += 0xc8) {
		if (*(int*) a != 0) {
			(*(D3_OBJECT_VIEW_TL**) a)->pick_mask.s32 = 0;
		}
		*(int*) a = 0;
	}
}
