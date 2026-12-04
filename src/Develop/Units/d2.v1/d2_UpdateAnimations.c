#include "Develop/Units/d2.v1/d2_shape_bank.h"
extern volatile int tb_AnimationTicks;
extern int d2_AnimLastTick;

#if defined(REBREW_GOLD)
void __cdecl d2_FreeAnimationSlot(int index);
#else
void __cdecl d2_ClearAnimationSlot(int index);
#endif

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x469340: native 0x469386/0x469490 */
#define ADDR_100E7A4 0xfb62e4
#define ADDR_100EB64 0xfb66a4
#else
#define ADDR_100E7A4 0x100e7a4
#define ADDR_100EB64 0x100eb64
#endif
/* ADDRESS: GOLDTL 0x0047a090 */
/* ADDRESS: GOLDDE 0x00469340 */
void __cdecl d2_UpdateAnimations(void)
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
	for (p = (char*) 0xf8a524; (int) p < 0xf8a634; index++, p += 0x11) {
		obj = *(char**) (p - 4);
		if (obj == 0 || *(signed char*) p < 0) {
			continue;
		}
		p[1] += (char) delta;
		frames = obj + *(int*) (obj + 0x3e);
		frame_count = &((D2_SHAPE_BANK*)obj)->f_43;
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
				d2_FreeAnimationSlot(index);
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
				d2_FreeAnimationSlot(index);
			}
			flag = 0;
		} else if (flag != 0) {
			*(unsigned short*) (p + 2) = (unsigned char) frames[c * 8];
		}
	}
#else
	int delta;
	int ebp;
	int index;
	char* p;
	char* obj;
	unsigned char c;
	char cl;
	unsigned short ax;

	ebp = 1;
	if (tb_AnimationTicks - d2_AnimLastTick == 0) {
		return;
	}
	delta = (unsigned int) (tb_AnimationTicks - d2_AnimLastTick) < 1U ? 1 : tb_AnimationTicks - d2_AnimLastTick;
	d2_AnimLastTick = tb_AnimationTicks;
	index = 0;
	for (p = (char*) ADDR_100E7A4; (int) p < ADDR_100EB64; p += 0x14, index++) {
		obj = *(char**) (p - 4);
		if (obj == 0 || *(signed char*) p < 0) {
			continue;
		}
		p[1] += (char) delta;
		if ((unsigned char) p[1] <= 1) {
			continue;
		}
		cl = p[8];
		if (cl == 0) {
			p[0]++;
		}
		if (cl == 1) {
			p[0]--;
		}
		c = p[0];
		p[1] = 0;
		if ((signed char) c == 0x19) {
			p[0] = 0x19;
		}
		if (*(signed char*) p >= *(unsigned short*) (obj + 4) && cl == 0) {
			if (obj[0x14] == 0) {
				p[0] = 0;
				*(short*) (p + 2) = 0;
			}
			if (obj[0x14] == 1) {
				p[0] = 0xff;
				*(short*) (p + 2) = 0;
			}
			if (obj[0x14] == 3) {
				p[0] = 0;
				*(short*) (p + 2) = 0;
				d2_ClearAnimationSlot(index);
			}
			ebp = 0;
		}
		c = p[0];
		if ((signed char) c < 0 && p[8] == 1) {
			if (obj[0x14] == 0) {
				c = (obj[4] - 2);
				p[0] = c;
				*(short*) (p + 2) = (signed char) c;
			}
			if (obj[0x14] == 1) {
				p[0] = 0xff;
				*(short*) (p + 2) = 0;
			}
			if (obj[0x14] == 3) {
				p[0] = 0;
				*(short*) (p + 2) = 0;
				d2_ClearAnimationSlot(index);
			}
			ebp = 0;
		} else if (ebp != 0) {
			*(short*) (p + 2) = (signed char) c;
		}
		obj = *(char**) (p - 4);
		ax = *(unsigned short*) (obj + 4);
		if (*(unsigned short*) (p + 2) > ax) {
			*(unsigned short*) (p + 2) = (ax - 1);
		}
	}
#endif
}
