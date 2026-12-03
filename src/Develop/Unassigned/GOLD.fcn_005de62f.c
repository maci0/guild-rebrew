void __cdecl _cropzeros(void);
void __cdecl _forcdecpt(void);
void __cdecl _positive(void);
/* ADDRESS: GOLD 0x005de62f */
// fcn_005de62f: init 7 function-pointer globals.

void __cdecl InitializeFloatConversionDispatch(void)
{
	*(int*) 0x62e3cc = (int) _cropzeros;
	*(int*) 0x62e3c8 = 0x5e10d0;
	*(int*) 0x62e3d0 = 0x5e0dcb;
	*(int*) 0x62e3d4 = (int) _forcdecpt;
	*(int*) 0x62e3d8 = (int) _positive;
	*(int*) 0x62e3dc = 0x5e10d0;
}
