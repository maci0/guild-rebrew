#include <string.h>
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern volatile int gm_GameTicks;

void d3_FreeObjectAnimation(void* object);
int d3_StepAnimFrame(D3_ANIMATION_OPTIONS, int, int, int, int);

/* Inferred name and placement; Gold also accepts object kind at +0x21c. */
/* ADDRESS: GOLD 0x00433d70 */
int* d3_CreateObjectKeyframeAnimation(char* object, D3_ANIMATION_OPTIONS options, int count, void* frames)
{
	int* animation;
	char* keys;
	int index;
	int last;
	int* keys_base;
	int total_bytes;
	int copy_bytes;
	int* src;
	int* dst;
	int tmp;

	animation = 0;
	if (*(int*) (object + 0x1d0) != 0) {
		d3_FreeObjectAnimation(object);
	}
	if (*(int*) (object + 0x218) == 4 || *(int*) (object + 0x218) == 3 || *(int*) (object + 0x21c) == 4) {
		animation = m_alloc(0x44, (char*) 0x5f929c);
		animation[0] = count;
		*(D3_ANIMATION_OPTIONS*) (animation + 11) = options;
		animation[4] = 100;
		animation[14] = 0x3f800000;
		animation[15] = 0;
		((unsigned char*) animation)[0x2d] &= 0xdf;
		((unsigned char*) animation)[0x34] = (((unsigned char*) animation)[0x34] & 0xdf) | 0x10;
		keys = m_alloc(count * 0x58, (char*) 0x5f9280);
		animation[16] = (int) keys;
		keys_base = (int*) animation[16];
		total_bytes = animation[0] * 0x58;
		src = (int*) frames;
		dst = (int*) keys;
		copy_bytes = total_bytes;
		tmp = copy_bytes & 3;
		copy_bytes -= tmp;
		if (copy_bytes > 0) {
			int dwords;
			dwords = copy_bytes >> 2;
			while (dwords > 0) {
				*dst = *src;
				dst++;
				src++;
				dwords--;
			}
		}
		tmp = total_bytes & 3;
		if (tmp > 0) {
			unsigned char* db = (unsigned char*) dst;
			unsigned char* sb = (unsigned char*) src;
			while (tmp > 0) {
				*db = *sb;
				db++;
				sb++;
				tmp--;
			}
		}
		*(int*) (keys + animation[0] * 0x58 - 0x58) = *(int*) (keys + animation[0] * 0x58 - 0xb0);
		for (index = 0; index < animation[0]; ++index) {
			int* key;
			key = (int*) ((char*) animation[16] + index * 0x58);
			*key *= 3;
		}
		animation[5] = *(int*) (object + 0x4c);
		animation[6] = *(int*) (object + 0x50);
		animation[7] = *(int*) (object + 0x54);
		animation[8] = *(int*) (object + 0x84);
		animation[9] = *(int*) (object + 0x88);
		animation[10] = *(int*) (object + 0x8c);
		if ((((unsigned char*) animation)[0x2d] & 2) == 0) {
			animation[1] = 0;
			animation[3] = 0;
			animation[2] = 1;
		}
		else {
			last = animation[0] - 1;
			animation[1] = last;
			animation[3] = *(int*) ((char*) animation[16] + last * 0x58) - 1;
			animation[2] = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (animation + 11), last, 0, last, last);
		}
		((void (*)(void*)) 0x00433b50)(animation);
	}
	*(int**) (object + 0x1d0) = animation;
	*(int*) (object + 0x40) = gm_GameTicks;
	return animation;
}
