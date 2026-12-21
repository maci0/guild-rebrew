#include "Develop/DieGildeAddOn/game/game_data.h"
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
float amt_GetOfficeAffinityScore(unsigned char*, int);

/* ADDRESS: GOLDTL 0x004ad500 */
/* ADDRESS: GOLDDETL 0x0049b840 */
/* ADDRESS: GOLDDE 0x004ad3e0 */
float amt_ScoreOfficeCandidate(
	unsigned char* subjectEntity,
	unsigned short* otherEntity,
	int unusedOfficeId,
	int doubleFavor
)
{
	float d;
	float w;
	float r1;
	float r2;
	float s1;
	float s2;

	d = gm_CalcEntityFavor(*(unsigned short*) subjectEntity, *otherEntity, 1) * 0.01f;
	if (doubleFavor != 0) {
		d = d + d;
	}
	w = (subjectEntity[0xd] + 1) * 0.1f;
	w = w + w;
	r1 = (float) amt_GetRoleLevel(subjectEntity[0x166]) / amt_GetRoleLevel(0x1b);
	r2 = (float) amt_GetRoleLevel(subjectEntity[0x167]) / amt_GetRoleLevel(0x1b);
	s1 = 0.0f;
	if (subjectEntity[0x166] != 0) {
		s1 = amt_GetOfficeAffinityScore(subjectEntity, amt_GetOfficeGroup(subjectEntity[0x166]));
	}
	s2 = 0.0f;
	if (subjectEntity[0x167] != 0) {
		s2 = amt_GetOfficeAffinityScore(subjectEntity, amt_GetOfficeGroup(subjectEntity[0x167]));
	}
	return s1 * r1 + s2 * r2 + w + d;
}
