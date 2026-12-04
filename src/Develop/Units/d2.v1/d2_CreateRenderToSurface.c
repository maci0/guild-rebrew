extern int g_7725ec;
extern char d3_Direct3DDevice8[];
extern int g_14ce86c;


void __stdcall D3DXCreateRenderToSurface(int, int, int, int, int, int, int);

/* ADDRESS: GOLDDE 0x00469210 */
int __cdecl d2_CreateRenderToSurface(void)
{
	D3DXCreateRenderToSurface(*(int*) &d3_Direct3DDevice8, 0x100, 0x100, *&g_14ce86c, 0, 0, (int) &g_7725ec);
	return 1;
}
