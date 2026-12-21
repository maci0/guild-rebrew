#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

#include <string.h>
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
void gm_RemoveObjectByType(void* list, unsigned int id);
void gm_KillSpieler(unsigned int idx, int param);

/* ADDRESS: GOLDDETL 0x004db030 */
/* ADDRESS: GOLDDE 0x004ece60 */
int ahm_HandleFireCommand(int cmd, int* ids, char* parent)
{
	ENTITY_SLOT* entity;
	char* query;
	unsigned int* slot;
	int count;

	entity = gm_LookupEntityRecordById(*ids);
	if (entity != 0) {
		query = gm_QueryEntities(((BUILDING_RECORD*) parent)->object_list_head.s32, 2, 6, 0, 0xff);
		entity->current_building.s32 = 0;
		entity->home_building.s32 = 0;
		slot = (unsigned int*) (ids + 3);
		count = 6;
		do {
			if (*slot != 0) {
				if (query != 0) {
					gm_RemoveObjectByType(query + 0x14, *slot);
				}
				slot[0] = 0;
				slot[1] = 0;
			}
			slot += 2;
			count--;
		} while (count != 0);
		memset(ids, 0, 0xf * 4);
		gm_KillSpieler(entity->entity_index.u16, 1);
		return 1;
	}
	return 0;
}
