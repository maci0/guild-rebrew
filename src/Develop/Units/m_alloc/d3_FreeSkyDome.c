#include "Develop/Units/m_alloc/m_alloc.h"
void d3_RemoveSkyLayer(void*, void*);
void d3_ReleaseSkyDomeBuffers(void*);

/* ADDRESS: GOLDTL 0x00459b40 */
/* ADDRESS: GOLDDETL 0x0044f300 */
void d3_FreeSkyDome(char* p)
{
	if (p == 0) {
		return;
	}
	while (*(void**) (p + 0x24) != 0) {
		d3_RemoveSkyLayer(p, *(void**) (p + 0x24));
	}
	d3_ReleaseSkyDomeBuffers(p);
	m_FreeTracked(p);
}
