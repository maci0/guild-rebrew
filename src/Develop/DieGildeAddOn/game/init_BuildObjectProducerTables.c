#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#pragma pack(push, 1)
typedef struct OBJ_PRODUCER_PROTO {
	char kind;
	char pad1[0x20];
	unsigned char x21;
	char pad22[0x41 - 0x22];
} OBJ_PRODUCER_PROTO;
/* SIZE 0x41 */

typedef struct BLD_PRODUCER_PROTO {
	unsigned char kind;
	char pad1[0x22 - 1];
	unsigned char n;
	unsigned short items[0x100];
} BLD_PRODUCER_PROTO;
/* SIZE 0x24d */
#pragma pack(pop)

extern unsigned char* lpGebaeudePROT;
extern char* lpObjektePROT;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4ec550: addresses read from its body (D18) */
#define ADDR_8F9480 0x8a1520
#define ADDR_99E0A0 0x946140
#else
#define ADDR_8F9480 0x8f9480
#define ADDR_99E0A0 0x99e0a0
#endif
/* ADDRESS: GOLDTL 0x00500e40 */
/* ADDRESS: GOLDDE 0x004ec550 */
void __cdecl init_BuildObjectProducerTables(void)
{
	int kind;
	int i;
	int k;
	int prev;
	unsigned char* bld;
	int count;
	int run;
	int type;
	int j;
	unsigned char* r;
	unsigned char* t;
	int id;
	int tgt;
	int cnt;
	int n;

	memset((void*) ADDR_8F9480, 0, 0x64);
	run = 0;
	count = 0;
	i = 0;
	for (n = 0; n < 0x2dc; n++) {
		((int*) ADDR_99E0A0)[n] = 0x58;
	}
	bld = (unsigned char*) lpGebaeudePROT;
	((int*) ADDR_8F9480)[8] = 0x2f;
	((int*) ADDR_8F9480)[7] = 0x32;
	((int*) ADDR_8F9480)[6] = 0x29;
	((int*) ADDR_8F9480)[10] = 0x21;
	((int*) ADDR_8F9480)[14] = 0x1e;
	((int*) ADDR_8F9480)[15] = 0x1f;
	((int*) ADDR_8F9480)[16] = 0x20;
	((int*) ADDR_8F9480)[11] = 0x17;
	((int*) ADDR_8F9480)[12] = 0x35;
	((int*) ADDR_8F9480)[9] = 0x14;
	prev = 0x58;
	do {
		type = ((BUILDING_PROTOTYPE*)bld)->category;
		if (type != prev) {
			run = 0;
			count = 0;
			prev = type;
			if (i < 0x58) {
				j = i;
				r = bld;
				do {
					if (((BUILDING_PROTOTYPE*)r)->category != type) {
						break;
					}
					count++;
					j++;
					r += 0x24d;
				} while (j < 0x58);
			}
		}
		else {
			run++;
		}
		k = 0;
		if (((BUILDING_PROTOTYPE*)bld)->component_count > 0) {
			r = bld + 0x23;
			do {
				if (*(unsigned short*) r != 0xffff) {
					id = *(unsigned short*) r & 0x7fff;
					tgt = ((int*) ADDR_8F9480)[((OBJECT_PROTOTYPE*) lpObjektePROT)[id].subtype];
					t = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[tgt];
					kind = ((BUILDING_PROTOTYPE*)t)->category;
					cnt = 0;
					j = tgt;
					if (tgt < 0x58) {
						do {
							if (((BUILDING_PROTOTYPE*)t)->category != kind) {
								break;
							}
							cnt++;
							j++;
							t += 0x24d;
						} while (j < 0x58);
					}
					tgt += cnt * run / count;
					if (tgt < ((int*) ADDR_99E0A0)[id]) {
						((int*) ADDR_99E0A0)[id] = tgt;
					}
				}
				k++;
				r += 2;
			} while (k < (int) ((BUILDING_PROTOTYPE*)bld)->component_count);
		}
		bld += 0x24d;
		i++;
	} while (i < 0x58);
	r = (unsigned char*) ADDR_99E0A0;
	t = (unsigned char*) lpObjektePROT + 0x21;
	do {
		if (*(int*) r == 0x58) {
			*(int*) r = ((int*) ADDR_8F9480)[*t];
		}
		r += 4;
		t += 0x41;
	} while ((int) r < ADDR_99E0A0 + 0x2dc * 4);
}
