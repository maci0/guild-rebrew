#include <string.h>

/* SIZE 0xf8 */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x26];
	unsigned char code;
	char pad37[0x21];
	unsigned char who;
	char pad59[3];
	int other;
	char pad60[0x98];
};

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"

int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);
void he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/spiel.h"
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void cm_SendCopyEntityData(struct msg*);

#if defined(REBREW_GOLD)
#define EXAM_ACCEPT_BUTTON 0
#else
#define EXAM_ACCEPT_BUTTON 2
#endif

/* ADDRESS: GOLDDETL 0x00536db0 */
/* ADDRESS: GOLDDE 0x00548790 */
void he_RunMeisterpruefungExam(char* u)
{
	int t;
	struct msg m;
	int v;

	if (((HE_ACTION_RECORD*) u)->action_state == -1 || ((HE_ACTION_RECORD*) u)->action_state == -2) {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
		return;
	}
	if (gm_CompareGameTime(&gm_GameTime, (pos14_7f4c00*) (u + 0x44)) == -1) {
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		t = gm_CalcPersonWealth(((HE_ACTION_RECORD*) u)->house);
		v = (t * 0.05f);
		((HE_ACTION_RECORD*) u)->f_b0 = v;
		if (*(char**) (u + 0x74) == 0) {
			d2_CreateActionPopupSlot(u, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		}
		if (*(char**) (u + 0x74) == 0) {
			he_FreeAction(u);
			return;
		}
		d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
		io_AppendText((char*) ((int) "$C"));
		io_AppendText((char*) (0x10b4), ((HE_ACTION_RECORD*) u)->house, v);
		((HE_ACTION_RECORD*) u)->action_state = 1;
		break;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, (pos14_7f4c00*) (u + 0x52)) > 0) {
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
		if (d2_DialogButtonAction == EXAM_ACCEPT_BUTTON) {
			memset(&m, 0, sizeof(m));
			v = ((HE_ACTION_RECORD*) u)->f_b0;
			cm_RequestTransferCurrencyNoKill(
				((ENTITY_RECORD*) gm_CityEntity)->entity_id,
				((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
				gm_ActiveTownIndex,
				v
			);
			m.kind = 0x56;
			m.target = -1;
			m.code = 0x11;
			m.who = 4;
			m.other = v;
			m.owner = ((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id;
			cm_SendCopyEntityData(&m);
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		if (d2_DialogButtonAction == 1) {
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		break;
	}
}
