#include "Develop/Units/d2.v1/anim_slot.h"

/* ADDRESS: GOLD 0x00f8a520 */
/* ADDRESS: GOLDDE 0x00f8a520 */
Anim d2_AnimationSlots[16];

/* ADDRESS: GOLD 0x0047cd10 */
/* ADDRESS: GOLDDE 0x0047cd20 */
int d2_AllocAnimationSlot(short x, short y, unsigned char* img, unsigned char flag)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (d2_AnimationSlots[i].seq == 0) {
			break;
		}
	}
	if (i >= 16) {
		return -1;
	}
	d2_AnimationSlots[i].seq = img;
	d2_AnimationSlots[i].x = x;
	d2_AnimationSlots[i].frame = 0;
	d2_AnimationSlots[i].b5 = 0;
	d2_AnimationSlots[i].y = y;
	d2_AnimationSlots[i].w6 = 0;
	d2_AnimationSlots[i].w6 = img[*(int*) (img + 0x3e)];
	if (flag & 1) {
		d2_AnimationSlots[i].looping = 1;
	}
	return i;
}
