/* SIZE 0xc */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
struct slot {
	unsigned char* obj;
	int ctl;
	int dlg;
};

/* SIZE 0x2f4 */
struct gadget {
	char pad0[0x38];
	int focus;
	int hot;
	char pad40[0x2b4];
};

extern int d2_ActionPopupSelectedIndex;
extern unsigned char** tp_d2_ActiveHudSlot;
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDETL 0x0052c120 */
void d2_UpdateActionPopupFocus(void)
{
	int i;
	unsigned char* o;

	if (d2_ActionPopupSelectedIndex == -1) {
		return;
	}
	if ((*(struct slot**) &tp_d2_ActiveHudSlot) != 0 && (*(struct slot**) &tp_d2_ActiveHudSlot)->ctl != -1 &&
		(*&((D2_CONTROL_TL*) d2_Controls)[(*(struct slot**) &tp_d2_ActiveHudSlot)->ctl].value_038) == 0) {
		if ((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg != 0) {
			d2_SetFormVisibility((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg, 0);
		}
		o = (*(struct slot**) &tp_d2_ActiveHudSlot)->obj;
		if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
			tb_TimerPaused = 0;
		}
		(*(struct slot**) &tp_d2_ActiveHudSlot) = 0;
	}
	for (i = 0; i < 16; i++) {
		if (((struct slot*) d2_ActionPopupSlots)[i].ctl != -1 &&
			(*(struct slot**) &tp_d2_ActiveHudSlot) != &((struct slot*) d2_ActionPopupSlots)[i] &&
			(*&((D2_CONTROL_TL*) d2_Controls)[((struct slot*) d2_ActionPopupSlots)[i].ctl].value_038) != 0) {
			if ((*(struct slot**) &tp_d2_ActiveHudSlot) != 0 && (*(struct slot**) &tp_d2_ActiveHudSlot)->dlg != -1) {
				if ((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg != 0) {
					d2_SetFormVisibility((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg, 0);
				}
				if ((*(struct slot**) &tp_d2_ActiveHudSlot)->ctl != -1) {
					(*&((D2_CONTROL_TL*) d2_Controls)[(*(struct slot**) &tp_d2_ActiveHudSlot)->ctl].value_038) = 0;
					(*&((D2_CONTROL_TL*) d2_Controls)[(*(struct slot**) &tp_d2_ActiveHudSlot)->ctl].value_03c) = 0;
				}
				o = (*(struct slot**) &tp_d2_ActiveHudSlot)->obj;
				if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) &&
					(gm_ClientModeFlags & 4) == 0) {
					tb_TimerPaused = 0;
				}
			}
			/* literal address: c2 must assume it may alias the slot read below,
			 * which schedules the store ahead of the load as the original does */
#if defined(REBREW_GOLDDETL)
			*(struct slot**) 0x71db04 = &((struct slot*) d2_ActionPopupSlots)[i];
#else
			*(struct slot**) 0x7749e4 = &((struct slot*) d2_ActionPopupSlots)[i];
#endif
			d2_SetFormVisibility(((struct slot*) d2_ActionPopupSlots)[i].dlg, 1);
			d2_BringFormToFront((*(struct slot**) &tp_d2_ActiveHudSlot)->dlg);
			o = (*(struct slot**) &tp_d2_ActiveHudSlot)->obj;
			if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
				tb_TimerPaused = 1;
			}
		}
	}
}
unsigned char _dpad_774970[116];
