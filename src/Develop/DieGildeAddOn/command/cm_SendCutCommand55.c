#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/cm_cut_command55.h"
int __cdecl cm_EnqueueClientPacket(void* p);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordIn32SlotTable(int id);

/* ADDRESS: GOLDTL 0x004c6940 */
/* ADDRESS: GOLDDE 0x004b4140 */
int __cdecl cm_SendCutCommand55(void* entity, int kind, void* data)
{
	char buf[0x9c];
	CM_CUT_COMMAND55* buf_record = (CM_CUT_COMMAND55*) buf;
	char* sceneObj;
	char* transform;
	ENTITY_SLOT* target;

	buf_record->f_10 = *cut_ActiveCutscene;
	buf[0] = 0x55;
	buf[0x14] = kind;
	memcpy(buf + 0x35, data, 0x2c);
	if (entity != 0) {
		sceneObj = *(char**) ((char*) entity + 0x184);
		if (sceneObj != 0) {
			transform = *(char**) (sceneObj + 0x34);
			buf_record->f_15 = *(int*) (transform + 0x4c);
			buf_record->f_19 = *(int*) (transform + 0x50);
			buf_record->f_1d = *(int*) (transform + 0x54);
			buf_record->f_25 = *(int*) (transform + 0x84);
			buf_record->f_29 = *(int*) (transform + 0x88);
			buf_record->f_2d = *(int*) (transform + 0x8c);
			buf_record->f_31 = *(int*) ((char*) entity + 0x24);
			if (kind == 2) {
				target = gm_LookupEntityRecordIn32SlotTable(buf_record->f_45);
				if (target != 0) {
					buf_record->f_5d = target->f_24;
				}
			}
		}
	}
	return cm_EnqueueClientPacket(buf);
}
