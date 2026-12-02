void __cdecl fcn_00468e20(void);
int __cdecl d2_LockSurface(int);
void __cdecl fcn_0046d3c0(void);
int __cdecl d3_UnlockSurfaceHandle(void*);
void __cdecl RunBidirectionalPathSearch(void);

/* ADDRESS: GOLD 0x0046e140 */
void __cdecl d2_UpdateUiAndPresent(void)
{
	fcn_00468e20();
	if (d2_LockSurface(*(int *)0x6ed924) != 0) {
		fcn_0046d3c0();
		d3_UnlockSurfaceHandle(*(void**)0x6ed924);
		RunBidirectionalPathSearch();
	}
}
