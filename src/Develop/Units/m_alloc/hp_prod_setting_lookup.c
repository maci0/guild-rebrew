/* Preserve the translation unit’s established header order. */
/* clang-format off */
#include "Develop/Units/m_alloc/hp_prod_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

int hp_FindProdSetting(int);

/* ADDRESS: GOLD 0x005a8600 */
/* ADDRESS: GOLDTL 0x005b1a80 */
/* ADDRESS: GOLDDETL 0x00596480 */
/* ADDRESS: GOLDDE 0x005a84b0 */
HP_PROD_ENTRY* hp_FindProdSettingNode(int key)
{
	HP_PROD_ENTRY* node;

	node = hp_ProdEntryList;
	while (node != 0) {
		if (node->entity_id == key) {
			return node;
		}
		node = node->next;
	}
	return 0;
}

/* ADDRESS: GOLD 0x005a8810 */
/* ADDRESS: GOLDTL 0x005b1c90 */
/* ADDRESS: GOLDDETL 0x00596690 */
/* ADDRESS: GOLDDE 0x005a86c0 */
int hp_RemoveProdEntry(int id)
{
	HP_PROD_ENTRY* prev;
	HP_PROD_ENTRY* node;

	prev = 0;
	for (node = hp_ProdEntryList; node != 0; node = node->next) {
		if (node->entity_id == id) {
			break;
		}
		prev = node;
	}
	if (node == 0) {
		return -1;
	}
	if (prev != 0) {
		prev->next = node->next;
	}
	else {
		hp_ProdEntryList = node->next;
	}
	m_FreeTracked(node);
	return 0;
}

void hp_UpdateProdSetting(int a, char* o);

/* ADDRESS: GOLD 0x005a89a0 */
/* ADDRESS: GOLDTL 0x005b1e20 */
/* ADDRESS: GOLDDETL 0x00596820 */
/* ADDRESS: GOLDDE 0x005a8850 */
void hp_SyncProdSetting(char* p)
{
	HP_PROD_ENTRY* entry;

	entry = hp_FindProdSettingNode(*(int*) (p + 1));
	if (entry != 0) {
		hp_UpdateProdSetting((int) p, (char*) entry);
	}
}

/* ADDRESS: GOLD 0x005a89c0 */
/* ADDRESS: GOLDTL 0x005b1e40 */
/* ADDRESS: GOLDDETL 0x00596840 */
/* ADDRESS: GOLDDE 0x005a8870 */
int hp_PickWeightedProdItem(char* p)
{
	HP_PROD_ENTRY* entry;
	int thr;
	int k;
	int res;
	int sum;
	int* rec;

	entry = hp_FindProdSettingNode(*(int*) (p + 1));
	if (entry == 0) {
		return 0;
	}
	thr = (gm_NextLCGFloat((char*) entry) * flt_100_0);
	k = 0;
	res = 0;
	sum = 0;
	rec = (int*) entry->product_shares;
	for (; k < 7; k++, rec += 2) {
		if (res != 0) {
			break;
		}
		if (rec[0] != 0) {
			sum += *(unsigned char*) (rec + 1);
			if (*(unsigned char*) (rec + 1) != 0 && thr < sum) {
				res = rec[0];
			}
		}
	}
	return res;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005b1eb0 */
/* ADDRESS: GOLDDETL 0x005968b0 */
float hp_GetProdSellPriceFactor(BUILDING_RECORD* a)
{
	int p;
	p = hp_FindProdSetting(a->entity_id.s32);
	if (p != 0) {
		return *(float*) (p + 0x38);
	}
	return flt_1_0;
}
#endif
