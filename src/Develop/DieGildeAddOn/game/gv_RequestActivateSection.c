/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
int gv_EnqueueSlotCommand(char*);

/* ADDRESS: GOLDDETL 0x004dec60 */
/* ADDRESS: GOLDDE 0x004f0a90 */
int gv_RequestActivateSection(char* owner, char* entity, int fieldType)
{
	char buf[0x20];
	int value;

	if (entity == 0) {
		return -1;
	}
	if (owner == 0) {
		value = -1;
	}
	else {
		value = ((ENTITY_SLOT*) owner)->entity_id.s32;
	}
	*(int*) (buf + 4) = value;
	*(int*) (buf + 8) = ((BUILDING_RECORD*) entity)->entity_id.s32;
	*(int*) buf = 4;
	*(int*) (buf + 0xc) = fieldType;
	buf[0x10] = 0;
	*(short*) (buf + 0x11) = 0;
	*(int*) (buf + 0x13) = 0;
	return gv_EnqueueSlotCommand(buf);
}
