/* ch_AllocMap: e=m_alloc(0x14, 0x5f1a48); *(int*)(e+0x10)=a; return e. */

#include "Develop/Units/m_alloc/m_alloc.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00407690 */
/* ADDRESS: GOLDDE 0x00407690 */
int ch_AllocMap(int mapValue)
{
	char* e;
	e = m_alloc(0x14, (void*) "ch_map");
	*(int*) (e + 0x10) = mapValue;
	return (int) e;
}
#else
/* ADDRESS: GOLDTL 0x00408220 */
/* ADDRESS: GOLDDETL 0x004073c0 */
int ch_AllocMap(int mapValue)
{
	void* p;

	p = m_alloc(0x14, "ch_map");
	*(int*) ((char*) p + 0x10) = mapValue;
	return (int) p;
}
#endif
