#include <string.h>
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/anim_slot.h"
#else
#include "Develop/client_types.h"
extern Anim_100e7a0 d2_AnimationSlots[0x30];
#endif

/* ADDRESS: GOLD 0x0047ce20 */
/* ADDRESS: GOLDDE 0x0047ce30 */
/* ADDRESS: GOLDTL 0x0047a2b0 */
/* ADDRESS: GOLDDETL 0x00469530 */
void d2_ClearAnimationSlot(int index)
{
	memset(&d2_AnimationSlots[index], 0, sizeof(d2_AnimationSlots[index]));
}
