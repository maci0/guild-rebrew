#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Rec2d_9a3800 cm_CrimeRecords[512];

extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];

/* ADDRESS: GOLDTL 0x004f61c0 */
/* ADDRESS: GOLDDETL 0x004e1fa0 */
/* ADDRESS: GOLD 0x004f3dd0 */
/* ADDRESS: GOLDDE 0x004f3dd0 */
int gm_CollectEntityCrimesByGroup(int* groupIds, int* flagCounts, int* totals, unsigned int entityIndex)
{
	Rec2d_9a3800* found[0x200];
	int k;
	int i;
	int n;
	int total;
	int cnt;
	int flagcnt;
	int group_id;
	int slot_id;
	int pos;
	int tmp;
	Rec2d_9a3800* other;
	Rec2d_9a3800* rec;
	unsigned char* p;
	int* entity;

	for (i = 0; i < 0x20; i++) {
		groupIds[i] = -1;
	}
	total = 0;
	for (i = 0; i < 0x20; i++) {
		flagCounts[i] = 0;
	}
	for (i = 0; i < 0x20; i++) {
		totals[i] = 0;
	}
	for (i = 0; i < 0x200; i++) {
		found[i] = 0;
	}
	entity = (int*) gm_EntitySlotTable + (entityIndex & 0xffff) * 0x87;
	slot_id = entity[1];
	n = 0;
	for (p = (unsigned char*) cm_CrimeEvidenceLinks + 4; (int) p < (int) cm_CrimeEvidenceLinks + 0x4004; p += 8) {
		if (*(int*) (p - 4) == slot_id) {
			pos = FindStraftatIndexById(*(int*) p);
			if (pos != -1 && cm_CrimeRecords[pos].x25 > 0) {
				found[n] = &cm_CrimeRecords[pos];
				n++;
			}
		}
	}
	if (n > 0 && entity != 0) {
		for (k = 0; k < n; k++) {
			rec = found[k];
			flagcnt = 0;
			if (rec != 0) {
				group_id = rec->x16;
				total++;
				cnt = 1;
				if (rec->x25 == 1) {
					flagcnt = 1;
				}
				for (i = k + 1; i < 0x200; i++) {
					other = found[i];
					if (other != 0 && other->x16 == found[k]->x16) {
						cnt++;
						if (other->x25 == 1) {
							flagcnt++;
						}
						found[i] = 0;
					}
				}
				if (cnt > flagCounts[0x1f]) {
					found[k] = 0;
					flagCounts[0x1f] = flagcnt;
					totals[0x1f] = cnt;
					groupIds[0x1f] = group_id;
				}
				else {
					found[k] = 0;
				}
				for (i = 0x1f; i > 0; i--) {
					tmp = totals[i];
					if (tmp > totals[i - 1]) {
						pos = groupIds[i];
						flagcnt = flagCounts[i];
						groupIds[i] = groupIds[i - 1];
						totals[i] = totals[i - 1];
						flagCounts[i] = flagCounts[i - 1];
						groupIds[i - 1] = pos;
						totals[i - 1] = tmp;
						flagCounts[i - 1] = flagcnt;
					}
				}
			}
		}
	}
	if (total > 0x20) {
		return 0x20;
	}
	return total;
}
