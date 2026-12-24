/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

typedef struct Query {
	int x0;
	int flags;
	char pad8[0x14 - 8];
	int kind;
	char pad18[0x1c - 0x18];
	char name[0x20];
	char pad3c[0x40 - 0x3c];
	int x40;
	char pad44[0x50 - 0x44];
} Query;
/* SIZE 0x50 */

extern char* ai_FeudTargetEntity;

int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
unsigned short gm_RandomMod(int);
float gm_CalcEntityFavor(int, int, int);

/* ADDRESS: GOLDTL 0x004a57a0 */
/* ADDRESS: GOLDDETL 0x004941a0 */
/* ADDRESS: GOLDDE 0x004a5d30 */
unsigned int gm_FindFilteredEntity(
	unsigned short* entity,
	int filterFlags,
	int excludeCount,
	char* excludeIds,
	float minFavor,
	float maxFavor,
	unsigned short* out
)
{
	int step;
	float val;
	Query q;
	int count;
	int found;
	int i;
	unsigned int len;
	int flag;

	step = ai_SlotSearchStepTable[gm_RandomMod(0x10)];
	memset(&q, 0, sizeof(q));
	flag = 0;
	{
		len = excludeCount * 2;
		memcpy(q.name, excludeIds, len > 0x20 ? 0x20 : len);
		q.kind = 2;
		if (ai_FeudTargetEntity != 0) {
			q.x40 = 0;
			q.flags = filterFlags;
			if (gm_MatchesTargetFilter(*entity, *((unsigned short*) ai_FeudTargetEntity), (unsigned char*) &q, 0) !=
				0) {
				*out = *((unsigned short*) ai_FeudTargetEntity);
				return 1;
			}
		}
		q.flags = filterFlags;
		if (0.0 < minFavor || maxFavor < 100.0) {
			if (minFavor < maxFavor) {
				flag = 1;
			}
		}
		found = 0;
		count = 0x300;
		i = gm_RandomMod(0x300);
		while (!found && count != 0) {
			if (gm_MatchesTargetFilter(*entity, i, (unsigned char*) &q, 0) != 0) {
				if (flag == 0 || (val = gm_CalcEntityFavor(i, *entity, 1), !(val < minFavor) && !(val > maxFavor))) {
					found = 1;
					*out = i;
				}
			}
			count--;
			i = (i + step) % 0x300;
		}
		if (!found) {
			return 0;
		}
		return 1;
	}
}
