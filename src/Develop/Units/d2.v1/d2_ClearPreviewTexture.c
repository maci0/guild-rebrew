#include "Develop/Units/m_alloc/m_alloc.h"
extern char g_774a64[];



/* ADDRESS: GOLDDE 0x005a9f30 */
void __cdecl d2_ClearPreviewTexture(void)
{
	if (*(int*) &g_774a64 != 0) {
		d2_ReleaseSurfaceGroup((void*) *(int*) &g_774a64, 0);
		*(int*) &g_774a64 = 0;
	}
}
