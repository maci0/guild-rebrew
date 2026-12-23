#include <windows.h>

extern HWND main_GameWindow;
extern char main_AppInstance[];

/* ADDRESS: GOLD 0x005316a0 */
/* ADDRESS: GOLDDE 0x00531670 */
/* ADDRESS: GOLDTL 0x00538140 */
/* ADDRESS: GOLDDETL 0x0051fa10 */
void main_DestroyGameWindow(void)
{
	DestroyWindow(main_GameWindow);
	UnregisterClassA("Die Gilde", *(HINSTANCE*) main_AppInstance);
}
