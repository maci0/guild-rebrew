/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern const int he_GraveSlotTextIds[];

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_CheckEntityStock(ENTITY_RECORD*, int, unsigned char);
int gv_RequestRentGrave(ENTITY_RECORD*, char*, int, int, int);
int main_RunFrameLoop(void*, int);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowModalMessageBox(char*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00572a60 */
/* ADDRESS: GOLDDE 0x00584520 */
int d2_ConfirmRentAGrave(char* who, int k)
{
	int h;
	int r;
	int ok;
	int cancel;
	int got;
	char buf[0x200];
	int x;
	int s;
	int id;

	r = 0;
	if (*(unsigned short*) (who + 0x27) == gm_LocalPlayerSlot) {
		x = 0;
	}
	else {
		x = gv_CalcGravePrice(
			(int) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
			0xff,
			k,
			1,
			&got
		);
	}
	h = d2_LoadForm(0, 0, "Locations\\Friedhof\\Friedhof");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	if (*(unsigned short*) (who + 0x27) == gm_LocalPlayerSlot) {
		io_AppendText((char*) (0x410c), 0x4109, who, he_GraveSlotTextIds[k]);
	}
	else {
		io_AppendText((char*) (0x410b), 0x4108, he_GraveSlotTextIds[k], x);
	}
	d2_SetForm(h, 2);
	s = io_AppendText((char*) (0x410d));
	ok = d2_GetWindowListItem(h, 2, s);
	cancel = d2_GetWindowListItem(h, 2, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (x == 0 || gm_CheckEntityStock(
								  ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
								  x,
								  gm_ActiveTownIndex
							  ) != 0) {
					id = gv_RequestRentGrave(
						((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						who,
						k,
						10,
						x
					);
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					main_LoopFlags = 0x677c7;
					if (cm_GetCommandStatus(id) == 2) {
						io_FormatTextBuffer(
							buf,
							0x411b,
							(*(unsigned short*) (who + 0x27) == gm_LocalPlayerSlot) + 0x4108,
							he_GraveSlotTextIds[k]
						);
						d2_ShowModalMessageBox(buf, 0x100);
					}
					else {
						d2_DialogCloseRequested = 1;
						r = 1;
					}
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_ConfirmRentAGrave, 0x677c7) != 0);
	d2_DestroyForm(h);
	return r;
}
