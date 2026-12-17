/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
int main_RunFrameLoop(void*, const char*);

/* ADDRESS: GOLDTL 0x005c8090 */
void d2_RunRightClickDismissLoop(void)
{
retry:
	if (io_RightButtonReleased != 0) {
		d2_DialogCloseRequested = 1;
	}
	if (main_RunFrameLoop((void*) d2_RunRightClickDismissLoop, (const char*) 0x677c7) != 0) {
		goto retry;
	}
}
