/* clang-format off */
#include "Develop/Units/d2.v1/d2_shape_bank.h"
/* clang-format on */
extern volatile int tb_AnimationTicks;
extern int d2_AnimLastTick;

#if defined(REBREW_GOLD)
extern char d2_AnimationSlots[];
void d2_ClearAnimationSlot(int index);
#else
void d2_ClearAnimationSlot(int index);
typedef struct {
	char* obj;
	signed char frame;
	unsigned char tick;
	unsigned short cur;
	int looping;
	char dir;
	char padd;
	short x;
	short y;
	short pad12;
} D2_ANIM_SLOT_TL;
extern D2_ANIM_SLOT_TL d2_AnimationSlots[48];
#endif

/* ADDRESS: GOLDTL 0x0047a090 */
/* ADDRESS: GOLDDETL 0x00469340 */
/* ADDRESS: GOLDDE 0x0047cb90 */
void d2_UpdateAnimations(void)
{
#if defined(REBREW_GOLD)
	int delta;
	int flag;
	int index;
	char* p;
	char* obj;
	char* frames;
	const unsigned short* frame_count;
	signed char c;

	flag = 1;
	if (tb_AnimationTicks - d2_AnimLastTick == 0) {
		return;
	}
	delta = (unsigned int) (tb_AnimationTicks - d2_AnimLastTick) < 1U ? 1 : tb_AnimationTicks - d2_AnimLastTick;
	d2_AnimLastTick = tb_AnimationTicks;
	index = 0;
	for (p = d2_AnimationSlots + 4; (int) p < (int) (d2_AnimationSlots + 0x114); index++, p += 0x11) {
		obj = *(char**) (p - 4);
		if (obj == 0 || *(signed char*) p < 0) {
			continue;
		}
		p[1] += (char) delta;
		frames = obj + *(int*) (obj + 0x3e);
		frame_count = &((D2_SHAPE_BANK*) obj)->f_43;
		if ((unsigned char) p[1] <= (unsigned char) frames[*(signed char*) p * 8 + 1]) {
			continue;
		}
		if (p[8] == 0) {
			p[0]++;
		}
		if (p[8] == 1) {
			p[0]--;
		}
		p[1] = 0;
		if (*(signed char*) p >= *frame_count && p[8] == 0) {
			if (obj[0x42] == 0) {
				p[0] = 0;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
			}
			if (obj[0x42] == 1) {
				p[0] = 0xff;
				*(unsigned short*) (p + 2) = (unsigned char) frames[*frame_count * 8 - 8];
			}
			if (obj[0x42] == 3) {
				p[0] = 0;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
				d2_ClearAnimationSlot(index);
			}
			flag = 0;
		}
		c = *(signed char*) p;
		if (c < 0 && p[8] == 1) {
			if (obj[0x42] == 0) {
				c = (obj[0x43] - 2);
				p[0] = c;
				*(unsigned short*) (p + 2) = (unsigned char) frames[c * 8];
			}
			if (obj[0x42] == 1) {
				p[0] = 0xff;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
			}
			if (obj[0x42] == 3) {
				p[0] = 0;
				*(unsigned short*) (p + 2) = (unsigned char) frames[0];
				d2_ClearAnimationSlot(index);
			}
			flag = 0;
		}
		else if (flag != 0) {
			*(unsigned short*) (p + 2) = (unsigned char) frames[c * 8];
		}
	}
#else
	int delta;
	int ebp;
	int index;
	char* obj;
	unsigned short ax;

	ebp = 1;
	if (tb_AnimationTicks - d2_AnimLastTick == 0) {
		return;
	}
	delta = (unsigned int) (tb_AnimationTicks - d2_AnimLastTick) < 1U ? 1 : tb_AnimationTicks - d2_AnimLastTick;
	d2_AnimLastTick = tb_AnimationTicks;
	for (index = 0; index < 48; index++) {
		obj = d2_AnimationSlots[index].obj;
		if (obj == 0 || d2_AnimationSlots[index].frame < 0) {
			continue;
		}
		d2_AnimationSlots[index].tick += (char) delta;
		if (d2_AnimationSlots[index].tick <= 1) {
			continue;
		}
		if (d2_AnimationSlots[index].dir == 0) {
			d2_AnimationSlots[index].frame++;
		}
		if (d2_AnimationSlots[index].dir == 1) {
			d2_AnimationSlots[index].frame--;
		}
		d2_AnimationSlots[index].tick = 0;
		if (d2_AnimationSlots[index].frame == 0x19) {
			d2_AnimationSlots[index].frame = 0x19;
		}
		if (d2_AnimationSlots[index].frame >= *(unsigned short*) (obj + 4) && d2_AnimationSlots[index].dir == 0) {
			if (obj[0x14] == 0) {
				d2_AnimationSlots[index].frame = 0;
				d2_AnimationSlots[index].cur = 0;
			}
			if (obj[0x14] == 1) {
				d2_AnimationSlots[index].frame = (signed char) 0xff;
				d2_AnimationSlots[index].cur = 0;
			}
			if (obj[0x14] == 3) {
				d2_AnimationSlots[index].frame = 0;
				d2_AnimationSlots[index].cur = 0;
				d2_ClearAnimationSlot(index);
			}
			ebp = 0;
		}
		if (d2_AnimationSlots[index].frame < 0 && d2_AnimationSlots[index].dir == 1) {
			if (obj[0x14] == 0) {
				d2_AnimationSlots[index].frame = (signed char) (obj[4] - 2);
				d2_AnimationSlots[index].cur = d2_AnimationSlots[index].frame;
			}
			if (obj[0x14] == 1) {
				d2_AnimationSlots[index].frame = (signed char) 0xff;
				d2_AnimationSlots[index].cur = 0;
			}
			if (obj[0x14] == 3) {
				d2_AnimationSlots[index].frame = 0;
				d2_AnimationSlots[index].cur = 0;
				d2_ClearAnimationSlot(index);
			}
			ebp = 0;
		}
		else if (ebp != 0) {
			d2_AnimationSlots[index].cur = d2_AnimationSlots[index].frame;
		}
		obj = d2_AnimationSlots[index].obj;
		ax = *(unsigned short*) (obj + 4);
		if (d2_AnimationSlots[index].cur > ax) {
			d2_AnimationSlots[index].cur = (ax - 1);
		}
	}
#endif
}
