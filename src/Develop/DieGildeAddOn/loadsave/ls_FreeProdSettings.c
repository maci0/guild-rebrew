#include "Develop/Units/m_alloc/hp_prod_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x005a8a70 */
/* ADDRESS: GOLDTL 0x005b1ef0 */
/* ADDRESS: GOLDDETL 0x005968f0 */
/* ADDRESS: GOLDDE 0x005a8920 */
void ls_FreeProdSettings(void)
{
	if (hp_ProdEntryList != 0) {
		ls_FreeProdNodes(hp_ProdEntryList);
	}
	hp_ProdEntryList = 0;
}
