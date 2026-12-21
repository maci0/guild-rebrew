#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047cb30 */
/* ADDRESS: GOLDDE 0x0047cb40 */
void d2_SetClipRect(int left, int top, int right, int bottom)
{
	d2_ClipLeft = left;
	*(int*) 0x6f045c = top;
	d2_ClipRight = right;
	*(int*) 0x5fed60 = bottom;
}
#else
/* ADDRESS: GOLDTL 0x0047a040 */
/* ADDRESS: GOLDDETL 0x004692f0 */
void d2_SetClipRect(int left, int top, int right, int bottom)
{
	d2_ClipLeft = left;
	*(int*) ((char*) &d2_ClipLeft + 4) = top;
	d2_ClipRight = right;
	*(int*) ((char*) &d2_ClipRight + 4) = bottom;
}
#endif
