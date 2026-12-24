#include "Develop/Units/m_alloc/hp_prod_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

/* ADDRESS: GOLD 0x005a84e0 */
/* ADDRESS: GOLDTL 0x005b1960 */
/* ADDRESS: GOLDDETL 0x00596360 */
/* ADDRESS: GOLDDE 0x005a8390 */
void ls_FreeProdNodes(HP_PROD_ENTRY* node)
{
	HP_PROD_ENTRY* next;

	next = node->next;
	if (next != 0) {
		ls_FreeProdNodes(next);
	}
	m_FreeTracked(node);
}

/* SIZE 0x44 */
typedef struct {
	char pad0[0xc];
	HP_PROD_SHARE product_shares[7];
} HP_PROD_SETTING;

/* SIZE 0x15 */
typedef struct {
	char key;
	char rest[0x14];
} HP_PROD_LOOKUP_ENTRY;

const GM_RECIPE_ENTRY hp_SpecialProdEntries[3] = {
	{31, {461, 462, 463}},
	{32, {464, 465, 466, 467}},
	{30, {458, 459, 460}},
};
extern GM_RECIPE_ENTRY gm_RecipeTable[37];

HP_PROD_LOOKUP_ENTRY* hp_LookupProdEntry(char*);

/* ADDRESS: GOLD 0x005a8500 */
/* ADDRESS: GOLDTL 0x005b1980 */
/* ADDRESS: GOLDDETL 0x00596380 */
/* ADDRESS: GOLDDE 0x005a83b0 */
void hp_UpdateProdSetting(int building, HP_PROD_SETTING* setting)
{
	unsigned char* prod_entry;
	unsigned short* prod_ids;
	int n;
	int k;
	int found;
	unsigned int id;
	unsigned int total;
	int cnt;
	int rem;
	int step;
	int j;

	prod_entry = (unsigned char*) hp_LookupProdEntry((char*) building);
	if (prod_entry == 0) {
		return;
	}
	prod_ids = (unsigned short*) (prod_entry + 1);
	for (n = 0; n < 10; n++, prod_ids++) {
		if (*prod_ids != 0) {
			found = 0;
			id = *prod_ids;
			for (k = 0; k < 7; k++) {
				if (*prod_ids == setting->product_shares[k].product_id) {
					found = 1;
				}
			}
			if (!found) {
				for (k = 0; k < 7; k++) {
					if (setting->product_shares[k].product_id == 0) {
						setting->product_shares[k].product_id = id;
						setting->product_shares[k].product_share_percent = 0xe;
						break;
					}
				}
			}
		}
	}
	total = 0;
	cnt = 0;
	for (k = 0; k < 7; k++) {
		if (setting->product_shares[k].product_id != 0) {
			cnt++;
			total += setting->product_shares[k].product_share_percent;
		}
	}
	if (total == 100) {
		return;
	}
	if (total > 100) {
		rem = total - 100;
		step = -1;
	}
	else {
		rem = 100 - total;
		step = 1;
	}
	for (j = 0; rem != 0 && cnt != 0; j = (j + 1) % 7) {
		if (setting->product_shares[j].product_id != 0) {
			if (setting->product_shares[j].product_share_percent + step > -1 &&
				setting->product_shares[j].product_share_percent + step < 101) {
				setting->product_shares[j].product_share_percent += step;
				rem--;
			}
		}
	}
}

/* ADDRESS: GOLD 0x005a8620 */
/* ADDRESS: GOLDTL 0x005b1aa0 */
/* ADDRESS: GOLDDETL 0x005964a0 */
/* ADDRESS: GOLDDE 0x005a84d0 */
HP_PROD_LOOKUP_ENTRY* hp_LookupProdEntry(char* c)
{
	int i;

	if (*c == 0x20 || *c == 0x1e || *c == 0x1f) {
		for (i = 0; i < 3; i++) {
			if (((HP_PROD_LOOKUP_ENTRY*) hp_SpecialProdEntries)[i].key == *c) {
				return &((HP_PROD_LOOKUP_ENTRY*) hp_SpecialProdEntries)[i];
			}
		}
	}
	for (i = 0; i < 37; i++) {
		if (((HP_PROD_LOOKUP_ENTRY*) gm_RecipeTable)[i].key == *c) {
			return &((HP_PROD_LOOKUP_ENTRY*) gm_RecipeTable)[i];
		}
	}
	return 0;
}
