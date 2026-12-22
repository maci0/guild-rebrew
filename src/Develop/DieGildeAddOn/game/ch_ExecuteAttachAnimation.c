typedef struct OWNER_406e70 OWNER_406e70;
struct OWNER_406e70 {
	unsigned char pad_000[0x6c];
	unsigned char f6c;
	unsigned char f6d;
	unsigned char pad_06e[2];
	OWNER_406e70* f70;
	unsigned char pad_074[0x18];
	unsigned char f8c;
};

/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004062d0 */
/* ADDRESS: GOLDTL 0x00406e70 */
/* ADDRESS: GOLDDETL 0x00406010 */
/* ADDRESS: GOLDDE 0x004062d0 */
void ch_ExecuteAttachAnimation(char* task)
{
	OWNER_406e70* owner;
	OWNER_406e70* ani;

	owner = *(OWNER_406e70**) (task + 0x14);
	if (*(int*) (task + 0xc) == 0) {
		ani = (OWNER_406e70*) ch_AttachAni(owner, task + 0xf0, 1);
		owner->f70 = ani;
		if (ani != 0) {
			*(unsigned short*) ((char*) owner + 0x8c) |= 2;
			ani->f6c = 1;
			owner->f70->f70 = (OWNER_406e70*) ((unsigned int) owner->f70->f70 & 0xfffffffc);
			owner->f70->f6d |= 0x10;
			return;
		}
	}
	else {
		ani = owner->f70;
		if (ani == 0 || (ani->f6d & 0x20) == 0) {
			return;
		}
	}
	ch_RemoveQueueEntry(task);
}
