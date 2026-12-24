/* Starts the 90 degree turn animation toward a heading, as the sibling handler
 * ch_ExecuteTurn90 does for queued tasks. Inferred from the native body at 0x004092d0
 * (485 bytes); the option block and the 2 x 0x58 current_frame pair are the same aggregates
 * StartObjectTransformAnimation hands to d3_CreateObjectAnimation. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object_anim.h"

typedef struct {
	float v[3];
} TURN_VEC3;

/* One 0xc0 byte frame record of an animation stream. */
typedef struct {
	int time;
	char unbekannt_004[0x2c - 0x4];
	float rot[3];
	char unbekannt_038[0xc0 - 0x38];
} TURN_ANIM_FRAME;

#include "Develop/DieGildeAddOn/game/ch_action.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x004092d0 */
int ch_StartTurn90Animation(char* owner, float angle)
{
	D3_OBJ_ANIM_FRAME frames[2];
	D3_OBJ_ANIM_FLAGS flags;
	char* stream;
	int type;

	if (!(angle >= 0.2)) {
		if (angle < (-0.2)) {
			*(char**) (owner + 0x70) = ch_AttachAni(owner, "bewegung/dreh_90_rechts", 1);
		}
	}
	else {
		*(char**) (owner + 0x70) = ch_AttachAni(owner, "bewegung/dreh_90_links", 1);
	}
	if (*(char**) (owner + 0x70) != 0) {
		TURN_VEC3 rot;

		stream = *(char**) (*(char**) (owner + 0x70) + 0x68);
		rot.v[0] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[0];
		rot.v[1] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[1];
		rot.v[2] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[2];
		type = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].time - 0x1e;
		rot.v[0] = -rot.v[0];
		rot.v[1] = angle - rot.v[1];
		rot.v[2] = -rot.v[2];
		memset(&flags, 0, sizeof(flags));
		flags.bit_1_2 = 1;
		flags.bit_1_4 = 1;
		flags.bit_8_1 = 1;
		flags.bit_1_3 = 1;
		frames[0].unbekannt_000 = type;
		frames[0].drehung[0] = 0.0f;
		frames[0].drehung[1] = 0.0f;
		frames[0].drehung[2] = 0.0f;
		frames[0].position[0] = 0.0f;
		frames[0].position[1] = 0.0f;
		frames[0].position[2] = 0.0f;
		frames[1].drehung[0] = rot.v[0];
		frames[1].drehung[1] = rot.v[1];
		frames[1].drehung[2] = rot.v[2];
		frames[1].position[0] = 0.0f;
		frames[1].position[1] = 0.0f;
		frames[1].position[2] = 0.0f;
		*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
		return 1;
	}
	frames[0].unbekannt_000 = 8;
	memset(&flags, 0, sizeof(flags));
	flags.bit_1_2 = 1;
	flags.bit_1_4 = 1;
	flags.bit_8_1 = 1;
	flags.bit_1_3 = 1;
	frames[1].drehung[1] = angle;
	frames[0].drehung[0] = 0.0f;
	frames[0].drehung[1] = 0.0f;
	frames[0].drehung[2] = 0.0f;
	frames[0].position[0] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[2] = 0.0f;
	frames[1].drehung[0] = 0.0f;
	frames[1].drehung[2] = 0.0f;
	frames[1].position[0] = 0.0f;
	frames[1].position[1] = 0.0f;
	frames[1].position[2] = 0.0f;
	*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
	return 1;
}
