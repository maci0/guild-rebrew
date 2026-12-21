/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	int x0;
	int x4;
	char pad8[0xc];
} Req;
/* SIZE 0x14 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char s_6aaf90[];
extern unsigned char g_slot_table[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
void amt_HandleOfficeAction(char*, Req*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_FreeWindowSlot(int);
void d2_UpdateWindowSpriteBounds(int);
unsigned int amt_ExecuteOfficeAction(char*, unsigned int*);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define DISMISS_FORM "LOCATIONS\\ZUNFTHAUS\\LEVEL3"
#define DISMISS_ACCEPT 0
#define DISMISS_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#define DISMISS_BOUNDS d2_UpdateWindowSpriteBounds
#define DISMISS_EXECUTE(e, r) amt_ExecuteOfficeAction(e, (unsigned int*) (r))
#else
#define DISMISS_FORM s_6aaf90
#define DISMISS_ACCEPT 2
#define DISMISS_ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
#define DISMISS_BOUNDS d2_InitWindowBounds
#define DISMISS_EXECUTE(e, r) amt_HandleOfficeAction(e, r)
#endif
/* ADDRESS: GOLD 0x005a1540 */
/* ADDRESS: GOLDDETL 0x0058f370 */
/* ADDRESS: GOLDDE 0x005a13f0 */
int d2_RunOfficeDismissalDialog(unsigned short* target)
{
	Req s;
	int r;
	int dlg;
	int v;

	r = 0;
	dlg = d2_LoadForm(0, 0, DISMISS_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 0);
	DISMISS_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x167c));
	d2_SetForm(dlg, 2);
	if (DISMISS_ENTITIES[gm_LocalPlayerSlot].gender.u8 == 0) {
		v = DISMISS_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x253;
	}
	else {
		v = DISMISS_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x27b;
	}
	io_AppendText((char*) (0x167f), v, 8, *target);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == DISMISS_ACCEPT) {
			s.x4 = *(int*) (target + 2);
			s.x0 = 1;
			DISMISS_EXECUTE((char*) &DISMISS_ENTITIES[gm_LocalPlayerSlot], &s);
			d2_DialogCloseRequested = 3;
			r = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunOfficeDismissalDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}
