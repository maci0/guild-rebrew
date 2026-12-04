#include "Develop/Units/d2.v1/d2_gui.h"
extern void* d2_BackdropSurface;
extern int d2_BackdropResourceId;

void __cdecl d2_ClearBackdropResource(void);
int __cdecl d2_ResolveResourceEntry(int idx, void** out, int* out_idx);

/* ADDRESS: GOLDTL 0x00469e30 */
/* ADDRESS: GOLDDE 0x0045d750 */
void __cdecl d2_SetBackdropResource(int idx)
{
	if (d2_BackdropSurface) {
		d2_ClearBackdropResource();
	}
	d2_ResolveResourceEntry(idx, &d2_BackdropSurface, &d2_BackdropResourceId);
	d2_AddRefcount(d2_BackdropResourceId);
}
