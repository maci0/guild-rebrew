/* Action handler registered for "bewegung/dreh_90_rechts" (index 7). It turns
 * the owner onto the requested heading and starts the matching 90 degree turn
 * animation. The 12 byte option block and the 2 x 0x58 frame pair are the same
 * aggregates StartObjectTransformAnimation hands to d3_CreateObjectAnimation.
 *
 * Reconstructed from the native body at 0x004079f0 (915 bytes).
 * The heading tests preserve x87 unordered handling: a NaN skips both
 * animation attachments. Native updates to option byte +1 use a
 * read-modify-write. Both native paths contain complete frame/option
 * copies, including a separate default-frame copy. Keep these
 * operations explicit while comparing their generated code. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_anim.h"

typedef struct {
	float v[4];
} VEC4_4079f0;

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

extern float d3_UnitAxisVectors[3];

void d3_TransformDirection(char*, float*, float*);
#include "Develop/DieGildeAddOn/game/ch_action.h"
void d3_FreeObjectAnimation(char*);
void d3_SetObjectRotation(char*, float*);
#include "Develop/DieGildeAddOn/game/ch_queue.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x004079f0 */
/* ADDRESS: GOLDDETL 0x00406b90 */
/* ADDRESS: GOLDDE 0x00406e60 */
/* ADDRESS: GOLD 0x00406e60 */
void ch_ExecuteTurn90(char* task)
{
	D3_OBJ_ANIM_FRAME frames[2];
	int type;
	D3_OBJ_ANIM_FLAGS flags;
	float angle;
	char* owner;
	char* stream;

	owner = *(char**) (task + 0x14);
	if ((*(char**) (owner + 0x70) != 0 || *(int*) (owner + 0x7c) != 0) && *(unsigned char*) (task + 0xf0) == 0) {
		*(int*) (task + 0xc) = -1;
		return;
	}
	if (*(int*) (task + 0xc) == 0) {
		angle = (float) *(int*) (task + 0x30) * 0.017453292f;
		if (*(int*) (task + 0x34) != 0) {
			VEC4_4079f0 dir;

			d3_TransformDirection(*(char**) (owner + 0x34), d3_UnitAxisVectors, dir.v);
			angle = -d3_SignedPlanarAngle(d3_UnitAxisVectors, dir.v) - angle;
			if (angle > 3.1415927f) {
				angle -= 6.2831855f;
			}
			else if (angle < -3.1415927f) {
				angle += 6.2831855f;
			}
		}
		else {
			*(float*) (task + 0x18) = 0.0f;
			*(float*) (task + 0x1c) = angle;
			*(float*) (task + 0x20) = 0.0f;
			*(float*) (task + 0x18) = *(float*) (*(char**) (owner + 0x34) + 0x84);
			*(float*) (task + 0x1c) = angle + *(float*) (*(char**) (owner + 0x34) + 0x88);
			*(float*) (task + 0x20) = *(float*) (*(char**) (owner + 0x34) + 0x8c);
		}
		if (!(angle >= 0.2)) {
			if (angle < -0.2) {
				*(char**) (owner + 0x70) = ch_AttachAni(*(char**) (task + 0x14), "bewegung/dreh_90_rechts", 1);
			}
		}
		else {
			*(char**) (owner + 0x70) = ch_AttachAni(*(char**) (task + 0x14), "bewegung/dreh_90_links", 1);
		}
		*(unsigned char*) (task + 0xf0) = 1;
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
			*(int*) (owner + 0x78) =
				d3_CreateObjectAnimation(*(char**) (*(char**) (task + 0x14) + 0x34), flags, 2, frames);
			return;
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
		*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (*(char**) (task + 0x14) + 0x34), flags, 2, frames);
		return;
	}
	if (*(int*) (owner + 0x78) != 0 && (*(unsigned char*) (*(char**) (owner + 0x78) + 0x2d) & 0x20) != 0) {
		d3_FreeObjectAnimation(*(char**) (owner + 0x34));
		*(int*) (owner + 0x78) = 0;
		if (*(char**) (owner + 0x70) == 0) {
			ch_RemoveQueueEntry(task);
			task = 0;
		}
	}
	if (*(char**) (owner + 0x70) != 0 && (*(unsigned char*) (*(char**) (owner + 0x70) + 0x6d) & 0x20) != 0) {
		d3_RemoveObjectAnimation(
			*(char**) (*(char**) (*(char**) (task + 0x14) + 0x34) + 0x1ec) + 0xf4,
			*(char**) (*(char**) (owner + 0x70) + 0x68)
		);
		d3_SetObjectRotation(*(char**) (*(char**) (task + 0x14) + 0x34), (float*) (task + 0x18));
		d3_FreeObjectAnimation(*(char**) (*(char**) (task + 0x14) + 0x34));
		*(int*) (owner + 0x78) = 0;
		ch_RemoveQueueEntry(task);
		return;
	}
	if (*(char**) (owner + 0x70) == 0 && *(int*) (owner + 0x78) == 0 && task != 0) {
		ch_RemoveQueueEntry(task);
	}
}
