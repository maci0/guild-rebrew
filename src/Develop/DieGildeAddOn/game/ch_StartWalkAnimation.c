/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdio.h>
/* clang-format on */

/* SIZE 0x75 */
/* clang-format off */
#include "Develop/Units/d3/d3sm_map_record.h"
/* clang-format on */
struct anim_409ae0 {
	char pad0[0x5c];
	float speed;
	char pad60[0xd];
	unsigned char pad6d0 : 4;
	unsigned char looping : 1;
	unsigned char paused : 1;
	char pad6e[2];
	unsigned int flags;
	unsigned char pad740 : 1;
	unsigned char walk : 1;
	unsigned char turn : 1;
	unsigned char stop : 1;
};

extern char ch_SceneDebugSwitch;

/* clang-format off */
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */
void d3_RemoveObjectAnim(void*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* Starts a walk event: removes a pending morph, attaches the walk (or cart
 * pulling) motion and scales its speed to the event's step time. */
/* ADDRESS: GOLDTL 0x00409ae0 */
/* ADDRESS: GOLDDETL 0x004089e0 */
/* ADDRESS: GOLDDE 0x00408cb0 */
int ch_StartWalkAnimation(char* ev, char* step)
{
	char* obj;
	float scale;
	char* morph;
	char name[0x60];

	obj = *(char**) (ev + 0x14);
	*(int*) (obj + 0x80) = 0;
	if (*(int*) (obj + 0x7c) != 0) {
		sprintf(name, "morph_%i", (int) obj);
		d3_RemoveObjectAnimation(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, name);
		morph = d3_FindAnimByName(name);
		d3_ReleaseAnim(morph, 1);
		*(int*) (obj + 0x7c) = 0;
	}
	d3_RemoveObjectAnim(*(void**) (obj + 0x34));
	if (*(int*) (*(char**) (obj + 0x34) + 0x1cc) == 0) {
		ch_EnsureCharacterMeshes(obj);
	}
	if (*(int*) (obj + 0x124) != 0) {
		*(struct anim_409ae0**) (obj + 0x70) = ch_AttachAni(obj, "bewegung/karren_ziehen", 1);
	}
	else {
		*(struct anim_409ae0**) (obj + 0x70) = ch_AttachAni(obj, "bewegung/gehen", 1);
	}
	if (*(struct anim_409ae0**) (obj + 0x70) == 0) {
		if (ch_SceneDebugSwitch != 0) {
			(*(char**) (ev + 0x14))[0x8c] |= 8;
		}
		if (*(void**) (ev + 0xf4) != 0) {
			m_FreeTracked(*(void**) (ev + 0xf4));
			*(void**) (ev + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(ev);
		return 0;
	}
	(*(struct anim_409ae0**) (obj + 0x70))->looping = 0;
	(*(struct anim_409ae0**) (obj + 0x70))->flags = (*(struct anim_409ae0**) (obj + 0x70))->flags & ~2 | 1;
	if (*(int*) (obj + 4) & 8) {
		(*(struct anim_409ae0**) (obj + 0x70))->speed = 30.0f;
	}
	else if (*(int*) (obj + 4) & 0x10) {
		(*(struct anim_409ae0**) (obj + 0x70))->speed = 60.0f;
	}
	else {
		(*(struct anim_409ae0**) (obj + 0x70))->speed = 15.0f;
	}
	scale = 50.0f / ((D3SM_MAP_RECORD*) step)->f_10;
	if (2.0f < scale) {
		scale = 2.0f;
	}
	(*(struct anim_409ae0**) (obj + 0x70))->speed *= scale;
	(*(struct anim_409ae0**) (obj + 0x70))->walk = 1;
	(*(struct anim_409ae0**) (obj + 0x70))->stop = 0;
	(*(struct anim_409ae0**) (obj + 0x70))->turn = 1;
	(*(struct anim_409ae0**) (obj + 0x70))->paused = 0;
	*(int*) (ev + 0x104) = 1;
	return 1;
}
