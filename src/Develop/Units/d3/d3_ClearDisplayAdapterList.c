#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned int g_6b5de8;


/* ADDRESS: GOLDDE 0x00417fe0 */
void __cdecl d3_ClearDisplayAdapterList(void)
{
	while (*&g_6b5de8 > 0) {
		d3_RemoveDisplayAdapter(0);
	}
}
