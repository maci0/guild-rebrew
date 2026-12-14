#include "Develop/DieGildeAddOn/loadsave/hp_prod_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"


extern HP_PROD_ENTRY* hp_ProdEntryList;

/* ADDRESS: GOLD 0x005a8810 */
/* ADDRESS: GOLDTL 0x005b1c90 */
/* ADDRESS: GOLDDE 0x00596690 */
int hp_RemoveProdEntry(int id)
{
	HP_PROD_ENTRY* prev;
	HP_PROD_ENTRY* node;

	prev = 0;
	for (node = hp_ProdEntryList; node != 0; node = node->next) {
		if (node->id == id) {
			break;
		}
		prev = node;
	}
	if (node == 0) {
		return -1;
	}
	if (prev != 0) {
		prev->next = node->next;
	} else {
		hp_ProdEntryList = node->next;
	}
	m_FreeTracked(node);
	return 0;
}
