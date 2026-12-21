/* Owned (both targets) by src/Develop/DieGildeAddOn/game/gm_GetEntityControlMask.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
unsigned short gm_RandomMod(unsigned short);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
float gm_RandomFloat01(void);

/* ADDRESS: GOLDTL 0x004aa920 */
/* ADDRESS: GOLDDETL 0x00498c60 */
/* ADDRESS: GOLDDE 0x004aa800 */
int ai_SelectAnschwaerzenTargets(short* entity, int unused, char* result)
{
	unsigned short dst;
	unsigned short ids[4];
	unsigned short src;
	float f;

	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	if (*(int*) ((char*) entity + 0x194) < 3) {
		return 0;
	}
	ids[0] = *entity;
	if (gm_FindEntityCandidate(entity, 0xf00500, 4, (char*) ids, 0.0f, (float) (gm_RandomMod(0x10) + 33.0), &src) ==
		0) {
		return 0;
	}
	ids[1] = src;
	if (gm_FindEntityCandidate(entity, 0xf00500, 4, (char*) ids, 50.0f, 100.0f, &dst) == 0) {
		return 0;
	}
	result[0] = 7;
	*(int*) (result + 4) = *(int*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[src]) + 4);
	f = gm_CalcSkillDuelScore((char*) entity, ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[src]), 4);
	if (!(gm_RandomFloat01() + f >= 1.0f)) {
		return 0;
	}
	*(int*) (result + 8) = *(int*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[dst]) + 4);
	return 1;
}
