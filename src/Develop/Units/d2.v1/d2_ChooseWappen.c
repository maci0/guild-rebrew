/* clang-format off */
#include <string.h>
/* clang-format on */
#pragma intrinsic(memset)

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef D2_RADIO_GROUP Group;
/* SIZE 0x8c */

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x4c];
	int district;
	char pad58[0x1c4];
} House5c80;

#define HOUSES 768
#define DISTRICT0 0x59a
#ifdef REBREW_GOLD
#define WAPPEN_CONFIRM_ACTION 0
#else
#define WAPPEN_CONFIRM_ACTION 2
#endif

extern D2_RADIO_GROUP g_102cbc4[8];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */
extern char str_misc_choosewappen[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_CreateRadioGroup(int n, ...);
#ifdef REBREW_GOLD
int d2_AddElementToWindow(short x, short y, int a3, int win);
#else
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif
void d2_SetElementEnabled(int i, int flag);
int d2_GetWindowListItem(int, int, int);

int cm_AppendCommandSyncField(int type, int count, int off, char* data);
int cm_SendSetAttribute(void);
int cm_GetCommandStatus(int);
void cm_StepCommandQueue(void);
int cm_RequestSysMessage(int, void*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005a9f50 */
/* ADDRESS: GOLDDE 0x005bc110 */
void d2_ChooseWappen(void)
{
	int back;
	int grp;
	int district;
	int d;
	int btn[8];
	int ev[0x1f];
	int j;
	House5c80* me_h;
	int i;
	int b;
	int found;
	int r;

	d = d2_LoadForm(0, 0, str_misc_choosewappen);
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x85));
	d2_SetForm(d, 2);
	grp = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		btn[i] = d2_AddElementToWindow(i * 0x30 + 10, 0x78, i + DISTRICT0, d2_CurrentWindowId);
		d2_AddToRadioGroup(grp, btn[i]);
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < HOUSES; j++) {
			if (((House5c80*) gm_EntitySlotTable)[j].id != 0xffff &&
				((House5c80*) gm_EntitySlotTable)[j].district == DISTRICT0 - i &&
				((House5c80*) gm_EntitySlotTable)[j].id != gm_LocalPlayerSlot &&
				(((House5c80*) gm_EntitySlotTable)[j].type == 6 || ((House5c80*) gm_EntitySlotTable)[j].type == 7 ||
				 ((House5c80*) gm_EntitySlotTable)[j].type == 5)) {
				d2_SetElementEnabled(btn[i], 0);
			}
		}
	}
	d2_SetForm(d, 3);
	back = d2_GetWindowListItem(d, 3, io_AppendText((char*) (0x7f)));
	g_102cbc4[grp].sel = -1;
	d2_ResetUiInputAndBounds();
	do {
		for (i = 0; i < 8; i++) {
			b = btn[i];
			d2_SetElementEnabled(b, 1);
			for (j = 0; j < HOUSES; j++) {
				if (((House5c80*) gm_EntitySlotTable)[j].id != 0xffff &&
					((House5c80*) gm_EntitySlotTable)[j].district == i + DISTRICT0 &&
					((House5c80*) gm_EntitySlotTable)[j].id != gm_LocalPlayerSlot &&
					(((House5c80*) gm_EntitySlotTable)[j].type == 6 || ((House5c80*) gm_EntitySlotTable)[j].type == 7 ||
					 ((House5c80*) gm_EntitySlotTable)[j].type == 5)) {
					d2_SetElementEnabled(b, 0);
				}
			}
		}
		if (g_102cbc4[grp].sel != -1) {
			d2_SetElementEnabled(back, 1);
		}
		else {
			d2_SetElementEnabled(back, 0);
		}
		if (d2_DialogButtonAction == WAPPEN_CONFIRM_ACTION && g_102cbc4[grp].sel != -1) {
			me_h = &((House5c80*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
			district = g_102cbc4[grp].sel + DISTRICT0;
			found = 0;
			cm_BeginPacketFieldDelta((char*) me_h, me_h->handle);
			cm_AppendCommandSyncField(4, 1, (char*) me_h - cm_PacketDeltaBase + 0x54, (char*) &district);
			r = cm_SendSetAttribute();
			while (cm_GetCommandStatus(r) == 0) {
				cm_StepCommandQueue();
			}
			for (i = 8; i != 0; i--) {
				for (j = 0; j < HOUSES; j++) {
					if (((House5c80*) gm_EntitySlotTable)[j].id != 0xffff &&
						((House5c80*) gm_EntitySlotTable)[j].district == g_102cbc4[grp].sel + DISTRICT0 &&
						((House5c80*) gm_EntitySlotTable)[j].id != gm_LocalPlayerSlot &&
						(((House5c80*) gm_EntitySlotTable)[j].type == 6 ||
						 ((House5c80*) gm_EntitySlotTable)[j].type == 7 ||
						 ((House5c80*) gm_EntitySlotTable)[j].type == 5)) {
						found = 1;
					}
				}
			}
			if (found == 0) {
				d2_DialogCloseRequested = 1;
				memset(ev, 0, sizeof(ev));
				ev[0] = gm_LocalPlayerSlot;
				cm_RequestSysMessage(0xd, ev);
			}
		}
	} while (main_RunFrameLoop(d2_ChooseWappen, 0x677c7) != 0);
	d2_ClearRadioGroup(grp);
	d2_DestroyForm(d);
}
