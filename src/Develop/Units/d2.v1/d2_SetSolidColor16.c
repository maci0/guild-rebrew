
// d2_SetSolidColor16 — r=d3_PackSurfaceRgb(a,b,c); [0xf8a638] = (r<<16)|r.

int __cdecl d3_PackSurfaceRgb(int, int, int);

void __cdecl d2_SetSolidColor16(int a, int b, int c)
{
	int r;
	r = d3_PackSurfaceRgb(a, b, c);
	*(int*) 0xf8a638 = (r << 0x10) | r;
}
