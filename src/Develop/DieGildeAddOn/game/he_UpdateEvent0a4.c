#include "Develop/DieGildeAddOn/game/he_action_record.h"
char* gm_LookupEntityRecordById(int);
float gm_RandomFloat01(void);
void he_RewardRandomItemOrGold0a4(char*);
void he_GrantSmallSkillOrFavor0a4(char*);
void he_GrantScaledGold0a4(char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x005639d0 */
/* ADDRESS: GOLDDE 0x005753a0 */
void he_UpdateEvent0a4(char* o)
{
	char* x;
	float r;

	x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->owner);
	if (((HE_ACTION_RECORD*) o)->action_state != -1 && ((HE_ACTION_RECORD*) o)->action_state != -2 && x != 0) {
		r = gm_RandomFloat01();
		if (r > 0.8f) {
			he_RewardRandomItemOrGold0a4(x);
		}
		else if (r > 0.4f) {
			he_GrantSmallSkillOrFavor0a4(x);
		}
		else {
			he_GrantScaledGold0a4(x);
		}
	}
	he_FreeAction(o);
}
