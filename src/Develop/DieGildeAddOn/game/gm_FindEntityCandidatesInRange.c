#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
extern char* ai_FeudTargetEntity;

unsigned short gm_RandomMod(int);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);

/* ADDRESS: GOLD 0x004a5b50 */
/* ADDRESS: GOLDDE 0x004a5b50 */
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
)
{
	unsigned int query[20];
	int step;
	int pos;
	unsigned int idx;
	int tries;
	int hit;
	unsigned short id;
	float favor;
	int hasFavorRange;

	step = ai_SlotSearchStepTable[gm_RandomMod(0x10) & 0xffff];
	idx = 0;
	memset(query, 0, 0x50);
	memset((char*) query + 0x1c, 0xff, 0x20);
	*(int*) ((char*) query + 0x14) = 2;
	hasFavorRange = 0;
	if (ai_FeudTargetEntity != 0) {
		query[16] = 0;
		query[1] = *queryFlags;
		if (gm_MatchesTargetFilter(*actor, *(unsigned short*) ai_FeudTargetEntity, query, 0) != 0) {
			idx = 1;
			*outIds = *(unsigned short*) ai_FeudTargetEntity;
		}
	}
	if ((minimumScore > 0.0 || maximumScore < 100.0) && minimumScore < maximumScore) {
		hasFavorRange = 1;
	}
	while (idx < requestedCount) {
		query[1] = queryFlags[idx];
		if (idx != 0) {
			*(unsigned short*) ((char*) query + 0x1c + idx * 2) = outIds[idx - 1];
		}
		else {
			*(unsigned short*) ((char*) query + 0x1c) = *actor;
		}
		tries = 0x300;
		hit = 0;
		pos = gm_RandomMod(0x300);
		while (hit == 0) {
			if (tries == 0) {
				break;
			}
			if (gm_MatchesTargetFilter(*actor, pos, query, 0) != 0) {
				if (hasFavorRange == 0 ||
					(favor = gm_CalcEntityFavor(pos, *actor, 1), !(favor < minimumScore) && !(favor > maximumScore))) {
					hit = 1;
					outIds[idx] = pos;
				}
			}
			tries--;
			pos = (pos + step) % 0x300;
		}
		if (hit == 0) {
			return 0;
		}
		idx++;
	}
	return 1;
}
#else
/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char* ai_FeudTargetEntity;

unsigned short gm_RandomMod(int);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);

/* ADDRESS: GOLDTL 0x004a55c0 */
/* ADDRESS: GOLDDETL 0x00493fc0 */
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
)
{
	unsigned int query[20];
	int step;
	int pos;
	unsigned int idx;
	int tries;
	int hit;
	float favor;
	int hasFavorRange;

	step = ai_SlotSearchStepTable[gm_RandomMod(0x10) & 0xffff];
	idx = 0;
	memset(query, 0, 0x50);
	memset((char*) query + 0x1c, 0xff, 0x20);
	*(int*) ((char*) query + 0x14) = 2;
	hasFavorRange = 0;
	if (ai_FeudTargetEntity != 0) {
		query[16] = 0;
		query[1] = *queryFlags;
		if (gm_MatchesTargetFilter(*actor, *(unsigned short*) ai_FeudTargetEntity, query, 0) != 0) {
			idx = 1;
			*outIds = *(unsigned short*) ai_FeudTargetEntity;
		}
	}
	if ((minimumScore > 0.0 || maximumScore < 100.0) && minimumScore < maximumScore) {
		hasFavorRange = 1;
	}
	while (idx < requestedCount) {
		query[1] = queryFlags[idx];
		if (idx != 0) {
			*(unsigned short*) ((char*) query + 0x1c + idx * 2) = outIds[idx - 1];
		}
		else {
			*(unsigned short*) ((char*) query + 0x1c) = *actor;
		}
		tries = 0x300;
		hit = 0;
		pos = gm_RandomMod(0x300);
		while (hit == 0) {
			if (tries == 0) {
				break;
			}
			if (gm_MatchesTargetFilter(*actor, pos, query, 0) != 0) {
				if (hasFavorRange == 0 ||
					(favor = gm_CalcEntityFavor(pos, *actor, 1), !(favor < minimumScore) && !(favor > maximumScore))) {
					hit = 1;
					outIds[idx] = pos;
				}
			}
			tries--;
			pos = (pos + step) % 0x300;
		}
		if (hit == 0) {
			return 0;
		}
		idx++;
	}
	return 1;
}
#endif
