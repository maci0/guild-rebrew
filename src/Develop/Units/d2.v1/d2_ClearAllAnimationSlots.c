#include "Develop/client_types.h"

#include <string.h>
extern Anim_100e7a0 d2_AnimationSlots[0x30];

void d2_ClearAllAnimationSlots(void)
{
	memset((void*) d2_AnimationSlots, 0, 0x3c0);
}
