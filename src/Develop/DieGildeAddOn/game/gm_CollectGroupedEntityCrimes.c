#include "Develop/DieGildeAddOn/game/game_data.h"

int gm_CollectGroupedEntityCrimes(int* groupIds, int* flagCounts, int* totals, unsigned int entityIndex)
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
	register int slot_id;
	int pos;
	int tmp;
	unsigned char* rec;
	unsigned char* p;

	total = 0;
	for (i = 0; i < 0x20; i++) {
		groupIds[i] = -1;
	}
	for (i = 0; i < 0x20; i++) {
		flagCounts[i] = 0;
	}
	for (i = 0; i < 0x20; i++) {
		totals[i] = 0;
	}
	for (i = 0; i < 0x200; i++) {
		found[i] = 0;
	}
	slot_id = *((int*) gm_EntityIdField + (entityIndex & 0xffff) * 0x87 + 1);
	n = 0;
	for (p = (unsigned char*) 0x91b6e4; (int) p < 0x91f6e4; p += 8) {
		if (*(int*) (p - 4) != slot_id) {
			continue;
		}
		pos = FindStraftatIndexById(*(int*) p);
		if (pos == -1) {
			continue;
		}
		if (*(unsigned int*) (0x91f725 + pos * 0x2d) <= 0) {
			continue;
		}
		rec = (unsigned char*) (0x91f700 + pos * 0x2d);
		found[n] = (int) rec;
		n++;
	}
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
			if (tmp == cnt) {
				flagcnt = cnt;
			}
			for (i = idx; i < 0x200; i++) {
				p = (unsigned char*) found[i];
				if (p == 0) {
					continue;
				}
				if (*(int*) (found[idx - 1] + 0x16) != *(int*) (p + 0x16)) {
					continue;
				}
				tmp = *(int*) (p + 0x25);
				cnt++;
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
	if (total > 0x20) {
		return 0x20;
	}
	return total;
}
