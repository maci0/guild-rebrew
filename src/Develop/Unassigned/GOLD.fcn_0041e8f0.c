char __cdecl fcn_0041dec0(void);
void __cdecl RunForwardPathSearch(int a, int b, int c, int d, int e);
void __cdecl fcn_0041e050(void);

/* ADDRESS: GOLD 0x0041e8f0 */
void __cdecl dd_DrawLine(int a, int b, int c, int d, int e)
{
	if (fcn_0041dec0()) {
		RunForwardPathSearch(a, b, c, d, e);
		fcn_0041e050();
	}
}
