extern unsigned int d3_DisplayAdapterCount;
/* clang-format off */
#include <windows.h>
/* clang-format on */

extern BOOL CALLBACK d3_DisplaySetupDlgProc(HWND, UINT, WPARAM, LPARAM);

/* ADDRESS: GOLDTL 0x0041ad80 */
/* ADDRESS: GOLDDETL 0x00418ac0 */
char d3_ShowDisplaySetupDialog(int unused, HWND owner)
{
	HINSTANCE library;

	if (*&d3_DisplayAdapterCount > 0) {
		library = LoadLibraryA("d8_resource.dll");
		if (library != 0) {
			DialogBoxParamA(library, (const char*) 0x65, owner, d3_DisplaySetupDlgProc, 0);
			FreeLibrary(library);
			return 1;
		}
	}
	return 0;
}
