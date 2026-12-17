#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x00408240 */
/* ADDRESS: GOLDDETL 0x004073e0 */
void ch_FreeMap(int allocation)
{
	m_FreeTracked((void*) allocation);
}
