/* SIZE 0x10 */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct step {
	int when;
	short dur;
	short pad;
	int arg;
	int msg;
};

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char he_HelpEvents[];
extern char io_OptHelpEvents;
#include "Develop/DieGildeAddOn/game/game_player.h"

extern char* txt_TextEntries[];

int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00556090 */
/* ADDRESS: GOLDDE 0x00567a80 */
void he_RunEvent0x83TextQueue(char* u)
{
	int t;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	case 0:
		t = ((struct step*) he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].msg;
		if (t != 0 && t != -1 && io_OptHelpEvents != 0) {
			he_PostEntityMessage(
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
				-1,
				txt_TextEntries[t],
				0x40,
				0x5f9,
				0
			);
		}
		(((HE_ACTION_RECORD*) u)->f_ac.s32)++;
		if (((struct step*) he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].msg == 0) {
			((HE_ACTION_RECORD*) u)->action_state = 1;
			return;
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) u)->f_52 = ((struct step*) he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].when;
		((HE_ACTION_RECORD*) u)->f_56.s16 = ((struct step*) he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].dur;
		((HE_ACTION_RECORD*) u)->f_58 = ((struct step*) he_HelpEvents)[((HE_ACTION_RECORD*) u)->f_ac.s32].arg;
		break;
	}
}
