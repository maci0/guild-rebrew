// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct house {
	char pad0[0x1cc];
	unsigned char flags;
	char pad1cd[0x4f];
};

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_Berufe_Messagebox_Meisterpruefung[];
extern char str_NACHRICHTEN_FRIEDHOF_09[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl he_FreeAction(char*);
int __cdecl gm_CompareGameTime(pos14_7f4c00*, char*);
void __cdecl he_DeclineDeathPactPayment(char*, struct house*);
void __cdecl he_AcceptDeathPactPayment(char*, struct house*);
int __cdecl d2_CreateActionPopupSlot(char*, int, int, char*, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d3snd_QueueSound(int, int, char*, int, int);

#if defined(REBREW_GOLD)
#define DEATH_PACT_ACCEPT 0
#else
#define DEATH_PACT_ACCEPT 2
#endif

/* ADDRESS: GOLDDE 0x0055f2c0 */
void __cdecl he_HandleDeathPactPrompt(char* u)
{
	ENTITY_SLOT* h;
	char* p;

	p = u + 0xac;
	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || (((struct house*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].flags & 1) != 0) {
		((HE_ACTION_RECORD*) u)->f_70 = -2;
	}
	if (((HE_ACTION_RECORD*) u)->f_70 == -2) {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->f_70) {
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
		((HE_ACTION_RECORD*) u)->f_70 = 1;
		break;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, u + 0x52) > 0) {
			he_DeclineDeathPactPayment(p, &((struct house*)gm_EntitySlotTable)[gm_LocalPlayerSlot]);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			break;
		}
		if (*(char**) (u + 0x74) == 0) {
			((HE_ACTION_RECORD*) u)->f_70 = 0;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
			return;
		}
		if (d2_DialogButtonAction == DEATH_PACT_ACCEPT) {
			he_AcceptDeathPactPayment(p, &((struct house*)gm_EntitySlotTable)[gm_LocalPlayerSlot]);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		if (d2_DialogButtonAction == 1) {
			he_DeclineDeathPactPayment(p, &((struct house*)gm_EntitySlotTable)[gm_LocalPlayerSlot]);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
		}
		break;
	}
}
