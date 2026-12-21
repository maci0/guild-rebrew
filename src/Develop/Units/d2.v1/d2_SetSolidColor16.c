/* d2_SetSolidColor16 -- r=d3_PackSurfaceRgb(a,b,c); [0xf8a638] = (r<<16)|r. */

extern unsigned int shp_FillColor32;

int d3_PackSurfaceRgb(int, int, int);

/* ADDRESS: GOLDDE 0x0047ca10 */
void d2_SetSolidColor16(int a, int b, int c)
{
	int r;
	r = d3_PackSurfaceRgb(a, b, c);
	shp_FillColor32 = (r << 0x10) | r;
}
