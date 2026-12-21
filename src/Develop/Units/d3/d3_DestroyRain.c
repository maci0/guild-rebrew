#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x00413d00 */
/* ADDRESS: GOLDTL 0x004154e0 */
/* ADDRESS: GOLDDETL 0x004138e0 */
/* ADDRESS: GOLDDE 0x00413d00 */
void d3_DestroyRain(char* rain)
{
	if (rain == 0) {
		return;
	}
	if (*(int*) (rain + 0x10) != 0) {
		m_FreeTracked((void*) *(int*) (rain + 0x10));
		*(int*) (rain + 0x10) = 0;
	}
	m_FreeTracked(rain);
}
