/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char gm_RelationDeltaMatrix[0x300][0x300];
/* clang-format on */

extern int g_8f94a0;
extern int g_8f949c;
extern int g_8f9498;
extern int g_8f94a8;
extern int g_8f94b8;
extern int g_8f94bc;
extern int g_8f94c0;
extern int g_8f94ac;
extern int g_8f94b0;
extern int g_8f94a4;

#define ADDR_8F9480 ((int) gm_EntityRelationMatrix + 0x90000)
#define ADDR_99E0A0 ((int) gm_RelationDeltaMatrix + 0x90000)

typedef struct BLD_PROTO_24D {
	unsigned char kind;
	unsigned char pad_001[0x21];
	unsigned char component_count;
	unsigned char pad_023[0x24d - 0x23];
} BLD_PROTO_24D;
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

	run = 0;
	count = 0;
	memset((void*) ADDR_8F9480, 0, 0x64);
	for (n = 0; n < 0x2dc; n++) {
		((int*) ADDR_99E0A0)[n] = 0x58;
	}
	g_8f94a0 = 0x2f;
	g_8f949c = 0x32;
	g_8f9498 = 0x29;
	g_8f94a8 = 0x21;
	g_8f94b8 = 0x1e;
	g_8f94bc = 0x1f;
	g_8f94c0 = 0x20;
	g_8f94ac = 0x17;
	g_8f94b0 = 0x35;
	g_8f94a4 = 0x14;
	prev = 0x58;
	i = 0;
	bld = lpGebaeudePROT;
	for (; i < 0x58; i++, bld += 0x24d) {
		type = ((BLD_PROTO_24D*) bld)->kind;
		if (type != prev) {
			run = 0;
			prev = type;
			count = 0;
			if (i < 0x58) {
				for (j = i, r = bld; j < 0x58 && ((BLD_PROTO_24D*) r)->kind == type; j++, r += 0x24d) {
					count++;
				}
			}
		}
		else {
			run++;
		}
		k = 0;
		if (((BLD_PROTO_24D*) bld)->component_count > 0) {
			for (r = bld + 0x23; k < (int) ((BLD_PROTO_24D*) bld)->component_count; k++, r += 2) {
				if (*(unsigned short*) r != 0xffff) {
					id = *(unsigned short*) r & 0x7fff;
					tgt = ((int*) ADDR_8F9480)[((unsigned char*) lpObjektePROT)[id * 0x41 + 0x21]];
					kind = ((BLD_PROTO_24D*) lpGebaeudePROT)[tgt].kind;
					cnt = 0;
					if (tgt < 0x58) {
						while (tgt + cnt < 0x58 && ((BLD_PROTO_24D*) lpGebaeudePROT)[tgt + cnt].kind == kind) {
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
