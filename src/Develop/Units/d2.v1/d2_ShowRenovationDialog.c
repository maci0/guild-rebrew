/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
extern char* gm_CityEntity;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetForm(int, int);
void d2_SetOverlayAnimation(int, int);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_RequestMoveCredits(int, int, char, int);
int cm_SendCopyEntityData(void*);
int gm_SearchTable67(int);
char* gm_FindBuildingTreasury(char*);
int gm_GetEntityTableEntry(char*);
int gm_CalculateGebaeudeValue(char*, int);
int io_AppendText(char*, ...);
int gm_CheckEntityStock(char*, int, char);
int d2_CheckFundsAndNotify(char*, int, int, char);
int d2_ShowModalMessageBox(char*, int);
int main_RunFrameLoop(void*, int);

/* Renovation order dialog of the currently selected building. The handler
 * polls its own dialog until the user closes it and dispatches the order to
 * the owning building or to the local player entity. */
/* ADDRESS: GOLDDETL 0x005a49c0 */
/* ADDRESS: GOLDTL 0x005c2580 */
/* ADDRESS: GOLD 0x005b6c70 */
/* ADDRESS: GOLDDE 0x005b6b20 */
void d2_ShowRenovationDialog(unsigned char* eArg)
{
	char* e;
	char msg[0xf8];
	float x;
	int p;
	int n;
	int id;
	int a;
	int b;
	int c;
	int h0;
	int h1;
	int h2;
	int h3;
	int dur;
	int val;
	int win;
	int h;

	e = (char*) eArg;

	id = *(int*) (e + 1);
	p = gm_CalculateGebaeudeValue(e, 100);
	x = p;
	n = 100 - (int) e[0x5c];
	if (n <= 0) {
		d2_ShowModalMessageBox(txt_TextEntries[6090], 4);
		return;
	}
	x = x * 0.005f;
	if (128.0f > x) {
		x = 128.0f;
	}
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Renovieren");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 2);
	a = (n * x);
	b = (n * x * 0.5);
	c = (n * x * 0.25);
	h = io_AppendText((char*) (0x17c8), e, c, b, a);
	h0 = d2_GetWindowListItem(win, 2, h);
	h1 = d2_GetWindowListItem(win, 2, h + 1);
	h2 = d2_GetWindowListItem(win, 2, h + 2);
	h3 = d2_GetWindowListItem(win, 2, h + 3);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		p = gm_SearchTable67(id);
		if ((*(const unsigned short*) (eArg + 0x5a) & 0x0400u) != 0 || p == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId != h0 && d2_CurrentElementId != h1 && d2_CurrentElementId != h2) {
				if (d2_CurrentElementId == h3) {
					d2_DialogCloseRequested = 1;
				}
			}
			else {
				val = 0;
				dur = 0;
				((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x1c;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
					((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot].entity_id;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 1;
				*(int*) (msg + 0x58) = *(int*) (e + 1);
				if (d2_CurrentElementId == h0) {
					dur = (n * 0.25);
					val = c;
				}
				else if (d2_CurrentElementId == h1) {
					dur = (n * 0.5);
					val = b;
				}
				else if (d2_CurrentElementId == h2) {
					dur = n;
					val = a;
				}
				if (*(unsigned short*) (e + 0x27) == *(unsigned short*) gm_CityEntity) {
					char* q;

					q = gm_FindBuildingTreasury(e);
					if (q != 0 && d2_CheckFundsAndNotify(q, *(int*) (q + 0x14), val, gm_ActiveTownIndex) != 0) {
						*(int*) (msg + 0x5c) = dur;
						cm_SendLogAction("renovieren");
						cm_RequestMoveCredits(-1, *(int*) (q + 2), gm_ActiveTownIndex, val);
						cm_SendCopyEntityData(msg);
						cm_SendTraceEnd("renovieren");
						d2_DialogCloseRequested = 1;
					}
				}
				else if (
					gm_CheckEntityStock(
						(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot],
						val,
						gm_ActiveTownIndex
					) != 0
				) {
					char* q;

					q = (char*) gm_GetEntityTableEntry(
						(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot]
					);
					if (q != 0) {
						*(int*) (q + 0x44) += val;
					}
					*(int*) (msg + 0x5c) = dur;
					cm_SendLogAction("renovieren");
					cm_RequestMoveCredits(
						-1,
						((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot].entity_id,
						gm_ActiveTownIndex,
						val
					);
					cm_SendCopyEntityData(msg);
					cm_SendTraceEnd("renovieren");
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowRenovationDialog, 0x677c7) != 0);
	d2_DestroyForm(win);
}
