#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void d3_UnlockSurfaceHandle(void* s);

/* ADDRESS: GOLD 0x00478fb0 */
/* ADDRESS: GOLDDE 0x00478fc0 */
int d2_ReleaseSurface(char* surface)
{
	if (surface == 0) {
		return 0;
	}
	if (*(int*) (surface + 0x34) != 0) {
		d3_UnlockSurfaceHandle(surface);
	}
	if (*(int*) (surface + 0x38) == 0) {
		if (*(void**) (surface + 0x1c) != 0) {
			m_FreeTracked(*(void**) (surface + 0x1c));
			*(void**) (surface + 0x1c) = 0;
		}
		if (*(void**) (surface + 0x20) != 0) {
			dd_ReleaseSurface(*(void**) (surface + 0x20));
		}
	}
	m_FreeTracked(surface);
	return 1;
}
