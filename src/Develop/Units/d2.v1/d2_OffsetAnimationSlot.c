#include "Develop/client_types.h"
extern Anim_100e7a0 d2_AnimationSlots[0x30];
/* ADDRESS: GOLDTL 0x0047a280 */
void d2_OffsetAnimationSlot(unsigned short firstDelta, unsigned short secondDelta, int index)
{
	*(unsigned short*) (index * 20 + ((int) d2_AnimationSlots + 0xe)) += firstDelta;
	*(unsigned short*) (index * 20 + ((int) d2_AnimationSlots + 0x10)) += secondDelta;
}
