#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/trial_event_view.h"

char* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(int entityId, int targetId, int flags);
int gm_HasActiveSpecialObject(char* entity, int objId);

/* ADDRESS: GOLDTL 0x00493a30 */
/* ADDRESS: GOLDDETL 0x00482880 */
/* ADDRESS: GOLDDE 0x00494410 */
int ai_ShouldAcquitTrial(unsigned short* assessor_entity, char* trial_record)
{
	TRIAL_EVENT_VIEW* trial_event;
	char* accused_entity;
	char* accuser_entity;
	float accuser_favor;
	float accused_favor;
	float accused_duel_score;
	float accuser_duel_score;
	float trial_severity;
	float accuser_total_score;

	trial_event = (TRIAL_EVENT_VIEW*) trial_record;
	if (trial_event->unknown_48 == 1) {
		return 0;
	}
	if (trial_event->unknown_08 == 1) {
		return 0;
	}
	accused_entity = gm_LookupEntityRecordById(trial_event->accused_id);
	accuser_entity = gm_LookupEntityRecordById(trial_event->accuser_id);
	accused_favor = gm_CalcEntityFavor(((ENTITY_SLOT*) accused_entity)->entity_index.u16, *assessor_entity, 1) * 0.01f;
	accuser_favor = gm_CalcEntityFavor(((ENTITY_SLOT*) accuser_entity)->entity_index.u16, *assessor_entity, 1) * 0.01f;
	if (gm_HasActiveSpecialObject(accused_entity, 0x22e) != 0) {
		accused_favor = accused_favor + 0.1f;
		accuser_favor = accuser_favor - 0.1f;
	}
	accused_favor = MIN(MAX(0.0f, accused_favor), 1.0f);
	accuser_favor = MIN(MAX(0.0f, accuser_favor), 1.0f);

	accused_duel_score = gm_CalcSkillDuelScore(accused_entity, (char*) assessor_entity, 4);
	accuser_duel_score = gm_CalcSkillDuelScore(accuser_entity, (char*) assessor_entity, 4);
	trial_severity = trial_event->severity;
	accuser_total_score = accuser_duel_score + trial_severity * trial_severity * 0.0025f;
	if (trial_event->unknown_44 != 0) {
		accused_favor = accused_favor * 1.1f;
		accuser_favor = accuser_favor * 0.9f;
	}
	if (accused_favor + accused_duel_score > accuser_favor + accuser_total_score) {
		return 1;
	}
	return 0;
}
