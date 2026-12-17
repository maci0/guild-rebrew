/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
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

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4ec550: addresses read from its body (D18) */
#define ADDR_8F9480 0x8a1520
#define ADDR_99E0A0 0x946140
#else
#define ADDR_8F9480 0x8f9480
#define ADDR_99E0A0 0x99e0a0
#endif
/* ADDRESS: GOLDTL 0x00500e40 */
/* ADDRESS: GOLDDETL 0x004ec550 */
void init_BuildObjectProducerTables(void)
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
	for (n = 0; n < 0x2dc; n++) {
		((int*) ADDR_99E0A0)[n] = 0x58;
	}
	bld = lpGebaeudePROT;
	run = 0;
	count = 0;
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
	i = 0;
	prev = 0x58;
	for (; i < 0x58; i++, bld += 0x24d) {
		type = ((BUILDING_PROTOTYPE*) bld)->category;
		if (type != prev) {
			run = 0;
			prev = type;
			count = 0;
			if (i < 0x58) {
				for (j = i, r = bld; j < 0x58 && ((BUILDING_PROTOTYPE*) r)->category == type; j++, r += 0x24d) {
					count++;
				}
			}
		}
		else {
			run++;
		}
		k = 0;
		if (((BUILDING_PROTOTYPE*) bld)->component_count > 0) {
			for (r = bld + 0x23; k < (int) ((BUILDING_PROTOTYPE*) bld)->component_count; k++, r += 2) {
				if (*(unsigned short*) r != 0xffff) {
					id = *(unsigned short*) r & 0x7fff;
					tgt = ((int*) ADDR_8F9480)[((OBJECT_PROTOTYPE*) lpObjektePROT)[id].subtype];
					kind = ((BUILDING_PROTOTYPE*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[tgt])->category;
					cnt = 0;
					if (tgt < 0x58) {
						t = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[tgt];
						for (j = tgt; j < 0x58 && ((BUILDING_PROTOTYPE*) t)->category == kind; j++, t += 0x24d) {
							cnt++;
						}
					}
					tgt += cnt * run / count;
					if (tgt < ((int*) ADDR_99E0A0)[id]) {
						((int*) ADDR_99E0A0)[id] = tgt;
					}
				}
			}
		}
	}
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
