#include "Develop/Units/d3/d3_anim.h"

struct D3_ANIM_FRAME {
	char pad0[0x20];
	float position[3];
	float rotation[3];
	char pad38[0x88];
};
/* SIZE 0xc0 */

void d3_SetNodePosition(char* node, float* v);
void d3_SetObjectRotation(char* node, float* v);

#define D3_ANIM_FRAMES(anim) ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)

/* ADDRESS: GOLD 0x004315c0 */
/* ADDRESS: GOLDTL 0x004311a0 */
/* ADDRESS: GOLDDETL 0x0042a8b0 */
/* ADDRESS: GOLDDE 0x004315c0 */
void d3_ApplyAnimDelta(char* node, char* anim, int from_frame, int to_frame, int flags)
{
	float delta[4];
	float new_position[4];

	if ((flags & 1) == 1) {
		delta[0] = D3_ANIM_FRAMES(anim)[to_frame].position[0] - D3_ANIM_FRAMES(anim)[from_frame].position[0];
		delta[1] = D3_ANIM_FRAMES(anim)[to_frame].position[1] - D3_ANIM_FRAMES(anim)[from_frame].position[1];
		delta[2] = D3_ANIM_FRAMES(anim)[to_frame].position[2] - D3_ANIM_FRAMES(anim)[from_frame].position[2];
		new_position[0] = delta[2] * *(float*) (node + 0x1ac) + delta[1] * *(float*) (node + 0x19c) +
						  delta[0] * *(float*) (node + 0x18c);
		new_position[1] = delta[2] * *(float*) (node + 0x1b0) + delta[1] * *(float*) (node + 0x1a0) +
						  delta[0] * *(float*) (node + 0x190);
		new_position[2] = delta[2] * *(float*) (node + 0x1b4) + delta[1] * *(float*) (node + 0x1a4) +
						  delta[0] * *(float*) (node + 0x194);
		new_position[0] += *(float*) (node + 0x4c);
		new_position[1] += *(float*) (node + 0x50);
		new_position[2] += *(float*) (node + 0x54);
		d3_SetNodePosition(node, new_position);
	}
	if ((flags & 2) == 2) {
		delta[0] = D3_ANIM_FRAMES(anim)[to_frame].rotation[0] - D3_ANIM_FRAMES(anim)[from_frame].rotation[0];
		delta[1] = D3_ANIM_FRAMES(anim)[to_frame].rotation[1] - D3_ANIM_FRAMES(anim)[from_frame].rotation[1];
		delta[2] = D3_ANIM_FRAMES(anim)[to_frame].rotation[2] - D3_ANIM_FRAMES(anim)[from_frame].rotation[2];
		delta[0] += *(float*) (node + 0x84);
		delta[1] += *(float*) (node + 0x88);
		delta[2] += *(float*) (node + 0x8c);
		d3_SetObjectRotation(node, delta);
	}
}
