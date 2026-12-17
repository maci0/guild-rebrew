#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDETL 0x004428e0 */
void gv_SpawnIfPending(char* p)
{
	if (p == 0) {
		return;
	}
	if (*(int*) (p + 0x1e0) <= 0) {
		return;
	}
	d3_ReleaseAGFMesh(p);
}
