#if defined(REBREW_GOLDDETL)
#define RICHEST_CACHE 0x71d07c
#define RICHEST_CACHE_YEAR 0x6409bc
#define RICHEST_CACHE_VALUE 0x6409c0
#define RICHEST_SCAN_START 0x79cd42
#define RICHEST_SCAN_END 0x802142
#define RICHEST_ENTITY_BASE 0x79cd40
#elif defined(REBREW_GOLD)
#define RICHEST_CACHE 0x6f1bac
#define RICHEST_CACHE_YEAR 0x61770c
#define RICHEST_CACHE_VALUE 0x617710
#define RICHEST_SCAN_START 0x770b82
#define RICHEST_SCAN_END 0x7d5f82
#define RICHEST_ENTITY_BASE 0x770b80
#else
#define RICHEST_CACHE 0x773d5c
#define RICHEST_CACHE_YEAR 0x69643c
#define RICHEST_CACHE_VALUE 0x696440
#define RICHEST_SCAN_START 0x7f4ca2
#define RICHEST_SCAN_END 0x85a0a2
#define RICHEST_ENTITY_BASE 0x7f4ca0
#endif
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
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
	short id;

	rec = *(int**) RICHEST_CACHE;
	now = gm_GameTime.a;
	best = -100000;
	limit = 0xffff;
	if (rec == 0 || *(int*) RICHEST_CACHE_YEAR < now || *(unsigned short*) rec == 0xffff ||
		((unsigned char*) rec)[8] == 0) {
		*(int*) RICHEST_CACHE_YEAR = now;
		i = 0;
		p = (unsigned char*) RICHEST_SCAN_START;
		while ((int) p < RICHEST_SCAN_END) {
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
			rec = (int*) (RICHEST_ENTITY_BASE + limit * 0x21c);
			*(int*) RICHEST_CACHE_VALUE = best;
			*(int**) RICHEST_CACHE = rec;
		}
		else {
			*(int**) RICHEST_CACHE = 0;
			*(int*) RICHEST_CACHE_VALUE = 0xc80;
			goto no_record;
		}
	}
	if (rec != 0) {
		id = *(short*) rec;
		*out = id;
		*value = *(int*) RICHEST_CACHE_VALUE;
		return 1;
	}
no_record:
	*out = -1;
	*value = *(int*) RICHEST_CACHE_VALUE;
	return 0;
}
