#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d3/d3_object.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int);

/* ADDRESS: GOLD 0x004cc920 */
/* ADDRESS: GOLDTL 0x004cd4a0 */
/* ADDRESS: GOLDDETL 0x004bac80 */
/* ADDRESS: GOLDDE 0x004cc920 */
int cm_ExDestroyEntityCharacter(char* packet, char* reply)
{
	ENTITY_SLOT* entity_slot;

	if (reply != 0) {
		reply[0] = 2;
		reply[1] = 0;
		*(int*) (reply + 6) = 0;
	}
	entity_slot = gm_LookupEntityRecordById(*(int*) (packet + 0x10));
	if (entity_slot != 0 && entity_slot->character_instance.p != 0) {
		ch_DestroyCharacter(entity_slot->character_instance.p);
		entity_slot->character_instance.p = 0;
		if (reply != 0) {
			reply[0] = 1;
		}
		return 0;
	}
	return 1;
}
