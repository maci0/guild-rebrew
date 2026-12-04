#include <string.h>

#include "Develop/client_types.h"
extern Anim_100e7a0 d2_AnimationSlots[0x30];


/* ADDRESS: GOLDTL 0x0047a2b0 */
/* ADDRESS: GOLDDE 0x00469530 */
void __cdecl d2_ClearAnimationSlot(int i)
{
	memset(((int(*)[5])d2_AnimationSlots)[i], 0, sizeof(((int(*)[5])d2_AnimationSlots)[i]));
}
