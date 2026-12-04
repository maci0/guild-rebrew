#include "Develop/Units/m_alloc/m_alloc.h"
extern char * tp_SoundSources;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004176f0 */
void __cdecl d3_FreeBuffer6b5d08(void)
{
	int h;
	h = *(int*) &tp_SoundSources;
	if (h != 0) {
		m_FreeTracked((void*) h);
	}
	*(int*) &tp_SoundSources = 0;
}
#else
/* ADDRESS: GOLDTL 0x00418c60 */
/* ADDRESS: GOLDDE 0x004169f0 */
void __cdecl d3_FreeBuffer6b5d08(void)
{
	if (*(int*) &tp_SoundSources != 0) {
		m_FreeTracked((void*) *(int*) &tp_SoundSources);
	}
	*(int*) &tp_SoundSources = 0;
}
#endif
