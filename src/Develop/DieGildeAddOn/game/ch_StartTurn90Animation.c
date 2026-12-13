/* Starts the 90 degree turn animation toward a heading, as the sibling handler
 * ch_ExecuteTurn90 does for queued tasks. Inferred from the native body at 0x004092d0
 * (485 bytes); the option block and the 2 x 0x58 frame pair are the same aggregates
 * StartObjectTransformAnimation hands to d3_CreateObjectAnimation. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object_anim.h"

typedef struct {
	float v[4];
} VEC4_4092d0;


#include "Develop/DieGildeAddOn/game/ch_action.h"

/* ADDRESS: GOLDTL 0x004092d0 */
int ch_StartTurn90Animation(char* owner, float angle)
{
	D3_OBJ_ANIM_FRAME frames[2];
	D3_OBJ_ANIM_FLAGS flags;
	char* stream;
	char* frame;
	int type;
	float x, y, z, y2, z2;
	float a0, a1, a2;

	if (angle < dbl_0_2) {
		if (angle < *(double*) 0x6628e8) {
			*(char**) (owner + 0x70) = ch_AttachAni(owner, "bewegung/dreh_90_links", 1);
		}
	}
	else {
		*(char**) (owner + 0x70) = ch_AttachAni(owner, "bewegung/dreh_90_rechts", 1);
	}
	if (*(char**) (owner + 0x70) != 0) {
		stream = *(char**) (*(char**) (owner + 0x70) + 0x68);
		frame = *(char**) (stream + 0x15c) + *(int*) (stream + 0x148) * 0xc0;
		x = *(float*) (frame - 0x94);
		a0 = -x;
		z = *(float*) (frame - 0x8c);
		y = *(float*) (frame - 0x90);
		z2 = z;
		y2 = y;
		a1 = angle - y2;
		a2 = -z2;
		type = *(int*) (frame - 0xc0) - 0x1e;
		*(int*) &flags = 0;
		*(int*) ((char*) &flags + 4) = 0;
		*(int*) ((char*) &flags + 8) = 0;
		frames[0].unbekannt_000 = type;
		flags.bit_1_2 = 1;
		frames[1].drehung[0] = a0;
		flags.bit_1_3 = 1;
		flags.bit_1_4 = 1;
		frames[1].drehung[1] = a1;
		flags.bit_8_1 = 1;
		frames[1].drehung[2] = a2;
		frames[1].position[2] = 0.0f;
		frames[1].position[1] = 0.0f;
		frames[1].position[0] = 0.0f;
		frames[0].drehung[2] = 0.0f;
		frames[0].drehung[1] = 0.0f;
		frames[0].drehung[0] = 0.0f;
		frames[0].position[2] = 0.0f;
		frames[0].position[1] = 0.0f;
		frames[0].position[0] = 0.0f;
		*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
		return 1;
	}
	type = 8;
	a0 = 0.0f;
	*(float*) &a1 = angle;
	a2 = 0.0f;
	*(int*) &flags = 0;
	*(int*) ((char*) &flags + 4) = 0;
	*(int*) ((char*) &flags + 8) = 0;
	frames[0].unbekannt_000 = type;
	flags.bit_1_2 = 1;
	frames[1].drehung[0] = a0;
	flags.bit_1_3 = 1;
	flags.bit_1_4 = 1;
	frames[1].drehung[1] = a1;
	flags.bit_8_1 = 1;
	frames[1].drehung[2] = a2;
	frames[1].position[2] = 0.0f;
	frames[1].position[1] = 0.0f;
	frames[1].position[0] = 0.0f;
	frames[0].drehung[2] = 0.0f;
	frames[0].drehung[1] = 0.0f;
	frames[0].drehung[0] = 0.0f;
	frames[0].position[2] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[0] = 0.0f;
	*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
	return 1;
}
