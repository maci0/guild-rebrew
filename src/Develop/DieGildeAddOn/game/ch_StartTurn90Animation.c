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
	char* anim;
	char* stream;
	char* frame;
	int type;
	float x, y, z;
	float a0, a1, a2;
	float p0, p1, p2;
	float q0, q1, q2;
	float r0, r1, r2;

	if (angle >= dbl_0_2) {
		if (angle < *(double*) 0x6628e8) {
			anim = ch_AttachAni(owner, "bewegung/dreh_90_links", 1);
		}
		else {
			anim = 0;
		}
	}
	else {
		anim = ch_AttachAni(owner, "bewegung/dreh_90_rechts", 1);
	}
	*(char**) (owner + 0x70) = anim;
	if (anim != 0) {
		stream = *(char**) (anim + 0x68);
		frame = *(char**) (stream + 0x15c) + *(int*) (stream + 0x148) * 0xc0;
		x = *(float*) (frame - 0x94);
		y = *(float*) (frame - 0x90);
		z = *(float*) (frame - 0x8c);
		type = *(int*) (frame - 0xc0) - 0x1e;
		a0 = -x;
		a1 = angle - y;
		a2 = -z;
		p0 = 0.0f;
		p1 = 0.0f;
		p2 = 0.0f;
		q0 = 0.0f;
		q1 = 0.0f;
		q2 = 0.0f;
		r0 = 0.0f;
		r1 = 0.0f;
		r2 = 0.0f;
		*(int*) &flags = 0;
		*(int*) ((char*) &flags + 4) = 0;
		*(int*) ((char*) &flags + 8) = 0;
		flags.bit_1_2 = 1;
		flags.bit_1_3 = 1;
		flags.bit_1_4 = 1;
		flags.bit_8_1 = 1;
		frames[0].unbekannt_000 = type;
		frames[0].position[0] = p0;
		frames[0].position[1] = p1;
		frames[0].position[2] = p2;
		frames[0].drehung[0] = q0;
		frames[0].drehung[1] = q1;
		frames[0].drehung[2] = q2;
		frames[1].position[0] = r0;
		frames[1].position[1] = r1;
		frames[1].position[2] = r2;
		frames[1].drehung[0] = a0;
		frames[1].drehung[1] = a1;
		frames[1].drehung[2] = a2;
		*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
		return 1;
	}
	type = 8;
	a0 = 0.0f;
	a1 = angle;
	a2 = 0.0f;
	p0 = 0.0f;
	p1 = 0.0f;
	p2 = 0.0f;
	q0 = 0.0f;
	q1 = 0.0f;
	q2 = 0.0f;
	r0 = 0.0f;
	r1 = 0.0f;
	r2 = 0.0f;
	*(int*) &flags = 0;
	*(int*) ((char*) &flags + 4) = 0;
	*(int*) ((char*) &flags + 8) = 0;
	flags.bit_1_2 = 1;
	flags.bit_1_3 = 1;
	flags.bit_1_4 = 1;
	flags.bit_8_1 = 1;
	frames[0].unbekannt_000 = type;
	frames[0].position[0] = p0;
	frames[0].position[1] = p1;
	frames[0].position[2] = p2;
	frames[0].drehung[0] = q0;
	frames[0].drehung[1] = q1;
	frames[0].drehung[2] = q2;
	frames[1].position[0] = r0;
	frames[1].position[1] = r1;
	frames[1].position[2] = r2;
	frames[1].drehung[0] = a0;
	frames[1].drehung[1] = a1;
	frames[1].drehung[2] = a2;
	*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
	return 1;
}
