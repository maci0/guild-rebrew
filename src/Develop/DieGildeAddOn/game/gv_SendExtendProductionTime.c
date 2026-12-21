/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
#pragma pack(push, 1)

typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	char f10;
	short f11;
	int f13;
	char pad[9];
} GV_EXTEND_SLOT_MSG;

#pragma pack(pop)
/* SIZE 0x20 */

int gv_EnqueueSlotCommand(void*);

/* ADDRESS: GOLDDETL 0x004de8d0 */
/* ADDRESS: GOLDDE 0x004f0700 */
int gv_SendExtendProductionTime(ENTITY_SLOT* slot, int building, int worktype, int slotIndex, short duration, int cost)
{
	GV_EXTEND_SLOT_MSG msg;

	if (slot == 0 || building == 0 || slotIndex == -1) {
		return -1;
	}
	msg.f0 = 2;
	msg.f4 = slot->entity_id.s32;
	msg.f8 = *(int*) ((char*) building + 1);
	msg.fc = worktype;
	msg.f10 = slotIndex;
	msg.f11 = duration;
	msg.f13 = cost;
	return gv_EnqueueSlotCommand(&msg);
}
