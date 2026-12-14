#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/loadsave/hp_prod_entry.h"

/* ADDRESS: GOLD 0x005a84e0 */
/* ADDRESS: GOLDTL 0x005b1960 */
/* ADDRESS: GOLDDE 0x00596360 */
void ls_FreeListNodes(HP_PROD_ENTRY* node)
{
	HP_PROD_ENTRY* next;

	next = node->next;
	if (next != 0) {
		ls_FreeListNodes(next);
	}
	m_FreeTracked(node);
}
