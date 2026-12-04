#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct
{
	int x0;
	int x4;
	char pad8[0xc];
} Req;
// SIZE 0x14

extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char gm_EntitySlotTable[];
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction;
extern char s_6aaf90[];
extern unsigned char g_slot_table[414720];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl io_AppendText(char*, ...);
void __cdecl amt_HandleOfficeAction(char*, Req*);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void __cdecl d2_CenterTopLevelWindows(int);
void __cdecl d2_FreeWindowSlot(int);
void __cdecl d2_UpdateWindowSpriteBounds(int);
unsigned int __cdecl amt_ExecuteOfficeAction(char*, unsigned int*);
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define DISMISS_FORM ((char*)0x62be50)
#define DISMISS_ACCEPT 0
#define DISMISS_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#define DISMISS_BOUNDS d2_UpdateWindowSpriteBounds
#define DISMISS_EXECUTE(e, r) amt_ExecuteOfficeAction(e, (unsigned int*)(r))
#else
#define DISMISS_FORM s_6aaf90
#define DISMISS_ACCEPT 2
#define DISMISS_ENTITIES ((ENTITY_SLOT*)gm_EntitySlotTable)
#define DISMISS_BOUNDS d2_InitWindowBounds
#define DISMISS_EXECUTE(e, r) amt_HandleOfficeAction(e, r)
#endif
/* ADDRESS: GOLD 0x005a1540 */
/* ADDRESS: GOLDDE 0x0058f370 */
int __cdecl d2_RunOfficeDismissalDialog(unsigned short* target)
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
	} else {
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
			DISMISS_EXECUTE((char*)&DISMISS_ENTITIES[gm_LocalPlayerSlot], &s);
			d2_DialogCloseRequested = 3;
			r = 1;
		} else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunOfficeDismissalDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}
