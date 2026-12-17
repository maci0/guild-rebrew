/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef int(__stdcall* D2_COM_RELEASE_FN)(void*);

extern unsigned long d3_LastReleaseRefCount;

/* ADDRESS: GOLDDETL 0x00469240 */
void d2_ReleaseRenderToSurface(void)
{
	void* p;

	p = d2_RenderToSurface;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D2_COM_RELEASE_FN) ((int*) *(int*) p)[2])(p);
		*(int*) &d2_RenderToSurface = 0;
	}
}
