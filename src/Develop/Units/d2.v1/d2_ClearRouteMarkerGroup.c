#include "Develop/Units/d2.v1/d2_route_state.h"

/* d2_ClearRouteMarkerGroup -- if([0x602a70]!=-1) d2_ClearRadioGroup(h); [0x602a70]=-1. */

int d2_ClearRadioGroup(int);

void d2_ClearRouteMarkerGroup(void)
{
	int h;
	h = d2_RouteRadioGroupId;
	if (h != -1) {
		d2_ClearRadioGroup(h);
	}
	d2_RouteRadioGroupId = 0xffffffff;
}
