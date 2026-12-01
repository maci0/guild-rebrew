#include <string.h>

extern unsigned char g_slot_table[2];
extern float flt_100_0;
float __cdecl gm_GetEntityAge(int);
int __cdecl gm_CheckEntityAgeLimit(int);
float __cdecl gm_GetEntityHealth(void*);
float __cdecl gm_GetEntityMaxHealth(void*);

/* Views of the native 0x68-byte statistics block, not new storage. */
#define POP_STATS_BYTES ((char*)0x91b500)
#define POP_AGE_COUNTS ((int*)(POP_STATS_BYTES + 4))
#define POP_ELIGIBLE_FRACTION (*(float*)(POP_STATS_BYTES + 0x24))
#define POP_HEALTH_TOTALS ((float*)(POP_STATS_BYTES + 0x28))
#define POP_MAX_HEALTH_TOTALS ((float*)(POP_STATS_BYTES + 0x48))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Inferred name; native Gold population statistics aggregation. */
/* ADDRESS: GOLD 0x004fdfd0 */
void __cdecl gm_RebuildPopulationStats(void)
{
	char* p;
	int i;
	int idx;

	p = ((char*)g_slot_table);
	memset(POP_STATS_BYTES, 0, 0x68);
	i = 0;
	do {
		if (*(short*) p != -1
		    && *(unsigned char*) (p + 8) > 0
		    && *(unsigned char*) (p + 2) < 0xa) {
			*(int*) &POP_STATS_BYTES[0] += 1;
			idx = (int) MAX(MIN(gm_GetEntityAge(i) * 0.1f, 7.0f), 0.0f);
			POP_AGE_COUNTS[idx] += 1;
			if (gm_CheckEntityAgeLimit(i) != 0)
				POP_ELIGIBLE_FRACTION += 1.0f;
			POP_HEALTH_TOTALS[idx] += gm_GetEntityHealth(p);
			POP_MAX_HEALTH_TOTALS[idx] += gm_GetEntityMaxHealth(p);
		}
		p += 0x21c;
		i++;
	} while ((int) p < (int)((char*)g_slot_table + 0x65400));
	for (p = POP_STATS_BYTES + 0x48; (int) p < (int) (POP_STATS_BYTES + 0x68); p += 4) {
		*(float*) (p - 0x20) = (*(float*) (p - 0x20) / *(float*) p) * flt_100_0;
		*(float*) p = *(float*) p / (float) *(int*) (p - 0x44);
	}
	POP_ELIGIBLE_FRACTION = (POP_ELIGIBLE_FRACTION / (float) *(int*) &POP_STATS_BYTES[0]) * flt_100_0;
}
