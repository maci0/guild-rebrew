#include "Develop/Units/d3/d3_object.h"
void __cdecl fcn_00468e20(void);
int __cdecl d2_LockSurface(int);
void __cdecl fcn_0046d3c0(void);
void __cdecl RunBidirectionalPathSearch(void);

extern int d2_ScreenSurface;
/* ADDRESS: GOLD 0x0046e140 */
void __cdecl d2_UpdateUiAndPresent(void)
{
	fcn_00468e20();
	if (d2_LockSurface(d2_ScreenSurface) != 0) {
		fcn_0046d3c0();
		d3_UnlockSurfaceHandle(*(void**) &d2_ScreenSurface);
		RunBidirectionalPathSearch();
	}
}
