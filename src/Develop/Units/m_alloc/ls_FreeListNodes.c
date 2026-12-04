#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDE 0x00596360 */
void ls_FreeListNodes(void* p)
{
	void* q;

	q = *(void**) ((char*) p + 0x48);
	if (q != 0) {
		ls_FreeListNodes(q);
	}
	m_FreeTracked(p);
}
