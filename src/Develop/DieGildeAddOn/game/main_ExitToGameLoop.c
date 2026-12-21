#include "Develop/DieGildeAddOn/game/game_data.h"

void main_ExitToFrameHandler(void* handler_fn);
void main_RunGameLoop(int skipBuildingInit);

/* ADDRESS: GOLDTL 0x004b5b20 */
/* ADDRESS: GOLD 0x004b5950 */
/* ADDRESS: GOLDDETL 0x004a3db0 */
/* ADDRESS: GOLDDE 0x004b5950 */
void main_ExitToGameLoop(void* unused)
{
	main_ExitGameLoopFlag = 1;
	main_ExitToFrameHandler(main_RunGameLoop);
}
