
// d2_ClearRouteMarkerGroup — if([0x602a70]!=-1) d2_ClearRadioGroup(h); [0x602a70]=-1.

int d2_ClearRadioGroup(int);

extern int g_6816d8;
void d2_ClearRouteMarkerGroup(void)
{
	int h;
	h = g_6816d8;
	if (h != -1) {
		d2_ClearRadioGroup(h);
	}
	g_6816d8 = 0xffffffff;
}
