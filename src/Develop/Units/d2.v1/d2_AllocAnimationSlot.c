#ifdef REBREW_GOLD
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
#else
typedef struct Anim {
	void* seq;
	unsigned char frame;
	unsigned char b5;
	short w6;
	int looping;
	char running;
	char padd;
	short x;
	short y;
	short pad12;
} Anim;
/* SIZE 0x14 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Anim_100e7a0 d2_AnimationSlots[0x30];

/* ADDRESS: GOLDTL 0x0047a200 */
/* ADDRESS: GOLDDETL 0x004694b0 */
int d2_AllocAnimationSlot(short x, short y, void* img, unsigned char flag)
{
	int i;

	for (i = 0; i < 0x30; i++) {
		if (((Anim*) d2_AnimationSlots)[i].seq == 0) {
			break;
		}
	}
	if (i >= 0x30) {
		return -1;
	}
	((Anim*) d2_AnimationSlots)[i].seq = img;
	((Anim*) d2_AnimationSlots)[i].x = x;
	((Anim*) d2_AnimationSlots)[i].y = y;
	((Anim*) d2_AnimationSlots)[i].frame = 0;
	((Anim*) d2_AnimationSlots)[i].b5 = 0;
	((Anim*) d2_AnimationSlots)[i].w6 = 0;
	if (flag & 1) {
		((Anim*) d2_AnimationSlots)[i].looping = 1;
	}
	return i;
}
#endif
