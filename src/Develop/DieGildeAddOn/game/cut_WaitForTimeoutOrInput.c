/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern volatile int gm_GameTicks;
extern int cut_SkipMode;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
/* clang-format on */

int main_RunFrameLoop(void*, int);
void d2_AppendPendingPlayerNames(int);

/* ADDRESS: GOLDDETL 0x004d1680 */
int cut_WaitForTimeoutOrInput(int secs, int (*cb)(int), int arg)
{
	int start;
	int res;

	start = (*(unsigned int*) &gm_GameTicks);
	res = 0;
	if (cut_SkipMode != 0) {
		return 0;
	}
	if (main_RunFrameLoop(cut_WaitSeconds, cut_EventLoopFlags | 0x8000) != 0) {
		do {
			if (io_RightButtonReleased != 0) {
				if (cb != 0) {
					res = cb(arg);
				}
				else {
					res = 1;
				}
				d2_DialogCloseRequested = 1;
			}
			else if ((*(unsigned int*) &gm_GameTicks) >= secs * (1.0 / 14.0) + start) {
				d2_DialogCloseRequested = 1;
			}
			d2_UpdateFloatingStatTexts();
			d2_AppendPendingPlayerNames((*(int*) &cut_ActiveCutscene));
		} while (main_RunFrameLoop(cut_WaitSeconds, cut_EventLoopFlags | 0x8000) != 0);
	}
	return res;
}
