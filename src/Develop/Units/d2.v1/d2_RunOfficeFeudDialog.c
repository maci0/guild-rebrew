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
void __cdecl d2_UpdateWindowSpriteBounds(int);
unsigned int __cdecl amt_ExecuteOfficeAction(char*, unsigned int*);
#define FEUD_FORM ((char*)0x62be50)
#define FEUD_ACCEPT 0
#define FEUD_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#define FEUD_BOUNDS d2_UpdateWindowSpriteBounds
#define FEUD_EXECUTE(e, r) amt_ExecuteOfficeAction(e, (unsigned int*)(r))
#else
#define FEUD_FORM s_6aaf90
#define FEUD_ACCEPT 2
#define FEUD_ENTITIES ((ENTITY_SLOT*)gm_EntitySlotTable)
#define FEUD_BOUNDS d2_InitWindowBounds
#define FEUD_EXECUTE(e, r) amt_HandleOfficeAction(e, r)
#endif
/* ADDRESS: GOLD 0x005a17c0 */
/* ADDRESS: GOLDDE 0x0058f5f0 */
void __cdecl d2_RunOfficeFeudDialog(int a1)
{
	Req s;
	int dlg;
	int v;

	dlg = d2_LoadForm(0, 0, FEUD_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 0);
	FEUD_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1674));
	d2_SetForm(dlg, 2);
	if (FEUD_ENTITIES[gm_LocalPlayerSlot].gender.u8 == 0) {
		v = FEUD_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x253;
	} else {
		v = FEUD_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x27b;
	}
	io_AppendText((char*) (0x1677), v, 8, a1 + 0x1663);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == FEUD_ACCEPT) {
			s.x0 = 4;
			s.x4 = a1;
			FEUD_EXECUTE((char*)&FEUD_ENTITIES[gm_LocalPlayerSlot], &s);
			d2_DialogCloseRequested = 2;
		} else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunOfficeFeudDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}
