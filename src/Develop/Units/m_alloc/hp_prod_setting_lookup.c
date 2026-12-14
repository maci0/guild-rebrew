#include "Develop/DieGildeAddOn/loadsave/hp_prod_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern HP_PROD_ENTRY* hp_ProdEntryList;


/* ADDRESS: GOLD 0x005a8600 */
/* ADDRESS: GOLDTL 0x005b1a80 */
/* ADDRESS: GOLDDE 0x00596480 */
HP_PROD_ENTRY* hp_FindProdSettingNode(int key)
{
	HP_PROD_ENTRY* node;

	node = hp_ProdEntryList;
	while (node != 0) {
		if (node->id == key) {
			return node;
		}
		node = node->next;
	}
	return 0;
}

void hp_UpdateProdSetting(int a, char* o);


/* ADDRESS: GOLD 0x005a89a0 */
/* ADDRESS: GOLDTL 0x005b1e20 */
/* ADDRESS: GOLDDE 0x00596820 */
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
/* ADDRESS: GOLDDE 0x00596840 */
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
	rec = (int*) entry->recs;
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
