#include "Develop/client_types.h"
extern char gm_EntitySlotTable[];
extern pos14_7f4c00 gm_GameTime;
static int gm_RichestEntityYear = -1;
static int gm_RichestEntityWealth = -1000000;
static int* gm_RichestEntity;
int gm_CalcPersonWealth(int idx);

/* ADDRESS: GOLDTL 0x004fd400 */
/* ADDRESS: GOLDDETL 0x004e8f30 */
/* ADDRESS: GOLDDE 0x004fad60 */
int gm_FindRichestEntity(short* out, int* value)
{
	int* rec;
	int now;
	int limit;
	int best;
	int i;
	int v;
	unsigned char* p;
	int ret;

	now = gm_GameTime.a;
	rec = gm_RichestEntity;
	best = -100000;
	limit = 0xffff;
	if (rec == 0 || gm_RichestEntityYear < now || *(unsigned short*) rec == 0xffff || ((unsigned char*) rec)[8] == 0) {
		gm_RichestEntityYear = now;
		i = 0;
		p = (unsigned char*) gm_EntitySlotTable + 2;
		while ((int) p < (int) gm_EntitySlotTable + 0x65402) {
			if (*(unsigned short*) (p - 2) != 0xffff && *p < 0xa && p[6] > 0) {
				v = gm_CalcPersonWealth(i);
				if (v > best) {
					best = v;
					limit = i;
				}
			}
			p += 0x21c;
			i++;
		}
		if (limit != 0xffff) {
			rec = (int*) (gm_EntitySlotTable + limit * 0x21c);
			gm_RichestEntityWealth = best;
			gm_RichestEntity = rec;
		}
		else {
			rec = 0;
			gm_RichestEntity = rec;
			gm_RichestEntityWealth = 0xc80;
		}
	}
	if (rec != 0) {
		ret = 1;
		*out = *(short*) rec;
	}
	else {
		ret = 0;
		*out = -1;
	}
	*value = gm_RichestEntityWealth;
	return ret;
}
