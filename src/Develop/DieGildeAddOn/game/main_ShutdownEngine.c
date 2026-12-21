/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */
void main_SetScreensaverActive(int v);

/* ADDRESS: GOLDTL 0x00538220 */
/* ADDRESS: GOLD 0x00531780 */
/* ADDRESS: GOLDDETL 0x0051faf0 */
/* ADDRESS: GOLDDE 0x00531750 */
void main_ShutdownEngine(void)
{
	main_ShutdownGameModules();
	main_ShutdownSubsystems();
	main_ShutdownClientSubsystems();
	main_DestroyGameWindow();
	if (*(int*) &main_IsWindowsNT != 0) {
		return;
	}
	if (*(int*) &main_ScreensaverWasActive == 0) {
		return;
	}
	main_SetScreensaverActive(1);
}
