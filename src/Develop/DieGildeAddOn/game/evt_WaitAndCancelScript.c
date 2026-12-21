/* clang-format off */
extern int cut_SkipMode;
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int main_RunFrameLoop(int, int);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);

/* ADDRESS: GOLDDETL 0x004bcee0 */
/* ADDRESS: GOLDDE 0x004ceb80 */
void evt_WaitAndCancelScript(int id)
{
	int r;

	if (cut_SkipMode != 0) {
		return;
	}
	if (main_RunFrameLoop(0, 0x7d6c6) != 0) {
		do {
			if (io_RightButtonReleased != 0 || io_LastKeyScancode != 0) {
				break;
			}
			if (evt_FindScriptById(id) == 0) {
				return;
			}
		} while (main_RunFrameLoop(0, 0x7d6c6) != 0);
	}
	r = evt_FindScriptById(id);
	if (r != 0) {
		evt_RequestScriptExit(r);
	}
	io_ClearInputState();
}
