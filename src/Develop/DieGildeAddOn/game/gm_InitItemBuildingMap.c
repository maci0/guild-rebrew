/* clang-format off */
#include <string.h>
#include "Develop/rebrew_types.h"
#include "Develop/rebrew_globals.h"
/* clang-format on */

extern int g_875380;
extern int g_87537c;
extern int g_875378;
extern int g_875388;
extern int g_875398;
extern int g_87539c;
extern int g_8753a0;
extern int g_87538c;
extern int g_875390;
extern int g_875384;
/* ADDRESS: GOLDDE 0x004fe370 */
/* ADDRESS: GOLD 0x004fe370 */
void gm_InitItemBuildingMap(void)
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
	memset((void*) 0x875360, 0, 0x64);
	for (n = 0; n < 0x2dc; n++) {
		((int*) 0x919f80)[n] = 0x58;
	}
	g_875380 = 0x2f;
	g_87537c = 0x32;
	g_875378 = 0x29;
	g_875388 = 0x21;
	g_875398 = 0x1e;
	g_87539c = 0x1f;
	g_8753a0 = 0x20;
	g_87538c = 0x17;
	g_875390 = 0x35;
	g_875384 = 0x14;
	prev = 0x58;
	i = 0;
	bld = (unsigned char*) g_entity_type_table;
	for (; i < 0x58; i++, bld += 0x24d) {
		type = bld[0];
		if (type != prev) {
			run = 0;
			prev = type;
			count = 0;
			if (i < 0x58) {
				for (j = i, r = bld; j < 0x58 && r[0] == type; j++, r += 0x24d) {
					count++;
				}
			}
		}
		else {
			run++;
		}
		k = 0;
		if (bld[0x22] > 0) {
			for (r = bld + 0x23; k < (int) bld[0x22]; k++, r += 2) {
				if (*(unsigned short*) r != 0xffff) {
					id = *(unsigned short*) r & 0x7fff;
					tgt = ((int*) 0x875360)[(unsigned char) g_item_def_table[id * 0x41 + 0x21]];
					kind = ((unsigned char*) g_entity_type_table)[tgt * 0x24d];
					cnt = 0;
					if (tgt < 0x58) {
						while (tgt + cnt < 0x58 && ((unsigned char*) g_entity_type_table)[(tgt + cnt) * 0x24d] == kind) {
							cnt++;
						}
					}
					tgt += cnt * run / count;
					if (tgt < ((int*) 0x919f80)[id]) {
						((int*) 0x919f80)[id] = tgt;
					}
				}
			}
		}
	}
	r = (unsigned char*) 0x919f80;
	t = (unsigned char*) g_item_def_table + 0x21;
	do {
		if (*(int*) r == 0x58) {
			*(int*) r = ((int*) 0x875360)[*t];
		}
		r += 4;
		t += 0x41;
	} while ((int) r < 0x919f80 + 0x2dc * 4);
}
