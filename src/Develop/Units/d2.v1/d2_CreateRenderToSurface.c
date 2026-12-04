extern int d2_RenderToSurface;
extern char d3_Direct3DDevice8[];
extern int d3_RenderPixelFormat;


void __stdcall D3DXCreateRenderToSurface(int, int, int, int, int, int, int);

/* ADDRESS: GOLDDE 0x00469210 */
int __cdecl d2_CreateRenderToSurface(void)
{
	D3DXCreateRenderToSurface(*(int*) &d3_Direct3DDevice8, 0x100, 0x100, *&d3_RenderPixelFormat, 0, 0, (int) &d2_RenderToSurface);
	return 1;
}
