#ifdef REBREW_GOLD
void d3_ReleaseStockModel(int);

/* ADDRESS: GOLD 0x0044e2c0 */
/* ADDRESS: GOLDDE 0x0044e2c0 */
void d3_ReleaseModelIfUsed(int a)
{
	if (a != 0 && *(int*) (a + 0x1dc) > 0) {
		d3_ReleaseStockModel(a);
	}
}
#else
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDETL 0x004428e0 */
void d3_ReleaseModelIfUsed(char* p)
{
	if (p == 0) {
		return;
	}
	if (*(int*) (p + 0x1e0) <= 0) {
		return;
	}
	d3_ReleaseAGFMesh(p);
}
#endif
