/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_35.h"
/* clang-format on */
#pragma intrinsic(memset)

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern char str_misc_perga_rolle[];

int he_HasNoActiveAction0x88(unsigned short*, void*);
int d2_CheckActionBlocker(void*, int);
void io_FormatTextBuffer(void*, int, ...);
void d2_ShowModalMessageBox(char*, int);
int d2_LoadForm(int, int, void*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
unsigned short gm_RandomMod(int n);
void cm_SendCopyEntityData(char* msg);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005a31d0 */
/* ADDRESS: GOLDDE 0x005b5310 */
int d2_RunAction0x35Dialog(unsigned short* obj)
{
	int res;
	int cnt;
	int arr[6];
	char text[0x400];
	int d;

	res = 0;
	if (obj == 0) {
		return 0;
	}
	if (*obj == 0xffff) {
		return 0;
	}
	if (*obj == gm_LocalPlayerSlot) {
		return 0;
	}
	if (he_CountEntityActions(
			(unsigned short*) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
			(char*) obj,
			&cnt
		) == 0) {
		io_FormatTextBuffer(text, 0x190f, *obj);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	if (he_HasNoActiveAction0x88(
			obj,
			((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])
		) == 0) {
		io_FormatTextBuffer(text, 0x409f, *obj);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	if (cnt > 3) {
		io_FormatTextBuffer(text, 0x190e);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	if (d2_CheckActionBlocker(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]), 1) ==
		0) {
		return 0;
	}
	d = d2_LoadForm(0, 0, str_misc_perga_rolle);
	d2_CenterDialogWindows(d);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x1910), *obj, *obj, 1, *obj);
	memset(arr, 0xff, sizeof(arr));
	arr[0] = d;
	arr[3] = 4;
	arr[4] = 4;
	arr[1] = 2;
	arr[2] = 3;
	arr[5] = 3;
	d2_DrawLawCandidateStatus(arr);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (
				d2_DialogButtonAction ==
#if defined(REBREW_GOLD)
				0
#else
				2
#endif
			) {
				char ev[0xf8];

				gm_StartFilteredEntitySearch(1, 5, 0xa);
				ev[4] = 0x35;
				ev[0x36] = 2;
				((HE_MESSAGE_HEADER*) ev)->f_8.s32 =
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				((HE_MESSAGE_HEADER*) ev)->f_c.s32 =
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				((HE_MESSAGE_35*) ev)->f_58 = (*(int*) &gm_GameTime);
				((HE_MESSAGE_35*) ev)->f_5c = (*(int*) &gm_GameTimeHour);
				((HE_MESSAGE_35*) ev)->f_60 = gm_GameTimeSliceDword;
				((HE_MESSAGE_35*) ev)->f_64 = gm_GameTimeTailWord;
				ev[0x6d] = gm_RandomMod(0x1d);
				((HE_MESSAGE_35*) ev)->f_68 = *(int*) (obj + 2);
				cm_SendCopyEntityData(ev);
				res = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunAction0x35Dialog, 0x677c7) != 0);
	d2_DestroyForm(d);
	return res;
}
