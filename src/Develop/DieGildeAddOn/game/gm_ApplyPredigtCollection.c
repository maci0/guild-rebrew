#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/predigt_collection.h"
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern PREDIGT_ENTITY gm_EntitySlotTable[];
extern char gm_ActiveTownIndex;

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
int gm_GetBuildingTechEffect(unsigned char* building, int kind, int flag);
float gm_RandomFloat01(void);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_RequestChangeFloat(int entity_id, int offset, float delta);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);

/* ADDRESS: GOLDTL 0x004fd4f0 */
/* ADDRESS: GOLDDETL 0x004e9020 */
/* ADDRESS: GOLDDE 0x004fae50 */
int gm_ApplyPredigtCollection(BUILDING_RECORD* building, PREDIGT_RESULT* out)
{
	GM_LAW_ENTRY law;
	union {
		short richest_slot;
		float multiplier;
	} scratch;
	int donor_count;
	int total_donations;
	float mood_delta;
	/* Round wealth to single precision before both divisions. */
	volatile float divisor;
	int richest_wealth;
	int skill_value;

	PREDIGT_ENTITY* building_entity;
	PREDIGT_ENTITY* donor;
	float donation_factor;
	float rank_factor;
	int i;
	int donation;

	total_donations = 0;
	donor_count = 0;
	gm_FindRichestEntity(&scratch.richest_slot, &richest_wealth);
	if (building->slot_index.u16 == 0xffff) {
		return 0;
	}
	building_entity = &gm_EntitySlotTable[building->slot_index.u16];
	gm_GetEntitySkill((char*) building_entity, 4);
	gm_GetLawEntry(2, &law);
	scratch.multiplier = gm_GetBuildingTechEffect((unsigned char*) building, 9, 1) * 0.0125f + 1.0f;
	for (i = 0; i < 768; i++) {
		donor = &gm_EntitySlotTable[i];
		if (donor->entity_index == 0xffff || donor->kind == 6 || donor->kind == 7 || donor->kind == 8 ||
			donor->kind >= 10) {
			continue;
		}
		if (donor->entity_id == building_entity->entity_id) {
			continue;
		}
		rank_factor = donor->rank * 0.25f;
		if (donor->side == building_entity->side) {
			donation_factor = rank_factor * scratch.multiplier;
			mood_delta = 0.05f;
		}
		else {
			if (law.value == 2) {
				donation_factor = rank_factor * (double) scratch.multiplier * 0.8;
			}
			else if (building_entity->side == law.value) {
				donation_factor = rank_factor * (double) scratch.multiplier * 0.7;
			}
			else {
				donation_factor = rank_factor * (double) scratch.multiplier * 0.6;
			}
			mood_delta = -0.05f;
		}
		if (!(donation_factor >= gm_RandomFloat01() * 2.0f)) {
			continue;
		}
		divisor = richest_wealth;
		donation =
			((MAX(gm_CalcPersonWealth(donor->entity_index) / divisor * 160.0f, 0.0f) + 160.0f) * donation_factor);
		total_donations += donation;
		cm_RequestTransferCurrencyNoKill(-1, donor->entity_id, gm_ActiveTownIndex, donation);
		donor_count++;
		if (donor->mood < 0.95f && donor->mood > 0.05f) {
			cm_RequestChangeFloat(donor->entity_id, 0x1d0, mood_delta);
		}
		if (out->preacher != 0) {
			skill_value = (gm_CalcSkillDuelScore((char*) building_entity, (char*) donor, 4) * 10.0f + 1.0f);
			cm_RequestCopyEntityData(out->preacher->entity_id, donor->entity_id, skill_value, 1);
		}
	}
	out->donor_count = donor_count;
	out->total_donations = total_donations;
	return 1;
}
