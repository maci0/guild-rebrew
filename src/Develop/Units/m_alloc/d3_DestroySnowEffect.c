#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x004162c0 */
/* ADDRESS: GOLDDETL 0x004146c0 */
void d3_DestroySnowEffect(char* p)
{
	if (p == 0) {
		return;
	}
	d3_ReleaseTexture(*(int*) (p + 0x90));
	if (*(int*) (p + 0x38) != 0) {
		m_FreeTracked(*(void**) (p + 0x38));
		*(int*) (p + 0x38) = 0;
	}
	m_FreeTracked(p);
}
