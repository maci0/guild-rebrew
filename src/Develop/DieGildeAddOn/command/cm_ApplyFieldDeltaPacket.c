#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x004b6210 */
/* ADDRESS: GOLD 0x004c7e90 */
/* ADDRESS: GOLDTL 0x004c8a30 */
/* ADDRESS: GOLDDE 0x004c7e90 */
int cm_ApplyFieldDeltaPacket(unsigned char* msg, char* done)
{
	char* object_record;
	char* entity_slot;
	int resolved_entity_id;
	unsigned int i;
	unsigned char* field_descriptor;
	char* base;
	char* destination;
	int type;
	int value_count;
	unsigned int value_index;
	unsigned int field_offset;

	resolved_entity_id = cm_ResolveSpecialEntityId((char*) msg, *(int*) (msg + 0x10));
	{
		char* building_record;

		if (gm_ResolveEntityById(
				(void**) (&building_record),
				(void**) (&object_record),
				(void**) (&entity_slot),
				resolved_entity_id
			) == 0) {
			return 1;
		}
		*(int*) (msg + 0x10) = resolved_entity_id;
		if (building_record != 0) {
			base = building_record;
		}
		else if (object_record != 0) {
			base = object_record;
		}
		else {
			base = entity_slot;
		}
	}
	field_descriptor = msg + 0x15;
	for (i = 0; i < msg[0x14]; i++) {
		type = (signed char) *field_descriptor++;
		value_count = (signed char) *field_descriptor++;
		field_offset = *(unsigned short*) field_descriptor;
		field_descriptor += 2;
		destination = base + field_offset;
		switch (type) {
		case 1:
			for (value_index = 0; value_index < (unsigned int) value_count; value_index++) {
				*destination += *field_descriptor;
				field_descriptor++;
				destination++;
			}
			break;
		case 2:
			for (value_index = 0; value_index < (unsigned int) value_count; value_index++) {
				*(short*) destination += *(short*) field_descriptor;
				field_descriptor += 2;
				destination += 2;
			}
			break;
		case 4:
			for (value_index = 0; value_index < (unsigned int) value_count; value_index++) {
				*(int*) destination += *(int*) field_descriptor;
				field_descriptor += 4;
				destination += 4;
			}
			break;
		}
	}
	if (done != 0) {
		*done = 1;
	}
	return 0;
}
