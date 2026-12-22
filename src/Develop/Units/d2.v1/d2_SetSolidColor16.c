/* d2_SetActiveTextColor -- r=d2_PackColorForPixelFormat(a,b,c); [0xf8a638] = (r<<16)|r. */

extern unsigned int shp_FillColor32;

int d2_PackColorForPixelFormat(int, int, int);

/* ADDRESS: GOLDDE 0x0047ca10 */
void d2_SetActiveTextColor(int a, int b, int c)
{
	int r;
	r = d2_PackColorForPixelFormat(a, b, c);
	shp_FillColor32 = (r << 0x10) | r;
}
