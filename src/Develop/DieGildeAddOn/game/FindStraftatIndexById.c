/* Return the index of the matching 0x2d-byte table entry, or -1. */

#if defined(REBREW_GOLD)
#define TABLE_START 0x91f700
#define TABLE_END 0x925100
#elif defined(REBREW_GOLDDETL)
#define TABLE_START 0x94b8c0
#define TABLE_END 0x9512c0
#else
#define TABLE_START 0x9a3800
#define TABLE_END 0x9a9200
#endif

/* ADDRESS: GOLD 0x004f36e0 */
/* ADDRESS: GOLDTL 0x004f5810 */
/* ADDRESS: GOLDDETL 0x004e18b0 */
/* ADDRESS: GOLDDE 0x004f36e0 */
int FindStraftatIndexById(int a)
{
	int i;
	int p;
	i = 0;
	p = TABLE_START;
	while (p < TABLE_END) {
		if (*(int*) p == a) {
			return i;
		}
		p += 0x2d;
		i++;
	}
	return -1;
}

#undef TABLE_START
#undef TABLE_END

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
typedef Rec2d_9a3800 Rec2d;
typedef Pair_99f800 Pair;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x21c - 8];
} Obj;

extern Rec2d cm_CrimeRecords[512];
extern Pair cm_CrimeEvidenceLinks[0x800];

/* ADDRESS: GOLDTL 0x004f6040 */
/* ADDRESS: GOLDDETL 0x004e1e20 */
/* ADDRESS: GOLDDE 0x004f3c50 */
int gm_CollectFrequentCrimeTargets(int* ids, int* d, unsigned short k)
{
	int list[0x200];
	ENTITY_SLOT* e;

	int n;
	int m;
	int i;
	int j;
	int c;
	int v;
	int s;
	int t;

	n = 0;
	m = 0;
	for (i = 0; i < 0x20; i++) {
		ids[i] = -1;
		d[i] = 0;
	}
	memset(list, 0xff, 0x200 * 4);
	e = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[k]);

	for (i = 0; i < 0x800; i++) {
		if (cm_CrimeEvidenceLinks[i].owner == e->entity_id.s32) {
			s = FindStraftatIndexById(cm_CrimeEvidenceLinks[i].key);
			if (s != -1 && cm_CrimeRecords[s].x25 == 1) {
				list[m] = cm_CrimeRecords[s].x16;
				m++;
			}
		}
	}
	for (i = 0; i < 0x200; i++) {
		v = list[i];
		if (v != -1) {
			c = 1;
			n++;
			list[i] = -1;
			for (j = i + 1; j < 0x200; j++) {
				if (list[j] == v) {
					c++;
					list[j] = -1;
				}
			}
			if (c > d[0x1f]) {
				d[0x1f] = c;
				ids[0x1f] = v;
			}
			for (j = 0x1f; j > 0; j--) {
				if (d[j] > d[j - 1]) {
					v = d[j];
					t = ids[j - 1];
					s = ids[j];
					ids[j] = t;
					t = d[j - 1];
					d[j] = t;
					ids[j - 1] = s;
					d[j - 1] = v;
				}
			}
		}
	}
	return n <= 0x20 ? n : 0x20;
}
