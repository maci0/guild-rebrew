#include "Develop/DieGildeAddOn/loadsave/hp_prod_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"

extern HP_PROD_ENTRY* hp_ProdEntryList;

/* ADDRESS: GOLD 0x005a8a70 */
/* ADDRESS: GOLDTL 0x005b1ef0 */
/* ADDRESS: GOLDDE 0x005968f0 */
void ls_FreeList774a78(void)
{
	if (hp_ProdEntryList != 0) {
		ls_FreeListNodes(hp_ProdEntryList);
	}
	hp_ProdEntryList = 0;
}
