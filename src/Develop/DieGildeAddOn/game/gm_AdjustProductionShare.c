#include "Develop/Units/m_alloc/hp_prod_entry.h"
#include "Develop/Units/m_alloc/hp_prod_node.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
/* ADDRESS: GOLDTL 0x005b1ce0 */
/* ADDRESS: GOLDDETL 0x005966e0 */
/* ADDRESS: GOLDDE 0x005a8710 */
void gm_AdjustProductionShare(char* building, int entryKey, unsigned char requestedShare)
{
	char* p;
	int used;
	int avail;
	int i;
	int idx;
	int cur;
	int delta;
	int step;

	p = (char*) hp_FindProdSettingNode(*(int*) (building + 1));
	avail = 100;
	if (entryKey == 0) {
		return;
	}
	used = 0;
	for (i = 0; i < 7; i++) {
		if (*(int*) (p + 0xc + i * 8) != 0) {
			used++;
		}
	}
	for (i = 0; i < 7; i++) {
		if (*(int*) (p + 0xc + i * 8) != 0 && ((HP_PROD_ENTRY*) p)->product_shares[i].is_locked != 0) {
			avail -= *(unsigned char*) (p + 0x10 + i * 8);
			used--;
		}
	}
	if ((int) requestedShare > avail || used < 2) {
		return;
	}
	for (idx = 0; idx < 7; idx++) {
		if (*(int*) (p + 0xc + idx * 8) == entryKey && requestedShare != *(unsigned char*) (p + 0x10 + idx * 8)) {
			goto found;
		}
	}
	return;
found:
	step = *(unsigned char*) (p + 0x10 + idx * 8) < requestedShare ? -1 : 1;
	delta = abs(*(unsigned char*) (p + 0x10 + idx * 8) - requestedShare);
	cur = ((HP_PROD_NODE*) p)->share_adjust_cursor;
	while (delta != 0) {
		if (idx != cur && *(int*) (p + 0xc + cur * 8) != 0 &&
			((HP_PROD_ENTRY*) p)->product_shares[cur].is_locked == 0) {
			if (*(unsigned char*) (p + 0x10 + cur * 8) + step > -1 &&
				*(unsigned char*) (p + 0x10 + cur * 8) + step < avail + 1) {
				*(unsigned char*) (p + 0x10 + cur * 8) += (unsigned char) step;
				delta--;
			}
		}
		cur = (cur + 1) % 7;
	}
	*(unsigned char*) (p + 0x10 + idx * 8) = requestedShare;
	((HP_PROD_NODE*) p)->share_adjust_cursor = cur;
}
