/* clang-format off */
#include <string.h>
#include "Develop/rebrew_types.h"
#include "Develop/rebrew_globals.h"
/* clang-format on */

/* DATA TODO: native .data tables 0x875360 (25 dwords, item kind to building
 * index), 0x919f80 (732 dwords, per item best building index). */
#define KIND_BUILDING ((int*) 0x875360)
#define ITEM_BEST ((int*) 0x919f80)
#define BUILDING_COUNT 0x58
#define BUILDING_STRIDE 0x24d
#define ITEM_STRIDE 0x41
#define ITEM_COUNT 0x2dc

/* Builds the item to building assignment tables. */
/* ADDRESS: GOLD 0x004fe370 */
/* ADDRESS: GOLDDE 0x004fe370 */
void gm_InitItemBuildingMap(void)
{
	unsigned char* p;
	unsigned char* q;
	int i;
	int j;
	int k;
	int last;
	int pos;
	int run;
	int key;
	int key2;
	int base;
	int idx;
	unsigned short id;
	unsigned short* ids;

	memset(KIND_BUILDING, 0, 25 * sizeof(int));
	for (i = 0; i < ITEM_COUNT; i++) {
		ITEM_BEST[i] = BUILDING_COUNT;
	}
	p = (unsigned char*) g_entity_type_table;
	pos = 0;
	run = 0;
	KIND_BUILDING[8] = 0x2f;
	KIND_BUILDING[7] = 0x32;
	KIND_BUILDING[6] = 0x29;
	KIND_BUILDING[10] = 0x21;
	KIND_BUILDING[14] = 0x1e;
	KIND_BUILDING[15] = 0x1f;
	KIND_BUILDING[16] = 0x20;
	KIND_BUILDING[11] = 0x17;
	KIND_BUILDING[12] = 0x35;
	KIND_BUILDING[9] = 0x14;
	last = BUILDING_COUNT;
	pos = 0;
	for (i = 0; i < BUILDING_COUNT; i++, p += BUILDING_STRIDE) {
		key = p[0];
		if (key != last) {
			pos = 0;
			last = key;
			run = 0;
			if (i < BUILDING_COUNT) {
				for (j = i, q = p; j < BUILDING_COUNT && q[0] == key; q += BUILDING_STRIDE, run++, j++)
					;
			}
		}
		else {
			pos++;
		}
		ids = (unsigned short*) (p + 0x23);
		for (k = 0; k < p[0x22]; k++, ids++) {
			id = *ids;
			if (id == 0xffff) {
				continue;
			}
			idx = id & 0x7fff;
			base = KIND_BUILDING[(unsigned char) g_item_def_table[idx * ITEM_STRIDE + 0x21]];
			key2 = ((unsigned char*) g_entity_type_table + base * BUILDING_STRIDE)[0];
			key = 0;
			if (base < BUILDING_COUNT) {
				for (j = base, q = (unsigned char*) g_entity_type_table + base * BUILDING_STRIDE;
					 j < BUILDING_COUNT && q[0] == key2;
					 key++, j++, q += BUILDING_STRIDE)
					;
			}
			base += key * pos / run;
			if (base < ITEM_BEST[idx]) {
				ITEM_BEST[idx] = base;
			}
		}
	}
	p = (unsigned char*) ITEM_BEST;
	q = (unsigned char*) g_item_def_table + 0x21;
	while ((int) p < (int) ITEM_BEST + ITEM_COUNT * sizeof(int)) {
		if (((int*) p)[0] == BUILDING_COUNT) {
			((int*) p)[0] = KIND_BUILDING[(unsigned char) *q];
		}
		p += sizeof(int);
		q += ITEM_STRIDE;
	}
}
