/* Inferred version selector; original animation-block offsets differ. */
#if defined(REBREW_GOLD)
#define ANIMATION_BLOCK_OFFSET 0x84
#else
#define ANIMATION_BLOCK_OFFSET 0x390
#endif

/* SIZE 0x76 */
struct anim_406410 {
	char pad0[0x6c];
	char started;
	unsigned char pad6d0 : 4;
	unsigned char looping : 1;
	unsigned char paused : 1;
	char pad6e[2];
	unsigned int flags;
};

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */

void d3_SetAnimFrame(int object, char* animState, int index);
int d3_GetContextIndex(char* p);
void d3_SelectSceneContext(int a, int b);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004055b0 */
/* ADDRESS: GOLDDE 0x00405870 */
void ch_RunAnimationEvent(char* ev)
{
	char* obj;
	struct anim_406410* a;
	int saved;

	obj = *(char**) (ev + 0x14);
	if (*(int*) (ev + 0xc) == 0) {
		if (ev[0xf0] != 0 && *(int*) (*(char**) (*(char**) (obj + 0x34) + 0x1cc) + ANIMATION_BLOCK_OFFSET) == 0) {
			*(short*) (obj + 0x8c) |= 2;
			if (ev[0x18c] & 1) {
				a = ch_AttachAni(*(char**) (ev + 0x14), ev + 0xf0, 1);
				*(struct anim_406410**) (obj + 0x70) = a;
				*(struct anim_406410**) (obj + 0x74) = a;
				((void (*)(int h, struct anim_406410* a, int n)) d3_SetAnimFrame)(*(int*) (obj + 0x34), a, -1);
			}
			else {
				a = ch_AttachAni(*(char**) (ev + 0x14), ev + 0xf0, 1);
				*(struct anim_406410**) (obj + 0x70) = a;
				*(struct anim_406410**) (obj + 0x74) = a;
			}
		}
		if (*(struct anim_406410**) (obj + 0x70) != 0) {
			(*(struct anim_406410**) (obj + 0x70))->started = 1;
			(*(struct anim_406410**) (obj + 0x70))->flags &= ~3;
			(*(struct anim_406410**) (obj + 0x70))->looping = 1;
		}
	}
	else if (ch_FinishAnimation(ev) == -1) {
		saved = d3_CurrentContextIndex;
		d3_SelectSceneContext(d3_GetContextIndex(*(char**) (obj + 0x88)), 1);
		*(short*) (*(char**) (ev + 0x14) + 0x8c) |= 0x10;
		*(short*) (*(char**) (ev + 0x14) + 0x8c) &= ~2;
		d3_SelectSceneContext(saved, 1);
		ch_RemoveQueueEntry(ev);
	}
}
