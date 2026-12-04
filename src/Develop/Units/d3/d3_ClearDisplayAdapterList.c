#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned int d3_DisplayAdapterCount;


/* ADDRESS: GOLDDE 0x00417fe0 */
void __cdecl d3_ClearDisplayAdapterList(void)
{
	while (*&d3_DisplayAdapterCount > 0) {
		d3_RemoveDisplayAdapter(0);
	}
}
