#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x00403df0 */
/* ADDRESS: GOLD 0x004035f0 */
/* ADDRESS: GOLDDETL 0x00403320 */
/* ADDRESS: GOLDDE 0x004035f0 */
void ch_FreeAuxData(char* p)
{
	if (*(void**) (p + 0x124) != 0) {
		m_FreeTracked(*(void**) (p + 0x124));
		*(void**) (p + 0x124) = 0;
	}
}
