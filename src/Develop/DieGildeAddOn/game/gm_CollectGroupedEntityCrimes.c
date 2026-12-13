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
	rec = &((unsigned char*) 0x770b80)[(entityIndex & 0xffff) * 0x21c];
	slot_id = *(int*) (rec + 4);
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
		rec = &((unsigned char*) 0x91f700)[pos * 0x2d];
		found[n] = (int) rec;
		n++;
	}
	if (n > 0) {
		idx = 1;
		vp = found;
		for (; idx - 1 < n; idx++, vp++) {
			rec = (unsigned char*) *vp;
			flagcnt = 0;
			cnt = 1;
			if (rec != 0) {
				group_id = *(int*) (rec + 0x16);
				tmp = *(int*) (rec + 0x25);
				total++;
				if (tmp == 1) {
					flagcnt = 1;
				}
				for (i = idx; i < 0x200; i++) {
					rec = (unsigned char*) found[i];
					if (rec == 0) {
						continue;
					}
					if (*(int*) (rec + 0x16) != *(int*) ((unsigned char*) *vp + 0x16)) {
						continue;
					}
					tmp = *(int*) (rec + 0x25);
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
				for (group_id = 0x1f; group_id > 0; group_id--) {
					tmp = totals[group_id];
					if (tmp > totals[group_id - 1]) {
						slot_id = groupIds[group_id];
						flagcnt = flagCounts[group_id];
						groupIds[group_id] = groupIds[group_id - 1];
						totals[group_id] = totals[group_id - 1];
						flagCounts[group_id] = flagCounts[group_id - 1];
						groupIds[group_id - 1] = slot_id;
						totals[group_id - 1] = tmp;
						flagCounts[group_id - 1] = flagcnt;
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
