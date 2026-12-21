#include "Develop/Units/m_alloc/hp_prod_entry.h"
#include "Develop/Units/m_alloc/hp_prod_node.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* ADDRESS: GOLD 0x005a8a50 */
/* ADDRESS: GOLDTL 0x005b1ed0 */
/* ADDRESS: GOLDDETL 0x005968d0 */
/* ADDRESS: GOLDDE 0x005a8900 */
void hp_SetProdSettingScale(char* entity, int scaleBits)
{
	char* setting;

	setting = (char*) hp_FindProdSettingNode(*(int*) (entity + 1));
	if (setting != 0) {
		((HP_PROD_NODE*) setting)->sell_price_factor.s32 = scaleBits;
	}
}
