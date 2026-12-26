#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDDETL 0x00521ba0 */
int d2_AddMainMenuButton(int index, int text, int windowId)
{
	int id;

	id = d2_AddWindowTextButton(0x20, index * 0x2b + 0xa, 0xbf, text, windowId);
	((D2_CONTROL_TL*) (d2_Controls))[id].value_06c = 1;
	d2_SetElementWidth(id, 0x12c);
	return id;
}
