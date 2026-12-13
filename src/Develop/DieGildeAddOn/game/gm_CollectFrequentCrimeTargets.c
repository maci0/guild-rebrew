#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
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
/* ADDRESS: GOLDDE 0x004e1e20 */
int gm_CollectFrequentCrimeTargets(int* ids, int* d, unsigned short k)
{
	int list[0x200];
	ENTITY_SLOT* e;
	char* p;

	int n;
	int m;
	int i;
	int j;
	int c;
	int v;
	int s;
	int t;
	int eid;

	n = 0;
	m = 0;
	for (i = 0; i < 0x20; i++) {
		ids[i] = -1;
		d[i] = 0;
	}
	memset(list, 0xff, 0x200 * 4);
	eid = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[k])->entity_id.s32;

	p = (char*) 0x99f804;
	for (; (int) p < (int) ((char*) 0x9a3804); p += 8) {
		if (*(int*) (p - 4) == eid) {
			s = FindStraftatIndexById(*(int*) p);
			if (s != -1 && ((Rec2d*) 0x9a3800)[s].x25 == 1) {
				list[m] = ((Rec2d*) 0x9a3800)[s].x16;
				m++;
			}
		}
	}
	i = 1;
	p = list;
	for (; i - 1 < 0x200; i++) {
		v = *(int*) p;
		if (v != -1) {
			c = 1;
			n++;
			*(int*) p = -1;
			for (j = i; j < 0x200; j++) {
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
					s = d[j];
					t = ids[j];
					ids[j] = ids[j - 1];
					d[j] = d[j - 1];
					ids[j - 1] = t;
					d[j - 1] = s;
				}
			}
		}
		p += 4;
	}
	return n <= 0x20 ? n : 0x20;
}
