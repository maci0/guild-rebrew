#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLD 0x0050d6a0 */
/* ADDRESS: GOLDTL 0x00510b40 */
/* ADDRESS: GOLDDETL 0x004fb810 */
/* ADDRESS: GOLDDE 0x0050d6a0 */
void d3_InheritSceneNodeData(D3_OBJECT* n)
{
	D3_OBJECT* cur;

	cur = n->eltern;
	while (*(void**) n->unbekannt_nach_kinder == 0 && cur != 0) {
		*(void**) n->unbekannt_nach_kinder = *(void**) cur->unbekannt_nach_kinder;
		cur = cur->eltern;
	}
}
