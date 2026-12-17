/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern unsigned int d3_DisplayAdapterCount;

/* ADDRESS: GOLDDETL 0x00417fe0 */
void d3_ClearDisplayAdapterList(void)
{
	while (*&d3_DisplayAdapterCount > 0) {
		d3_RemoveDisplayAdapter(0);
	}
}
