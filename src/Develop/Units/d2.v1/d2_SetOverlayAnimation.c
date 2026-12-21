/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_OverlayAnimSlotId;

int d2_AllocAnimationSlot(short x, short y, void* img, int a4);

/* ADDRESS: GOLDTL 0x00473a90 */
/* ADDRESS: GOLDDETL 0x00466790 */
/* ADDRESS: GOLDDE 0x00476f80 */
void d2_SetOverlayAnimation(int unused_arg, int resource_id)
{
	if (resource_id) {
		if (d2_OverlayAnimSlotId != -1) {
			d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
		}
		d2_OverlayAnimSlotId = d2_AllocAnimationSlot(d2_MouseX, d2_MouseY, d2_GetResourceData(resource_id), 0);
	}
	else {
		if (d2_OverlayAnimSlotId != -1) {
			d2_ClearAnimationSlot(d2_OverlayAnimSlotId);
			d2_OverlayAnimSlotId = -1;
		}
		d2_CursorStateId = 0;
	}
}
