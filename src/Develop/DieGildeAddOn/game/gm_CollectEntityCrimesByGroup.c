#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Rec2d_9a3800 cm_CrimeRecords[512];

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4e1fa0: addresses read from its body (D18) */
#define ADDR_9A3800 ((int) cm_CrimeRecords)
#define CRIME_ENTITY_BASE ((int) gm_EntitySlotTable)
#define CRIME_PAIR_BEGIN 0x9478a4
#define CRIME_PAIR_END 0x94b8a4
#else
#define ADDR_9A3800 ((int) cm_CrimeRecords)
#define CRIME_ENTITY_BASE ((int) gm_EntitySlotTable)
#define CRIME_PAIR_BEGIN 0x99f804
#define CRIME_PAIR_END 0x9a3804
#endif
/* ADDRESS: GOLDTL 0x004f61c0 */
/* ADDRESS: GOLDDETL 0x004e1fa0 */
/* ADDRESS: GOLD 0x004f3dd0 */
/* ADDRESS: GOLDDE 0x004f3dd0 */
int gm_CollectEntityCrimesByGroup(int* groupIds, int* flagCounts, int* totals, unsigned int entityIndex)
{
	int found[0x200];
	int idx;
	int* vp;
	int i;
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
	int* pp;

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
	pp = (int*) CRIME_ENTITY_BASE + (entityIndex & 0xffff) * 0x87;
	slot_id = pp[1];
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
		rec = &((unsigned char*) ADDR_9A3800)[pos * 0x2d];
		found[n] = (int) rec;
		n++;
	}
	if (n > 0) {
		p = (unsigned char*) found;
		idx = 1;
		while (idx - 1 < n) {
			rec = (unsigned char*) *(int*) p;
			flagcnt = 0;
			if (rec != 0) {
				group_id = *(int*) (rec + 0x16);
				total++;
				cnt = 1;
				if (*(int*) (rec + 0x25) == cnt) {
					flagcnt = cnt;
				}
				for (i = idx; i < 0x200; i++) {
					pp = (int*) found[i];
					if (pp == 0) {
						continue;
					}
					if (*(int*) ((unsigned char*) pp + 0x16) != *(int*) ((unsigned char*) *(int*) p + 0x16)) {
						continue;
					}
					cnt++;
					if (*(int*) ((unsigned char*) pp + 0x25) == 1) {
						flagcnt++;
					}
					found[i] = 0;
				}
				if (cnt > flagCounts[0x1f]) {
					vp = (int*) p;
					*vp = 0;
					flagCounts[0x1f] = flagcnt;
					totals[0x1f] = cnt;
					groupIds[0x1f] = group_id;
				}
				else {
					*(int*) p = 0;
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
			idx++;
			p += 4;
		}
	}
	if (total > 0x20) {
		return 0x20;
	}
	return total;
}
