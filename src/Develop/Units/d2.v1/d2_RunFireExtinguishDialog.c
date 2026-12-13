#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"


int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
int gm_SearchTable67(int);
int d2_CheckActionBlocker(char*, int);
void gm_ModifyHealth(int, int);
void d2_SetFormVisibility(int, int);
double gm_RandomFloat01(void);
int d2_ShowModalMessageBox(int, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
int cm_SendSetHE(int, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLDDE)
#define FIRE_SUCCESS_SLOT 0x145025c
#else
#define FIRE_SUCCESS_SLOT 0x14ab2fc
#endif

#if defined(REBREW_GOLD)
#define FIRE_CONFIRM_ACTION 0
#else
#define FIRE_CONFIRM_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x005c3cc0 */
/* ADDRESS: GOLDDE 0x005a6100 */
void d2_RunFireExtinguishDialog(BUILDING_RECORD* e)
{
	BUILDING_RECORD* b;
	HE_ACTION_RECORD* ent;
	int win;
	int id;
	int base;
	int h1;
	int h2;
	int h3;
	int cur;
	int n;
	float p;

	b = e;
	id = b->entity_id.s32;
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Brand_loeschen");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 1);
	io_AppendText((char*) (0x17e4), b);
	d2_SetForm(win, 2);
	base = io_AppendText((char*) (0x17e5), 1, 2, 4);
	h1 = d2_GetWindowListItem(win, 2, base);
	h2 = d2_GetWindowListItem(win, 2, base + 1);
	h3 = d2_GetWindowListItem(win, 2, base + 2);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		cur = gm_SearchTable67(id);
		if ((b->f_5a.u8[1] & 4) != 0 || cur == 0) {
			n = 1;
			d2_DialogCloseRequested = n;
		}
		else {
			n = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == FIRE_CONFIRM_ACTION) {
			if (d2_CurrentElementId == h1) {
				p = 0.2f;
			}
			else if (d2_CurrentElementId == h2) {
				p = 0.5f;
				n = 2;
			}
			else if (d2_CurrentElementId == h3) {
				p = 0.8f;
				n = 4;
			}
			else {
				goto next;
			}
			if (d2_CheckActionBlocker(
					(char*) gm_EntitySlotTable + gm_LocalPlayerSlot * sizeof(ENTITY_RECORD_VIEW),
					n
				)) {
				gm_ModifyHealth(gm_EntityIdField[gm_LocalPlayerSlot], -n);
				d2_SetFormVisibility(win, 0);
				if (gm_RandomFloat01() < p) {
					ent = he_StartHandlungSearch(1, 0, 0x4f);
					if (ent != 0) {
						do {
							if (ent->f_ac.s32 == b->entity_id.s32) {
								ent->f_84 = cm_SendSetHE(-1, (int) ent);
								d2_ShowModalMessageBox((*(int*) FIRE_SUCCESS_SLOT), 4);
								goto done;
							}
							ent = he_fn_Handlung();
						} while (ent != 0);
					}
				done:
					d2_DialogCloseRequested = 1;
					d2_SetFormVisibility(win, 1);
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[0x17f8], 4);
					d2_SetFormVisibility(win, 1);
				}
			}
		}
		else if (d2_DialogButtonAction == n) {
			d2_DialogCloseRequested = n;
		}
	next:
		if (main_RunFrameLoop((void*) d2_RunFireExtinguishDialog, 0x677c7) == 0) {
			break;
		}
	} while (1);
	d2_DestroyForm(win);
}
