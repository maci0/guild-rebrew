#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/he_message_23.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* SIZE 0xc */
struct want {
	int n;
	int x;
	int y;
};

/* SIZE 0x14 */
struct line {
	int n;
	int x;
	int y;
	int handle;
	int slot;
};

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

extern unsigned char g_slot_table[];
extern unsigned short gm_LocalPlayerSlot;
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern unsigned char gm_ActiveTownIndex;
extern char gm_EntityIdField[];
extern int gm_CurrentYear;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern unsigned short gm_GameTimeTailWord;
extern int g_1440510;

void gm_GenerateLoanOffers(char*, ENTITY_RECORD*, int, struct want*);
int d2_LoadForm(int, int, char*);
void d2_CenterTopLevelWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int cm_SendCopyEntityData(char*);
int cm_GetCommandStatus(int);
void d2_SetFormVisible(int, int);
int d2_ShowModalMessageBox(int, int);
void d2_FreeWindowSlot(int);
/* ADDRESS: GOLD 0x0059aeb0 */
void d2_ChooseNewLoan(char* p)
{
	struct line list[3];
	char ev[0xf8];
	struct want src[3];
	int i;
	int h;
	int r;
	int j;

	memset(list, 0, sizeof(list));
	gm_GenerateLoanOffers(p, &((ENTITY_RECORD*) g_slot_table)[gm_LocalPlayerSlot], 3, src);
	j = 0;
	for (i = 0; i < 3; i++) {
		if (src[i].n > 0) {
			list[j].n = src[i].n;
			list[j].x = src[i].x;
			list[j].y = src[i].y;
			list[j].slot = i;
			j++;
		}
	}
	h = d2_LoadForm(0, 0, "locations\\geldleihe\\geldleihe_neuerkredit");
	d2_CenterTopLevelWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x18d0));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x18d1), *(unsigned short*) (p + 0x25), p);
	for (i = 0; i < 3; i++) {
		if (list[i].n > 0) {
			list[i].handle =
				d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18d2), list[i].n, list[i].y, list[i].x, 0x5d));
		}
	}
	io_AppendText((char*) (0x18d3));
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(d2_ChooseNewLoan, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0) {
			for (i = 0; i < 3; i++) {
				if (list[i].n != 0 && d2_CurrentElementId == list[i].handle) {
					goto found;
				}
			}
			continue;
		found:
			memset(ev, 0, sizeof(ev));
			ev[4] = 0x23;
			((HE_MESSAGE_HEADER*) ev)->f_8.s32 =
				*(int*) (gm_EntityIdField + *(unsigned short*) (p + 0x27) * 0x21c);
			((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (p + 1);
			((HE_MESSAGE_HEADER*) ev)->game_time = (*(int*) &gm_CurrentYear);
			((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
			((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) ev)->game_time_tail.s16 = gm_GameTimeTailWord;
			ev[0x36] = 0x12;
			((HE_MESSAGE_23*) ev)->f_58 = *(int*) (p + 1);
			((HE_MESSAGE_23*) ev)->f_5c = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			((HE_MESSAGE_23*) ev)->f_60 = list[i].n;
			((HE_MESSAGE_23*) ev)->f_64 = list[i].x;
			((HE_MESSAGE_23*) ev)->f_6c = list[i].y;
			cm_RequestTransferCurrencyNoKill(
				*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c),
				*(int*) (p + 1),
				gm_ActiveTownIndex,
				list[i].n
			);
			r = cm_SendCopyEntityData(ev);
			while (cm_GetCommandStatus(r) == 0) {
				main_RunFrameLoop(0, 0x677c7);
			}
			d2_SetFormVisible(h, 0);
			d2_ShowModalMessageBox(g_1440510, 4);
			d2_SetFormVisible(h, 1);
			*(int*) (p + list[i].slot * 0xc + 0x71) = -1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_FreeWindowSlot(h);
}
#else
#include "Develop/DieGildeAddOn/game/he_message_23.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
#pragma intrinsic(memset)

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* SIZE 0xc */
struct want {
	int n;
	int x;
	int y;
};

/* SIZE 0x14 */
struct line {
	int n;
	int x;
	int y;
	int handle;
	int slot;
};

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int g_14ab670;
#include "Develop/client_types.h"

#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern pos14_7f4c00 gm_GameTime;
extern char str_locations_geldleihe_geldleihe_neuerkredit[];

void gm_GenerateLoanOffers(char*, ENTITY_RECORD*, int, struct want*);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int cm_SendCopyEntityData(char* msg);
void d2_ShowModalMessageBox(int, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00588da0 */
void d2_ChooseNewLoan(char* p)
{
	struct line list[3];
	char ev[0xf8];
	struct want src[3];
	int i;
	int h;
	int r;
	int j;

	memset(list, 0, sizeof(list));
	gm_GenerateLoanOffers(p, &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 3, src);
	j = 0;
	for (i = 0; i < 3; i++) {
		if (src[i].n > 0) {
			list[j].n = src[i].n;
			list[j].x = src[i].x;
			list[j].y = src[i].y;
			list[j].slot = i;
			j++;
		}
	}
	h = d2_LoadForm(0, 0, str_locations_geldleihe_geldleihe_neuerkredit);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x18d0));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x18d1), *(unsigned short*) (p + 0x25), p);
	for (i = 0; i < 3; i++) {
		if (list[i].n > 0) {
			list[i].handle =
				d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18d2), list[i].n, list[i].y, list[i].x, 0x5d));
		}
	}
	io_AppendText((char*) (0x18d3));
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(d2_ChooseNewLoan, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			for (i = 0; i < 3; i++) {
				if (list[i].n != 0 && d2_CurrentElementId == list[i].handle) {
					goto found;
				}
			}
			continue;
		found:
			memset(ev, 0, sizeof(ev));
			ev[4] = 0x23;
			((HE_MESSAGE_HEADER*) ev)->f_8.s32 =
				((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)].entity_id;
			((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (p + 1);
			((HE_MESSAGE_HEADER*) ev)->game_time = (*(int*) &gm_GameTime);
			((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
			((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) ev)->game_time_tail.s16 = gm_GameTimeTailWord;
			ev[0x36] = 0x12;
			((HE_MESSAGE_23*) ev)->f_58 = *(int*) (p + 1);
			((HE_MESSAGE_23*) ev)->f_5c = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
			((HE_MESSAGE_23*) ev)->f_60 = list[i].n;
			((HE_MESSAGE_23*) ev)->f_64 = list[i].x;
			((HE_MESSAGE_23*) ev)->f_6c = list[i].y;
			cm_RequestTransferCurrencyNoKill(
				((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
				*(int*) (p + 1),
				gm_ActiveTownIndex,
				list[i].n
			);
			r = cm_SendCopyEntityData(ev);
			while (cm_GetCommandStatus(r) == 0) {
				main_RunFrameLoop(0, 0x677c7);
			}
			d2_SetGroupVisibility(h, 0);
			d2_ShowModalMessageBox(g_14ab670, 4);
			d2_SetGroupVisibility(h, 1);
			*(int*) (p + list[i].slot * 0xc + 0x71) = -1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}
#endif
