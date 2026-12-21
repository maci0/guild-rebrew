#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned short* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDDETL 0x004faaf0 */
/* ADDRESS: GOLDDE 0x0050c980 */
float gm_CalcAvgEntityFavor(int entityIdx, int count, int* ids)
{
	float sum;
	int cnt;
	int i;
	unsigned short* e;

	cnt = 0;
	sum = 0;
	for (i = 0; i < count; i++) {
		if (ids[i] != -1) {
			e = gm_LookupEntityRecordById(ids[i]);
			if (e != 0) {
				sum = gm_CalcEntityFavor(entityIdx, *e, 0) + sum;
				cnt++;
			}
		}
	}
	if (cnt != 0) {
		return (sum * 0.01 / cnt);
	}
	return flt_0_5;
}
