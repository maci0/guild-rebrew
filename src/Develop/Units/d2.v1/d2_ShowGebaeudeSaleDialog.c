#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl he_FreeAction(void*);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, ...);
BUILDING_RECORD* __cdecl gm_SearchTable67(int);

#ifdef REBREW_GOLD
#define SALE_CONFIRM_ACTION 0
#else
#define SALE_CONFIRM_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x005c2910 */
/* ADDRESS: GOLDDE 0x005a4d50 */
void __cdecl d2_ShowGebaeudeSaleDialog(char* e)
{
	int win;
	HE_ACTION_RECORD* u;
	int id;
	int saved;
	int r;

	id = ((BUILDING_RECORD*) e)->entity_id.s32;
	u = he_StartHandlungSearch(1, 0, 0x1b);
	while (u != 0 && u->f_ac.s32 != ((BUILDING_RECORD*) e)->entity_id.s32) {
		u = he_fn_Handlung();
	}
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 2);
	saved = d2_GetWindowListItem(win, 2, io_AppendText((char*) (0x17cc), e, u->f_b0));
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop((void*) 0, 0x677c7);
	do {
		r = (int) gm_SearchTable67(id);
		if ((((BUILDING_RECORD*) e)->f_5a.u16 & 0x0400) || r == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == SALE_CONFIRM_ACTION) {
			if (d2_CurrentElementId == saved) {
				cm_RequestChangeBits(((BUILDING_RECORD*) e)->entity_id.s32, 0x5a, 2, 0, 2);
				he_FreeAction(u);
				d2_DialogCloseRequested = 1;
			}
		} else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowGebaeudeSaleDialog, 0x677c7) != 0);
	d2_DestroyForm(win);
}
