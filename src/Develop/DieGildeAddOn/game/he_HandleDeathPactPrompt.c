/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct house {
	char pad0[0x1cc];
	unsigned char flags;
	char pad1cd[0x4f];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_Berufe_Messagebox_Meisterpruefung[];
extern char str_NACHRICHTEN_FRIEDHOF_09[];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void he_FreeAction(char*);
int gm_CompareGameTime(pos14_7f4c00* first_time, char* second_time);
void he_DeclineDeathPactPayment(char*, struct house*);
void he_AcceptDeathPactPayment(char*, struct house*);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d3snd_QueueSound(int, int, char*, int, int);

#if defined(REBREW_GOLD)
#define DEATH_PACT_ACCEPT 0
#else
#define DEATH_PACT_ACCEPT 2
#endif

/* ADDRESS: GOLDDETL 0x0055f2c0 */
/* ADDRESS: GOLDDE 0x00570cc0 */
void he_HandleDeathPactPrompt(char* u)
{
	ENTITY_SLOT* h;
	char* p;

	p = u + 0xac;
	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || (((struct house*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].flags & 1) != 0) {
		((HE_ACTION_RECORD*) u)->action_state = -2;
	}
	if (((HE_ACTION_RECORD*) u)->action_state == -2) {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
		return;
	}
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
		io_AppendText((char*) (0x40fd), h->entity_index.u16, ((HE_ACTION_RECORD*) u)->f_b8);
		d3snd_QueueSound(-7, 0, str_NACHRICHTEN_FRIEDHOF_09, -1, 0);
		((HE_ACTION_RECORD*) u)->action_state = 1;
		break;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, u + 0x52) > 0) {
			he_DeclineDeathPactPayment(p, &((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			break;
		}
		if (*(char**) (u + 0x74) == 0) {
			((HE_ACTION_RECORD*) u)->action_state = 0;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
			return;
		}
		if (d2_DialogButtonAction == DEATH_PACT_ACCEPT) {
			he_AcceptDeathPactPayment(p, &((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		if (d2_DialogButtonAction == 1) {
			he_DeclineDeathPactPayment(p, &((struct house*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
		}
		break;
	}
}
