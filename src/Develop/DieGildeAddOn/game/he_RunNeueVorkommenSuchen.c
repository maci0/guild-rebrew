#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void he_FreeAction(char*);

#if defined(REBREW_GOLD)
#define NEW_RESOURCE_DISMISS 0
#else
#define NEW_RESOURCE_DISMISS 2
#endif

/* ADDRESS: GOLDDETL 0x00558d20 */
/* ADDRESS: GOLDDE 0x0056a710 */
void he_RunNeueVorkommenSuchen(char* e)
{
	int id;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		id = ((HE_ACTION_RECORD*) e)->f_ac.s32;
		d2_CreateActionPopupSlot(e, 0, 0, "Misc\\EventMessagebox", 0x5f2);
		d2_SetForm(*(int*) (*(char**) (e + 0x74) + 8), 0);
		io_AppendText("HE_NEUE_VORKOMMEN_SUCHEN_MSG: Ich bin ein Bug !!! %s gefunden!!", id * 2 + 0x9a8);
		((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		return;
	case 1:
		if (he_ActivePromptActorId != *(int*) (*(char**) (e + 0x74) + 8) || d2_DialogButtonAction == -1 ||
			d2_DialogButtonAction != NEW_RESOURCE_DISMISS) {
			return;
		}
		/* fall through */
	case -2:
	case -1:
		d2_CloseActionPopup(e);
		he_FreeAction(e);
	}
}
