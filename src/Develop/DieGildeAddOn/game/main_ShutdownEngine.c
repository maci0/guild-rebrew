#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
void __cdecl main_SetScreensaverActive(int v);

/* ADDRESS: GOLDTL 0x00538220 */
/* ADDRESS: GOLDDE 0x0051faf0 */
void __cdecl main_ShutdownEngine(void)
{
	main_ShutdownGameModules();
	main_ShutdownSubsystems();
	main_ShutdownClientSubsystems();
	main_DestroyGameWindow();
	if (*(int*) &main_IsWindowsNT != 0)
		return;
	if (*(int*) &main_ScreensaverWasActive == 0)
		return;
	main_SetScreensaverActive(1);
}
