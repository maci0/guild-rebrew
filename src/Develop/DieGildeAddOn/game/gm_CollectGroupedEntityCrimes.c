#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

extern char cm_CrimeRecords[];
extern char gm_EntityIdField[];
extern char gm_EntitySlotTable[];
/* ADDRESS: GOLDDE 0x004f3dd0 */
int gm_CollectGroupedEntityCrimes(int* groupIds, int* flagCounts, int* totals, unsigned int entityIndex)
{
	int found[0x200];
	int i;
	int idx;
	int n;
	int total;
	int* vp;
	int cnt;
	int flagcnt;
	int group_id;
	int slot_id;
	int pos;
	int tmp;
	int j;
	int flagtmp;
	unsigned char* rec;
	unsigned char* p;

	for (i = 0x20 - 1; i >= 0; i--) {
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
	p = (unsigned char*) (gm_EntitySlotTable + (entityIndex & 0xffff) * 0x1b0);
	n = 0;
	slot_id = *(int*) (gm_EntityIdField + (entityIndex & 0xffff) * 0x1b0);
	for (p = (unsigned char*) 0x91b6e4; (int) p < 0x91f6e4; p += 8) {
		if (*(int*) (p - 4) != slot_id) {
			continue;
		}
		pos = FindStraftatIndexById(*(int*) p);
		if (pos == -1) {
			continue;
		}
		tmp = pos * 0x2d;
		if (*(unsigned int*) (tmp + ((int) cm_CrimeRecords + 0x25)) <= 0) {
			continue;
		}
		found[n] = (int) ((unsigned char*) cm_CrimeRecords + tmp);
		n++;
	}
	if (n > 0) {
		idx = 1;
		vp = found;
		while (idx - 1 < n) {
			rec = (unsigned char*) *vp;
			flagcnt = 0;
			if (rec != 0) {
				group_id = *(int*) (rec + 0x16);
				total++;
				cnt = 1;
				flagtmp = *(int*) (rec + 0x25);
				if (flagtmp == cnt) {
					flagcnt = cnt;
				}
				for (i = idx; i < 0x200; i++) {
					p = (unsigned char*) found[i];
					if (p == 0) {
						continue;
					}
					if (*(int*) (p + 0x16) != *(int*) ((unsigned char*) *vp + 0x16)) {
						continue;
					}
					cnt++;
					flagtmp = *(int*) (p + 0x25);
					if (flagtmp == 1) {
						flagcnt++;
					}
					found[i] = 0;
				}
				*vp = 0;
				tmp = flagCounts[0x1f];
				if (cnt > tmp) {
					flagCounts[0x1f] = flagcnt;
					totals[0x1f] = cnt;
					groupIds[0x1f] = group_id;
				}
				for (j = 0x1f; j > 0; j--) {
					tmp = totals[j];
					if (tmp > totals[j - 1]) {
						group_id = groupIds[j];
						flagcnt = flagCounts[j];
						groupIds[j] = groupIds[j - 1];
						totals[j] = totals[j - 1];
						flagCounts[j] = flagCounts[j - 1];
						groupIds[j - 1] = group_id;
						totals[j - 1] = tmp;
						flagCounts[j - 1] = flagcnt;
					}
				}
			}
			idx++;
			vp++;
		}
	}
	if (total > 0x20) {
		return 0x20;
	}
	return total;
}
