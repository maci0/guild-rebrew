#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDTL 0x00507e70 */
/* ADDRESS: GOLDDETL 0x004f2ff0 */
/* ADDRESS: GOLDDE 0x00504e20 */
float gm_CalcSkillDuelScore(char* attacker, char* defender, int skill_index)
{
	float attacker_skill;
	float defender_skill;
	float duel_score_component;

	attacker_skill = gm_GetEntitySkill(attacker, skill_index);
	defender_skill = gm_GetEntitySkill(defender, skill_index);
	duel_score_component = (attacker_skill - defender_skill * defender_skill) * flt_0_6 + 0.4f;
	return (duel_score_component + ((attacker_skill * attacker_skill - defender_skill) * 0.4f + flt_0_6)) * flt_0_5;
}
