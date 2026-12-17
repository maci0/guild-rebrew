/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern double dbl_5_0;
extern float flt_100_0;
/* Owned (both targets) by src/Develop/DieGildeAddOn/game/gm_entity_money_messages.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
/* clang-format on */

int gm_RandomMod(int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
int gm_DeductRandomBuildingGood(void*, int*, float);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
void io_FormatTextBuffer(void*, int, int, void*);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLD 0x004bab90 */
/* ADDRESS: GOLDTL 0x004baf60 */
/* ADDRESS: GOLDDETL 0x004a9000 */
int gm_NotifyEntityEventTarget(void* request)
{
	float scale;
	int target_id;
	char buf[0x200];
	int roll;
	ENTITY_SLOT* entity;
	BUILDING_RECORD* target;
	int scaled_val;
	unsigned int len;

	roll = gm_RandomMod(0x14) & 0xffff;
	scale = (((double) roll + dbl_5_0) * 0.01);
	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) == 0) {
		if (gm_DeductRandomBuildingGood(entity, &target_id, scale) != 0) {
			target = gm_StartFilteredEntitySearch(1, 1, target_id);
			if (target != 0) {
				float cur_scale;

				cur_scale = scale;
				scaled_val = (cur_scale * flt_100_0);
				io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, scaled_val, target);
				len = strlen(buf);
				he_MessageBoxQuickjump(
					entity->entity_id.s32,
					entity->entity_id.s32,
					buf,
					0x100 < len,
					0x603,
					target->entity_id.s32,
					-1,
					0,
					0
				);
				return 0;
			}
		}
	}
	return 0x400;
}
