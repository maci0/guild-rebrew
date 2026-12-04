
// d2_ClearRouteMarkerGroup — if([0x602a70]!=-1) d2_ClearRadioGroup(h); [0x602a70]=-1.

int __cdecl d2_ClearRadioGroup(int);

extern int d2_RouteRadioGroupId;
void __cdecl d2_ClearRouteMarkerGroup(void)
{
	int h;
	h = d2_RouteRadioGroupId;
	if (h != -1) {
		d2_ClearRadioGroup(h);
	}
	d2_RouteRadioGroupId = 0xffffffff;
}
