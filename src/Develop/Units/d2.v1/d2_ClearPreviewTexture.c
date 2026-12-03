#include "Develop/Units/m_alloc/m_alloc.h"
extern int g_774a64;
#ifdef REBREW_GOLD
int __cdecl d2_DestroySurface(char* surface);
#endif



/* ADDRESS: GOLDDE 0x005a9f30 */
void __cdecl d2_ClearPreviewTexture(void)
{
#ifdef REBREW_GOLD
	if (*&g_774a64 != 0) {
		d2_DestroySurface((char*) *&g_774a64);
	}
	*&g_774a64 = 0;
#else
	if (*&g_774a64 != 0) {
		d2_ReleaseSurfaceGroup((void*) *&g_774a64, 0);
		*&g_774a64 = 0;
	}
#endif
}
