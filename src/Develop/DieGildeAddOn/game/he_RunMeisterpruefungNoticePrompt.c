/* SIZE 0x2f4 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern trade_868080 gm_CityDisplayNames[];
extern char str_Berufe_Messagebox_Meisterpruefung[];

int gm_CompareGameTime(pos14_7f4c00* first_time, char* second_time);
void he_FreeAction(char*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);

#ifdef REBREW_GOLD
#define MEISTER_DLG_ACCEPT_ACTION 0
#else
#define MEISTER_DLG_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x005406c0 */
/* ADDRESS: GOLDDE 0x00552090 */
void he_RunMeisterpruefungNoticePrompt(char* u)
{
	HE_ACTION_RECORD* o;

	if (((HE_ACTION_RECORD*) u)->action_state != -1 && ((HE_ACTION_RECORD*) u)->action_state != -2) {
		switch (((HE_ACTION_RECORD*) u)->action_state) {
		case 0:
			if (*(char**) (u + 0x74) == 0) {
				d2_CreateActionPopupSlot(u, 0, 0, str_Berufe_Messagebox_Meisterpruefung, 0x5ec);
			}
			if (*(char**) (u + 0x74) == 0) {
				he_FreeAction(u);
				return;
			}
			d2_CenterDialogWindows(*(int*) (*(char**) (u + 0x74) + 8));
			d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
			io_AppendText((char*) ((int) str_dollar_C));
			io_AppendText((char*) (0x10b9), &gm_CityDisplayNames[gm_ActiveTownIndex], ((HE_ACTION_RECORD*) u)->house);
			((HE_ACTION_RECORD*) u)->action_state = 1;
			break;
		case 1:
			if (gm_CompareGameTime(&gm_GameTime, u + 0x52) > 0) {
				d2_CloseActionPopup(u);
				he_FreeAction(u);
				return;
			}
			if (*(char**) (u + 0x74) == 0) {
				((HE_ACTION_RECORD*) u)->action_state = 0;
				return;
			}
			if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == MEISTER_DLG_ACCEPT_ACTION) {
				o = he_StartHandlungSearch(2, 2, ((HE_ACTION_RECORD*) u)->house, 1, ((HE_ACTION_RECORD*) u)->f_b0);
				o->f_b0 = 1;
				d2_CloseActionPopup(u);
				he_FreeAction(u);
				return;
			}
			if (d2_DialogButtonAction == 1) {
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
