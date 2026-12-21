/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

char* ahm_GetWorkshopOwner(char*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_AmountToUnits(int, unsigned char);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_CheckEntityStock(ENTITY_RECORD*, int, unsigned char);
void ahm_SendSetFloatValue(char*, float);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0056c4c0 */
/* ADDRESS: GOLDDE 0x0057de60 */
int d2_RunDomizilSkillDialog(char* e, int* unused)
{
	int r;
	int ok;
	int c;
	int n;
	float f;
	int cancel;
	int tenth;
	char* p;
	int h;
	int line;
	int s;

	r = 0;
	n = ahm_CalcWorkshopOutputScore(e);
	tenth = n / 10;
	p = ahm_GetWorkshopOwner(e);
	if (p == 0) {
		return 0;
	}
	f = ahm_GetEssenceValue(p, 3);
	h = d2_LoadForm(0, 0, "Locations\\Domizil\\skill");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	line = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x403a), 0x182, gm_ActiveTownIndex));
	d2_SetElementValue(
		line,
		gm_AmountToUnits(tenth, gm_ActiveTownIndex),
		gm_AmountToUnits(n, gm_ActiveTownIndex),
		gm_AmountToUnits(tenth, gm_ActiveTownIndex)
	);
	d2_SetForm(h, 2);
	s = io_AppendText((char*) (0x403b));
	ok = d2_GetWindowListItem(h, 2, s);
	cancel = d2_GetWindowListItem(h, 2, s + 1);
	d2_DialogButtonAction = -1;
	do {
		p = ahm_GetWorkshopOwner(e);
		if (p == 0) {
			d2_DialogCloseRequested = 1;
			main_RunFrameLoop(d2_RunDomizilSkillDialog, 0x20007);
			d2_DestroyForm(h);
			return 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				c = gm_ConvertUnitsToAmount(d2_GetControlValue(line), gm_ActiveTownIndex);
				if (gm_CheckEntityStock(
						((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						c,
						gm_ActiveTownIndex
					) != 0) {
					ahm_SendSetFloatValue(p, (float) c / n * f * 0.75f);
					r = 1;
					d2_DialogCloseRequested = 1;
					cm_RequestMoveCredits(
						*(int*) (p + 4),
						(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->entity_id,
						gm_ActiveTownIndex,
						c
					);
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunDomizilSkillDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	return r;
}
