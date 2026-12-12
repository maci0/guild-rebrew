#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4e1fa0: addresses read from its body (D18) */
#define ADDR_9A3800 0x94b8c0
#define CRIME_ENTITY_BASE 0x79cd40
#define CRIME_PAIR_BEGIN 0x9478a4
#define CRIME_PAIR_END 0x94b8a4
#else
#define ADDR_9A3800 0x9a3800
#define CRIME_ENTITY_BASE 0x7f4ca0
#define CRIME_PAIR_BEGIN 0x99f804
#define CRIME_PAIR_END 0x9a3804
#endif
/* ADDRESS: GOLDTL 0x004f61c0 */
/* ADDRESS: GOLDDE 0x004e1fa0 */
int gm_CollectEntityCrimesByGroup(int* groupIds, int* flagCounts, int* totals, unsigned int entityIndex)
{
	int found[0x200];
	int* vp;
	int i;
	int idx;
	int n;
	int total;
	int cnt;
	int flagcnt;
	int group_id;
	int slot_id;
	int pos;
	int tmp;
	unsigned char* rec;
	unsigned char* p;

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
	slot_id = *(int*) (CRIME_ENTITY_BASE + (entityIndex & 0xffff) * 0x21c + 4);
	n = 0;
	for (p = (unsigned char*) CRIME_PAIR_BEGIN; (int) p < CRIME_PAIR_END; p += 8) {
		if (*(int*) (p - 4) != slot_id) {
			continue;
		}
		pos = FindStraftatIndexById(*(int*) p);
		if (pos == -1) {
			continue;
		}
		if (*(unsigned int*) (ADDR_9A3800 + pos * 0x2d + 0x25) <= 0) {
			continue;
		}
		rec = (unsigned char*) (ADDR_9A3800 + pos * 0x2d);
		found[n] = (int) rec;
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
				tmp = *(int*) (rec + 0x25);
				if (tmp == 1) {
					flagcnt = 1;
				}
				for (i = idx; i < 0x200; i++) {
					p = (unsigned char*) found[i];
					if (p == 0) {
						continue;
					}
					if (*(int*) (p + 0x16) != *(int*) (rec + 0x16)) {
						continue;
					}
					cnt++;
					tmp = *(int*) (p + 0x25);
					if (tmp == 1) {
						flagcnt++;
					}
					found[i] = 0;
				}
				*vp = 0;
				if (cnt > flagCounts[0x1f]) {
					flagCounts[0x1f] = flagcnt;
					totals[0x1f] = cnt;
					groupIds[0x1f] = group_id;
				}
				for (i = 0x1e; i >= 0; i--) {
					if (totals[i + 1] > totals[i]) {
						tmp = totals[i];
						totals[i] = totals[i + 1];
						totals[i + 1] = tmp;
						tmp = flagCounts[i];
						flagCounts[i] = flagCounts[i + 1];
						flagCounts[i + 1] = tmp;
						tmp = groupIds[i];
						groupIds[i] = groupIds[i + 1];
						groupIds[i + 1] = tmp;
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
