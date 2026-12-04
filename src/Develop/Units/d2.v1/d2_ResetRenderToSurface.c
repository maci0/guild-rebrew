#include "Develop/Units/d2.v1/d2_gui.h"
typedef void (__stdcall* f)(void*);


/* ADDRESS: GOLDDE 0x00469270 */
void __cdecl d2_ResetRenderToSurface(void)
{
	void* p;

	p = d2_RenderToSurface;
	if (p != 0) {
		(*(f) ((int*) *(int*) p)[0x20 / 4])(p);
	}
}
