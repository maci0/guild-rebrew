#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern Slot_779d00 main_CameraBookmarks[];
extern Slot_779d00 main_CameraBookmarks[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_ShiftKeyDown[];
extern char io_ShiftKeyDown[];
extern char io_LastKeyScancode;
extern char io_LastKeyScancode;


/* ADDRESS: GOLDDE 0x00578120 */
void __cdecl main_ProcessGameHotkeys(void)
{
	char c;
	int i;
	char* e;

	c = *(&io_LastKeyScancode);
	if (c != 0 && *(int*) ((char*)&d2_InsideBuildingActive) != 1) {
		if (c == 0x58) {
			d2_RunGebHotkeysDialog();
		}
		d2_FocusBookmarkSlot();
		i = 0;
		for (e = ((char*)main_CameraBookmarks); (int) e < (int) main_CameraBookmarks + 0x84; e += 12) {
			if (*e == *(&io_LastKeyScancode) && *io_ShiftKeyDown != 0) {
				d2_SaveBookmarkSlot(i);
			}
			i++;
		}
	}
}
