


/* SIZE 0x15 */
typedef struct {
	char key;
	char rest[0x14];
} HP_PROD_LOOKUP_ENTRY;

extern HP_PROD_LOOKUP_ENTRY hp_SpecialProdEntries[];
#include "Develop/client_types.h"
extern GM_RECIPE_ENTRY gm_RecipeTable[37];

/* ADDRESS: GOLD 0x005a8620 */
/* ADDRESS: GOLDTL 0x005b1aa0 */
/* ADDRESS: GOLDDE 0x005964a0 */
HP_PROD_LOOKUP_ENTRY* hp_LookupProdEntry(char* c)
{
	int i;

	if (*c == 0x20 || *c == 0x1e || *c == 0x1f) {
		for (i = 0; i < 3; i++) {
			if (hp_SpecialProdEntries[i].key == *c) {
				return &hp_SpecialProdEntries[i];
			}
		}
	}
	for (i = 0; i < 37; i++) {
		if (((HP_PROD_LOOKUP_ENTRY*)gm_RecipeTable)[i].key == *c) {
			return &((HP_PROD_LOOKUP_ENTRY*)gm_RecipeTable)[i];
		}
	}
	return 0;
}
