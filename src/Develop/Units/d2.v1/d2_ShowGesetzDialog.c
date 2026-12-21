/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */
#pragma intrinsic(memset)

extern int d2_DialogCloseRequested;

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetControlValue(int);
int d2_GetWindowListItem(int, int, int);
/* clang-format off */
#include "d2_gui.h"
/* clang-format on */
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
void cm_RequestChangeBits(int, int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */
int io_AppendText(char*, ...);
/* The close flag is written through its absolute address. A pointer store may
 * alias d2_DialogButtonAction, so the loop reloads that global instead of
 * caching it in eax, and -1 stays in ebx for the box and button stores as in
 * native. A plain extern store gives a 1084-byte object against 1036. */
#if defined(REBREW_GOLD)
#define d2_DialogCloseRequested (*(int*) 0x006f22a0)
#elif defined(REBREW_GOLDDETL)
#define d2_DialogCloseRequested (*(int*) 0x0071d770)
#else
#define d2_DialogCloseRequested (*(int*) 0x00774654)
#endif
int d2_CheckActionBlocker(char*, int);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDTL 0x005d6540 */
/* ADDRESS: GOLDDETL 0x005b7da0 */
/* ADDRESS: GOLD 0x005ca2a0 */
/* ADDRESS: GOLDDE 0x005ca150 */
int d2_ShowGesetzDialog(char* entity, int* request)
{
#if defined(REBREW_GOLD)
#define GESETZ_CONFIRM_BUTTON 0
#else
#define GESETZ_CONFIRM_BUTTON 2
#endif
	GM_LAW_ENTRY rec;
	int r;
	int limit;
	char* recp;
	int add;
	int keep;
	int ctl;
	int box;
	int id;
	int delta;
	int dlg;

	r = 0;
	if (request[0] == 3) {
		recp = entity;
	}
	else if (request[0] == 4) {
		if (request[0x87] == 0) {
			return 0x60;
		}
		recp = (char*) request[0x87];
	}
	else {
		return 0x60;
	}
	if (request[0x85] == 1) {
		limit = 0x80000;
	}
	else if (request[0x85] == 2) {
		limit = 0x100000;
	}
	else {
		return 0x60;
	}
	if (entity[2] != 6) {
		if (*(int*) (entity + 0x194) < 2) {
			return 0x20;
		}
		if (gm_GetLawEntry(request[1], &rec) == 0) {
			return 0x60;
		}
		if (request[2] == rec.value) {
			return 0x60;
		}
		if (request[2] > rec.maximum) {
			return 0x60;
		}
		if (request[2] < rec.minimum) {
			return 0x60;
		}
		gm_SetLawValue((unsigned short*) entity, rec.id & 0xff, request[2]);
		cm_RequestModifyHealth(*(int*) (entity + 4), -2);
		cm_RequestChangeBits(*(int*) (recp + 4), 0x1c8, 4, limit, 0);
	}
	if (entity[2] == 6) {
		add = 0;
		keep = 1;
		box = -1;
		rec.id = 0;
		memset((char*) &rec + 1, 0, 35);
		if (gm_GetLawEntry(request[1], &rec) == 0) {
			return 0;
		}
		id = 0x13fd + rec.id * 5;
		dlg = d2_LoadForm(0, 0, "privillegien\\gesetz");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		io_AppendText((char*) (0x1ba9));
		switch (rec.category) {
		case 0:
			id = io_AppendText((char*) (0x13d0), id, 0x13d3);
			ctl = d2_GetWindowListItem(dlg, 1, id);
			box = d2_GetWindowListItem(dlg, 1, id + 1);
			d2_SetElementValue(ctl, rec.minimum, rec.maximum, rec.value);
			add = 0;
			break;
		case 1:
			id = io_AppendText((char*) (0x13da), id, 0x13dd, rec.value + 0x13dd);
			ctl = d2_GetWindowListItem(dlg, 1, id);
			box = d2_GetWindowListItem(dlg, 1, id + 1);
			add = 0x13dd;
			break;
		case 2:
			ctl = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x13e3), id, id, 0x13e7 - rec.value));
			keep = 0;
			break;
		case 3:
			id = io_AppendText((char*) (0x13e9), 0x13ec, rec.value + 0x13ec);
			ctl = d2_GetWindowListItem(dlg, 1, id);
			box = d2_GetWindowListItem(dlg, 1, id + 1);
			add = 0x13ec;
			break;
		default:
			return 0;
		}
		d2_DialogButtonAction = -1;
		do {
			if (keep) {
				if (d2_GetControlValue(ctl) - add != rec.value && box != -1) {
					d2_SetElementEnabled(box, 1);
				}
				else {
					d2_SetElementEnabled(box, 0);
				}
			}
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_DialogButtonAction == GESETZ_CONFIRM_BUTTON) {
					if (d2_CheckActionBlocker(entity, 2) != 0) {
						if (rec.category == 2) {
							delta = 1 - rec.value;
						}
						else {
							delta = d2_GetControlValue(ctl) - add;
						}
						r = 0x80;
						id = gm_SetLawValue((unsigned short*) entity, rec.id & 0xff, delta);
						if (id != -1) {
							while (cm_GetCommandStatus(id) == 0) {
								cm_StepCommandQueue();
							}
							cm_RequestModifyHealth(*(int*) (entity + 4), -2);
							cm_RequestChangeBits(*(int*) (recp + 4), 0x1c8, 4, limit, 0);
						}
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowGesetzDialog, 0x657c7) != 0);
		d2_DestroyForm(dlg);
	}
	return r;
#undef GESETZ_CONFIRM_BUTTON
#undef d2_DialogCloseRequested
#if defined(REBREW_GOLD)
#undef io_RightButtonReleased
#endif
}
