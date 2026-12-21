/* SIZE 0xc */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
struct slot {
	unsigned char* obj;
	int ctl;
	int dlg;
};

/* SIZE 0x2ec */
struct gadget {
	char pad0[0x28];
	int focus;
	int hot;
	char pad30[0x2bc];
};

extern int d2_ActionPopupSelectedIndex;
extern struct slot* tp_d2_ActiveHudSlot;
extern struct slot d2_ActionPopupSlots[16];
#ifndef REBREW_GOLD
#endif
extern unsigned char gm_ClientModeFlags;

void d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDE 0x0053daf0 */
void d2_UpdateHoverSlotDialogs(void)
{
	int i;
	unsigned char* o;

	if (d2_ActionPopupSelectedIndex == -1) {
		return;
	}
	if (tp_d2_ActiveHudSlot != 0 && tp_d2_ActiveHudSlot->ctl != -1 &&
		((struct gadget*) d2_Controls)[tp_d2_ActiveHudSlot->ctl].focus == 0) {
		if (tp_d2_ActiveHudSlot->dlg != 0) {
			d2_SetFormVisibility(tp_d2_ActiveHudSlot->dlg, 0);
		}
		o = tp_d2_ActiveHudSlot->obj;
		if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
			tb_TimerPaused = 0;
		}
		tp_d2_ActiveHudSlot = 0;
	}
	for (i = 0; i < 16; i++) {
		if (d2_ActionPopupSlots[i].ctl != -1 && tp_d2_ActiveHudSlot != &d2_ActionPopupSlots[i] &&
			((struct gadget*) d2_Controls)[d2_ActionPopupSlots[i].ctl].focus != 0) {
			if (tp_d2_ActiveHudSlot != 0 && tp_d2_ActiveHudSlot->dlg != -1) {
				if (tp_d2_ActiveHudSlot->dlg != 0) {
					d2_SetFormVisibility(tp_d2_ActiveHudSlot->dlg, 0);
				}
				if (tp_d2_ActiveHudSlot->ctl != -1) {
					((struct gadget*) d2_Controls)[tp_d2_ActiveHudSlot->ctl].focus = 0;
					((struct gadget*) d2_Controls)[tp_d2_ActiveHudSlot->ctl].hot = 0;
				}
				o = tp_d2_ActiveHudSlot->obj;
				if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) &&
					(gm_ClientModeFlags & 4) == 0) {
					tb_TimerPaused = 0;
				}
			}
			/* literal address: c2 must assume it may alias the slot read below,
			 * which schedules the store ahead of the load as the original does */
			*(struct slot**) 0x6f262c = &d2_ActionPopupSlots[i];
			d2_SetFormVisibility(d2_ActionPopupSlots[i].dlg, 1);
			d2_BringFormToFront(tp_d2_ActiveHudSlot->dlg);
			o = tp_d2_ActiveHudSlot->obj;
			if (o != 0 && ((o[0] == 0x11 && (o[0xf0] & 0x40) != 0) || o[0] == 0x87) && (gm_ClientModeFlags & 4) == 0) {
				tb_TimerPaused = 1;
			}
		}
	}
}
