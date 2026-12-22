#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x0045da90 */
/* ADDRESS: GOLDDE 0x0045daa0 */
void d3_FreeSkyDome(char* owner)
{
	char* node;
	if (owner == 0) {
		return;
	}
	while ((node = *(char**) (owner + 0xac0)) != 0) {
		d3_RemoveSkyLayer(owner, node);
	}
	m_FreeTracked(owner);
}
