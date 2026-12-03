#include "Develop/Units/m_alloc/m_alloc.h"
extern int g_774a64;



/* ADDRESS: GOLDDE 0x005a9f30 */
void __cdecl d2_ClearPreviewTexture(void)
{
	if (*&g_774a64 != 0) {
		d2_ReleaseSurfaceGroup((void*) *&g_774a64, 0);
		*&g_774a64 = 0;
	}
}
