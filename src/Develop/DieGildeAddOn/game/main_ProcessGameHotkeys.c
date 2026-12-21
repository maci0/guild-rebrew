/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern Slot_779d00 main_CameraBookmarks[];
/* clang-format off */
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char io_ShiftKeyDown[];

/* ADDRESS: GOLDDETL 0x00578120 */
/* ADDRESS: GOLDDE 0x00589c90 */
void main_ProcessGameHotkeys(void)
{
	char c;
	int i;
	char* e;

	c = *(&io_LastKeyScancode);
	if (c != 0 && *(int*) ((char*) &d2_InsideBuildingActive) != 1) {
		if (c == 0x58) {
			d2_RunGebHotkeysDialog();
		}
		d2_FocusBookmarkSlot();
		i = 0;
		for (e = ((char*) main_CameraBookmarks); (int) e < (int) main_CameraBookmarks + 0x84; e += 12) {
			if (*e == *(&io_LastKeyScancode) && *io_ShiftKeyDown != 0) {
				d2_SaveBookmarkSlot(i);
			}
			i++;
		}
	}
}
