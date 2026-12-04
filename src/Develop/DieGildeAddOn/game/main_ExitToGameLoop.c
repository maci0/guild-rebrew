#include "Develop/DieGildeAddOn/game/game_data.h"

void main_ExitToFrameHandler(void* fn);
int main_RunGameLoop(void);

/* ADDRESS: GOLDTL 0x004b5b20 */
/* ADDRESS: GOLDDE 0x004a3db0 */
void main_ExitToGameLoop(void* fn)
{
	g_774954 = 1;
	main_ExitToFrameHandler(main_RunGameLoop);
}
