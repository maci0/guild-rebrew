#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char* g_entity_ptr;
int gm_GetBuildingTechEffect(void*, int, int);
int amt_GetRoleTemplate(int, void*);
int gm_GetGuildHall(int);
void* gm_StartFilteredEntitySearch(int, int, int);
float amt_CalcOfficeFavor(void*, void*, int, unsigned int);
int gm_HasActiveSpecialObject(void*, int);

/* Effective price of one inventory slot: base value from the object class,
   plus the material/quality modifiers carried by both slots, scaled by the
   GUI percent constant and clamped to 0..100. */
/* ADDRESS: GOLDTL 0x0050f980 */
/* ADDRESS: GOLDDETL 0x004fa6c0 */
/* ADDRESS: GOLDDE 0x0050c550 */
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags)
{
	unsigned int owned_building_quality;
	unsigned char* entity;
	int secondOffset;
	unsigned int entityIndex;
	float normalized_relation;
	float score;
	int office_template_group;
	unsigned char target_role_level;
	int building_or_actor_address;
	unsigned int packed_penalty;
	unsigned int building_type;
	char* building_prototype;
	unsigned int qual;
	char q[0x18];
	int firstOffset;

	score = 0.0f;
	if (entityId == targetId) {
		return 1e+02f;
	}
	if (entityId == 0xffff || targetId == 0xffff) {
		return 5e+01f;
	}
	firstOffset = entityId * 0x21c;
	building_or_actor_address = *(int*) (firstOffset + ((int) &gm_EntitySlotTable + 0x170));
	if (building_or_actor_address) {
		score = gm_GetBuildingTechEffect((void*) building_or_actor_address, 4, 1);
	}
	if (*(char*) (firstOffset + ((int) &gm_EntitySlotTable + 0x166))) {
		amt_GetRoleTemplate(*(unsigned char*) (firstOffset + ((int) &gm_EntitySlotTable + 0x166)), q);
		office_template_group = *(int*) (q + 4);
		if (office_template_group == 4) {
			building_or_actor_address = gm_GetGuildHall(1);
			if (building_or_actor_address) {
				score = (float) gm_GetBuildingTechEffect((void*) building_or_actor_address, 4, 1) + score;
			}
		}
	}
	if (*(unsigned char*) (firstOffset + ((int) &gm_EntitySlotTable + 0x169)) >= 0x1e &&
		*(unsigned char*) (firstOffset + ((int) &gm_EntitySlotTable + 0x169)) <= 0x21) {
		building_type = 0;
		switch (*(unsigned char*) (firstOffset + ((int) &gm_EntitySlotTable + 0x169))) {
		case 0x1f:
			building_type = 0x18;
			break;
		case 0x20:
			building_type = 0x19;
			break;
		case 0x21:
			building_type = 0x1a;
			break;
		case 0x1e:
			building_type = 0x17;
			break;
		}
		building_or_actor_address = (int) gm_StartFilteredEntitySearch(1, 5, building_type);
		if (building_or_actor_address && !(*(unsigned char*) (building_or_actor_address + 0x5a) & 1)) {
			score = (float) gm_GetBuildingTechEffect((void*) building_or_actor_address, 4, 1) + score;
		}
	}
	normalized_relation =
		(float) (*(char*) (entityId * 0x300 + ((int) &lpGebaeudePROT + 0x1430) + targetId) + 0x7f) * 0.003921569f;
	score = normalized_relation * 1e+02f + score;
	entityIndex = 0;
	qual = 0;
	entity = (unsigned char*) (unsigned int) g_entity_ptr;
	do {
		if (*entity && *(short*) (entity + 0x27) == *(short*) (firstOffset + (int) &gm_EntitySlotTable)) {
			building_prototype = (char*) ((unsigned int) *entity * 0x24d + (unsigned int) lpGebaeudePROT);
			if (*building_prototype == '!') {
				owned_building_quality = (unsigned char) building_prototype[0x247];
				if (owned_building_quality > qual) {
					qual = owned_building_quality;
				}
			}
			if (3 <= qual) {
				break;
			}
		}
		entityIndex += 1;
		entity = entity + 0xa9;
	} while (entityIndex < 0x100);
	building_or_actor_address = firstOffset + (int) &gm_EntitySlotTable;
	secondOffset = targetId * 0x21c;
	score = amt_CalcOfficeFavor(
				(void*) building_or_actor_address,
				(void*) (secondOffset + (int) &gm_EntitySlotTable),
				qual,
				flags
			) +
			score;
	if (*(char*) (secondOffset + ((int) &gm_EntitySlotTable + 0x166))) {
		amt_GetRoleTemplate(*(unsigned char*) (secondOffset + ((int) &gm_EntitySlotTable + 0x166)), q);
		target_role_level = *(unsigned char*) (q + 8);
		if (target_role_level > 0 && target_role_level < 4) {
			targetId = gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x155);
			score = (float) (int) targetId * 1e+01f + score;
			targetId = gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x15d);
			score = (float) (int) targetId * 1e+01f + score;
		}
		else if (target_role_level > 3 && target_role_level < 8) {
			targetId = gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x157);
			score = (float) (int) targetId * 1e+01f + score;
			targetId = gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x15f);
			score = (float) (int) targetId * 8.0f + score;
		}
		else if (target_role_level > 7 && target_role_level < 10) {
			targetId = gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x159);
			score = (float) (int) targetId * 7.0f + score;
			targetId = gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x165);
			score = (float) (int) targetId * 7.0f + score;
			targetId = gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x166);
			score = (float) (int) targetId * 15.0f + score;
		}
	}
	if (gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x2b6)) {
		if (*(char*) (secondOffset + ((int) &gm_EntitySlotTable + 0x166))) {
			score = score + 5.0f;
		}
		if (*(unsigned int*) (secondOffset + ((int) &gm_EntitySlotTable + 0x1cc)) & 0x3e00) {
			score = score + 5.0f;
		}
	}
	if (*(int*) (secondOffset + ((int) &gm_EntitySlotTable + 0x16c)) &&
		*(unsigned short*) (*(int*) (secondOffset + ((int) &gm_EntitySlotTable + 0x16c)) + 0x27) == entityId) {
		score = (float) gm_HasActiveSpecialObject((void*) building_or_actor_address, 0x16b) * 7.0f + score;
	}
	packed_penalty = *(unsigned int*) (firstOffset + ((int) &gm_EntitySlotTable + 0x2c)) >> 0xe & 7;
	if (packed_penalty && *(char*) (firstOffset + ((int) &gm_EntitySlotTable + 0x9)) !=
							  *(char*) (secondOffset + ((int) &gm_EntitySlotTable + 0x9))) {
		score = score - (float) (packed_penalty * 3);
	}
	packed_penalty = *(unsigned int*) (firstOffset + ((int) &gm_EntitySlotTable + 0x2c)) >> 0x17 & 3;
	if (packed_penalty) {
		score = score - (float) (packed_penalty * 3);
	}
	if (score < 1e+02f) {
		if (score > flt_0_0) {
			return score;
		}
		return flt_0_0;
	}
	return 1e+02f;
}
