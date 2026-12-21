#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_Berufe_Messagebox_Meisterpruefung[];
extern char str_empty[];

int gm_CompareGameTime(pos14_7f4c00* first_time, char* second_time);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void he_FreeAction(char*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Msx/msx.h"
void d3snd_QueueSound(int, int, char*, int, int);
int io_AppendText(char*, ...);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);

#if defined(REBREW_GOLD)
#define NOTICE_ACCEPT_ACTION 0
#else
#define NOTICE_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x0054b250 */
/* ADDRESS: GOLDDE 0x0055cc10 */
void he_RunMeisterpruefungNotice(char* u)
{
	ENTITY_SLOT* h;
	int lvl;
	int n;
	int r;
	int text;
	OBJECT_INSTANCE* q;

	if (gm_CompareGameTime(&gm_GameTime, u + 0x52) < 0) {
		return;
	}
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		d2_CreateActionPopupSlot(u, 0, 0, str_Berufe_Messagebox_Meisterpruefung, 0x5fd);
		if (*(char**) (u + 0x74) == 0) {
			he_FreeAction(u);
			return;
		}
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h != 0) {
			lvl = gm_GetOppositeStatIndex(h->occupation_code.u8) + 1;
			text = h->gender.c ? 0x15ab : 0x159b;
			n = gm_MapEntityStatRange(h->occupation_code.u8);
			if (h->gender.c == 0) {
				if (n <= 0xc) {
					r = sb_FindBankByName("BERUF_TRAINING_SPIELER_MAENNLICH");
					d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_MAENNLICH", n - 1, 0);
				}
				else {
					r = sb_FindBankByName("ADDON_BERUF_TRAINING_SPIELER_MAENNLICH");
					d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_MAENNLICH", n - 0xd, 0);
				}
			}
			else if (n <= 0xc) {
				r = sb_FindBankByName("BERUF_TRAINING_SPIELER_WEIBLICH");
				d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_WEIBLICH", n - 1, 0);
			}
			else {
				r = sb_FindBankByName("ADDON_BERUF_TRAINING_SPIELER_WEIBLICH");
				d3snd_QueueSound(-8, r, "BERUF_TRAINING_SPIELER_WEIBLICH", n - 0xd, 0);
			}
			io_AppendText((char*) (0x159a), h->entity_index.u16, lvl + 0x1556, n + text, 4);
		}
		(((HE_ACTION_RECORD*) u)->action_state)++;
		break;
	case 1:
		if (he_ActivePromptActorId != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
			break;
		}
		if (d2_DialogButtonAction == NOTICE_ACCEPT_ACTION) {
			h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
			if (h->current_building.p != 0) {
				q = gm_QueryEntities(*(int*) (h->current_building.p + 0x5d), 2, 0, 0x13, 6);
				d2_EnterBuildingObjekt(h->current_building.p, q->entity_id.s32, str_empty);
			}
			d2_CloseActionPopup(u);
			he_FreeAction(u);
			return;
		}
		else if (d2_DialogButtonAction != 1) {
			break;
		}
	case -2:
	case -1:
		d2_CloseActionPopup(u);
		he_FreeAction(u);
		break;
	}
}
