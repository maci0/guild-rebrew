/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

extern char* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_0_03;
extern char str_Berufe_Messagebox_Meisterpruefung[];

int gm_CompareGameTime(pos14_7f4c00* first_time, char* second_time);
void he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/spiel.h"
void cm_RequestMoveCredits(int, int, unsigned char, int);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);

#if defined(REBREW_GOLD)
#define PROMPT_ACCEPT_ACTION 0
#else
#define PROMPT_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x00536bd0 */
/* ADDRESS: GOLD 0x005487c0 */
/* ADDRESS: GOLDDE 0x005485b0 */
void he_RunMeisterpruefungPrompt(char* u)
{
	int v;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		if (gm_CompareGameTime(&gm_GameTime, u + 0x44) == -1) {
			return;
		}
		switch (((HE_ACTION_RECORD*) u)->action_state) {
		case 0:
			v = (gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house) * flt_0_03);
			if (*(char**) (u + 0x74) == 0) {
				d2_CreateActionPopupSlot(u, 0, 0, str_Berufe_Messagebox_Meisterpruefung, 0x5ec);
			}
			d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
			io_AppendText((char*) ((int) str_dollar_C));
			io_AppendText((char*) (0x10b1), ((HE_ACTION_RECORD*) u)->house, v);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			break;
		case 1:
			if (*(char**) (u + 0x74) == 0) {
				((HE_ACTION_RECORD*) u)->action_state = 0;
				return;
			}
			if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == PROMPT_ACCEPT_ACTION) {
				cm_RequestMoveCredits(
					*(int*) (gm_CityEntity + 4),
					((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
					gm_ActiveTownIndex,
					(gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house) * flt_0_03)
				);
				gm_AdjustOfficeHoldersFavor(((HE_ACTION_RECORD*) u)->house, 8);
				d2_CloseActionPopup(u);
				he_FreeAction(u);
				return;
			}
			if (d2_DialogButtonAction == 1) {
				gm_AdjustOfficeHoldersFavor(((HE_ACTION_RECORD*) u)->house, -6);
				d2_CloseActionPopup(u);
				he_FreeAction(u);
			}
			break;
		}
	}
	else {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
	}
}
