#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/trial_event_view.h"

char* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(int a, int b, int c);
int gm_HasActiveSpecialObject(char* a1, int a2);

/* ADDRESS: GOLDTL 0x00493a30 */
/* ADDRESS: GOLDDE 0x00482880 */
int ai_ShouldAcquitTrial(unsigned short* assessor, char* trial)
{
	TRIAL_EVENT_VIEW* event;
	char* accused;
	char* accuser;
	float favorAccuser;
	float favorAccused;
	float skillAccused;
	float skillAccuser;
	float severity;
	float accuserScore;

	event = (TRIAL_EVENT_VIEW*) trial;
	if (event->unknown_48 == 1) {
		return 0;
	}
	if (event->unknown_08 == 1) {
		return 0;
	}
	accused = gm_LookupEntityRecordById(event->accused_id);
	accuser = gm_LookupEntityRecordById(event->accuser_id);
	favorAccused = gm_CalcEntityFavor(((ENTITY_SLOT*) accused)->entity_index.u16, *assessor, 1) * 0.01f;
	favorAccuser = gm_CalcEntityFavor(((ENTITY_SLOT*) accuser)->entity_index.u16, *assessor, 1) * 0.01f;
	if (gm_HasActiveSpecialObject(accused, 0x22e) != 0) {
		favorAccused = favorAccused + 0.1f;
		favorAccuser = favorAccuser - 0.1f;
	}
	favorAccused = MIN(MAX(0.0f, favorAccused), 1.0f);
	favorAccuser = MIN(MAX(0.0f, favorAccuser), 1.0f);

	skillAccused = gm_CalcSkillDuelScore(accused, (char*) assessor, 4);
	skillAccuser = gm_CalcSkillDuelScore(accuser, (char*) assessor, 4);
	severity = event->severity;
	accuserScore = skillAccuser + severity * severity * 0.0025f;
	if (event->unknown_44 != 0) {
		favorAccused = favorAccused * 1.1f;
		favorAccuser = favorAccuser * 0.9f;
	}
	if (favorAccused + skillAccused > favorAccuser + accuserScore) {
		return 1;
	}
	return 0;
}
