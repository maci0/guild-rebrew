#include "Develop/DieGildeAddOn/game/trial_event_view.h"

/* SIZE 0x110 */
typedef struct Unit {
	unsigned short id;
	char pad2[0x1a];
	float bonus;
	char pad20[4];
	int base;
	char pad28[0xe4];
	float mood;
} Unit;

#include "Develop/DieGildeAddOn/game/spiel.h"
Unit* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDTL 0x00493640 */
/* ADDRESS: GOLDDETL 0x00482490 */
/* ADDRESS: GOLDDE 0x00494020 */
int ai_ShouldConfessTrialTorture(int* trial)
{
	TRIAL_EVENT_VIEW* event;
	unsigned int rounds;
	Unit* accused;
	Unit* judge;
	Unit* accuser;
	float stamina;
	float r;
	float threshold;
	float d1;
	float d2;

	event = (TRIAL_EVENT_VIEW*) trial;
	if (event->severity <= 3.0f) {
		return 0;
	}
	if (event->severity >= 18.0f) {
		return 1;
	}
	rounds = gm_CalcTrialTortureRounds((char*) event);
	accused = gm_LookupEntityRecordById(event->accused_id);
	judge = gm_LookupEntityRecordById(event->judge_id);
	accuser = gm_LookupEntityRecordById(event->accuser_id);
	stamina = accused->base + accused->bonus;
	r = accused->mood - 2.0f;
	if (r > 0.66f) {
		threshold = (rounds * 190);
	}
	else if (r > 0.33f) {
		threshold = (rounds * 90);
	}
	else {
		threshold = (rounds * 70);
	}
	if (threshold > stamina) {
		return 1;
	}
	d1 = gm_CalcEntityFavor(accused->id, judge->id, 1) * 0.01f;
	d2 = gm_CalcEntityFavor(accuser->id, judge->id, 1) * 0.01f;
	if (d1 * 1.1f > d2 * 0.9f && d1 < d2) {
		return 0;
	}
	return gm_RandomMod(2);
}
