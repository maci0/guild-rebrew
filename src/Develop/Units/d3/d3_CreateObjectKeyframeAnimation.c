#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern volatile int gm_GameTicks;

void d3_FreeObjectAnimation(void* object);
int d3_StepAnimFrame(D3_ANIMATION_OPTIONS, int, int, int, int);
void d3_BuildAnimSplineTangents(void* animation);

/* Inferred name and placement; Gold also accepts object kind at +0x21c. */
/* ADDRESS: GOLD 0x00433d70 */
/* ADDRESS: GOLDDE 0x00433d70 */
int* d3_CreateObjectKeyframeAnimation(char* object, D3_ANIMATION_OPTIONS options, int frame_count, void* source_frames)
{
	int* animation;
	char* frame_data;
	int frame_index;
	int last_frame_index;
	int* keys_base;
	int total_bytes;
	int copy_bytes;
	int* read_cursor;
	int* write_cursor;
	int trailing_bytes;

	animation = 0;
	if (*(int*) (object + 0x1d0) != 0) {
		d3_FreeObjectAnimation(object);
	}
	if (*(int*) (object + 0x218) == 4 || *(int*) (object + 0x218) == 3 || *(int*) (object + 0x21c) == 4) {
		animation = m_alloc(0x44, "d3_int:CreateObjAnim");
		animation[0] = frame_count;
		*(D3_ANIMATION_OPTIONS*) (animation + 11) = options;
		animation[4] = 100;
		animation[14] = 0x3f800000;
		animation[15] = 0;
		((unsigned char*) animation)[0x2d] &= 0xdf;
		((unsigned char*) animation)[0x34] = (((unsigned char*) animation)[0x34] & 0xdf) | 0x10;
		frame_data = m_alloc(frame_count * 0x58, "d3_int:CrObjAnimFrameData");
		animation[16] = (int) frame_data;
		keys_base = (int*) animation[16];
		total_bytes = animation[0] * 0x58;
		read_cursor = (int*) source_frames;
		write_cursor = (int*) frame_data;
		copy_bytes = total_bytes;
		trailing_bytes = copy_bytes & 3;
		copy_bytes -= trailing_bytes;
		if (copy_bytes > 0) {
			int dwords;
			dwords = copy_bytes >> 2;
			if (dwords > 0) {
				do {
					*write_cursor = *read_cursor;
					dwords--;
					read_cursor++;
					write_cursor++;
				} while (dwords > 0);
			}
		}
		trailing_bytes = total_bytes & 3;
		if (trailing_bytes > 0) {
			unsigned char* write_byte;
			unsigned char* read_byte = (unsigned char*) read_cursor;
			write_byte = (unsigned char*) write_cursor;
			while (trailing_bytes > 0) {
				*write_byte = *read_byte;
				write_byte++;
				read_byte++;
				trailing_bytes--;
			}
		}
		*(int*) (frame_data + animation[0] * 0x58 - 0x58) = *(int*) (frame_data + animation[0] * 0x58 - 0xb0);
		for (frame_index = 0; frame_index < animation[0]; ++frame_index) {
			int* frame;
			frame = (int*) ((char*) animation[16] + frame_index * 0x58);
			*frame *= 3;
		}
		animation[5] = *(int*) (object + 0x4c);
		animation[6] = *(int*) (object + 0x50);
		animation[8] = *(int*) (object + 0x84);
		animation[9] = *(int*) (object + 0x88);
		animation[10] = *(int*) (object + 0x8c);
		animation[7] = *(int*) (object + 0x54);
		if (!((((unsigned char*) animation)[0x2d] & 2) != 0)) {
			animation[1] = 0;
			animation[3] = 0;
			animation[2] = 1;
		}
		else {
			last_frame_index = animation[0] - 1;
			animation[3] = *(int*) ((char*) animation[16] + last_frame_index * 0x58) - 1;
			animation[1] = last_frame_index;
			animation[2] = d3_StepAnimFrame(
				*(D3_ANIMATION_OPTIONS*) (animation + 11),
				last_frame_index,
				0,
				last_frame_index,
				last_frame_index
			);
		}
		d3_BuildAnimSplineTangents(animation);
	}
	*(int**) (object + 0x1d0) = animation;
	*(int*) (object + 0x40) = gm_GameTicks;
	return animation;
}
