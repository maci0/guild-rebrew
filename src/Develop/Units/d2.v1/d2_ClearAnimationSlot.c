#ifdef REBREW_GOLD
#include <string.h>
extern char shp_ActivePalette[];

/* ADDRESS: GOLD 0x0047ce20 */
/* ADDRESS: GOLDDE 0x0047ce30 */
void d2_ClearAnimationSlot(int index)
{
	/* 0x11-byte records at 0xf8a520 (DATA TODO: no Gold name yet). */
	memset((char*) ((char*) shp_ActivePalette + 0x400) + index * 0x11, 0, 0x11);
}
#else
/* clang-format off */
#include <string.h>

#include "Develop/client_types.h"
/* clang-format on */
extern Anim_100e7a0 d2_AnimationSlots[0x30];

/* ADDRESS: GOLDTL 0x0047a2b0 */
/* ADDRESS: GOLDDETL 0x00469530 */
void d2_ClearAnimationSlot(int i)
{
	memset(((int (*)[5]) d2_AnimationSlots)[i], 0, sizeof(((int (*)[5]) d2_AnimationSlots)[i]));
}
#endif
