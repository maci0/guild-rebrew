extern char gm_SlotTableKindView[];
#define RICHEST_SCAN_START ((int) gm_SlotTableKindView)
#define RICHEST_SCAN_END ((int) (gm_SlotTableKindView + 0x65400))
#if defined(REBREW_GOLDDE)
extern char gm_EntitySlotTable[];
#define RICHEST_ENTITY_BASE ((int) gm_EntitySlotTable)
#define RICHEST_CACHE 0x71d07c
#define RICHEST_CACHE_YEAR 0x6409bc
#define RICHEST_CACHE_VALUE 0x6409c0
#elif defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#define RICHEST_ENTITY_BASE ((int) g_slot_table)
#define RICHEST_CACHE 0x6f1bac
#define RICHEST_CACHE_YEAR 0x61770c
#define RICHEST_CACHE_VALUE 0x617710
#else
extern char gm_EntitySlotTable[];
#define RICHEST_ENTITY_BASE ((int) gm_EntitySlotTable)
#define RICHEST_CACHE 0x773d5c
#define RICHEST_CACHE_YEAR 0x69643c
#define RICHEST_CACHE_VALUE 0x696440
#endif
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
int gm_CalcPersonWealth(int idx);

/* ADDRESS: GOLDTL 0x004fd400 */
/* ADDRESS: GOLDDE 0x004e8f30 */
int gm_FindRichestEntity(short* out, int* value)
{
	int* rec;
	int now;
	int limit;
	int best;
	int i;
	int v;
	unsigned char* p;

	now = gm_GameTime.a;
	rec = *(int**) RICHEST_CACHE;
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
		*value = *(int*) RICHEST_CACHE_VALUE;
		*out = *(short*) rec;
		return 1;
	}
no_record:
	*out = -1;
	*value = *(int*) RICHEST_CACHE_VALUE;
	return 0;
}
