#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
char* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDTL 0x00493ce0 */
/* ADDRESS: GOLDDETL 0x00482b30 */
/* ADDRESS: GOLDDE 0x004946c0 */
int ai_ChooseProzessSentence(unsigned short* judge_entity, char* trial_record)
{
	GM_LAW_ENTRY law_entry;
	int sentence;
	float favor_threshold_scale;
	float accused_favor;
	char* accused_entity;

	sentence = gm_CalcProzessBasePenalty(trial_record);
	gm_GetLawEntry(0, &law_entry);
	favor_threshold_scale = (5.0f - law_entry.value) * 0.1f + 0.7f;
	accused_entity = gm_LookupEntityRecordById(*(int*) (trial_record + 0x18));
	accused_favor = gm_CalcEntityFavor(((ENTITY_SLOT*) accused_entity)->entity_index.u16, *judge_entity, 1);
	if (!(accused_favor > favor_threshold_scale * 66.666f)) {
		if (accused_favor > favor_threshold_scale * 33.333f) {
			sentence += 1;
		}
		else {
			sentence += 2;
		}
	}
	if (sentence == 5) {
		if (!accused_entity[0x166]) {
			sentence = 4;
		}
	}
	else if (sentence == 7) {
		if ((unsigned char) accused_entity[0xd] < 2) {
			sentence = 6;
		}
	}
	sentence = sentence > 0 ? sentence : 0;
	if (sentence >= 9) {
		sentence = 9;
	}
	return sentence;
}
