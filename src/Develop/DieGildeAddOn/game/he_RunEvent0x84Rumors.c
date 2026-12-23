/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned char io_OptHints;
extern char he_RumorMessageOrder[];
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
unsigned short gm_RandomMod(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00556210 */
/* ADDRESS: GOLDDE 0x00567c00 */
void he_RunEvent0x84Rumors(char* u)
{
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	case 0:
		if (io_OptHints != 0) {
			he_PostEntityMessage(
				(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->entity_id,
				-1,
				txt_TextEntries[8348 + (((int*) he_RumorMessageOrder)[((HE_ACTION_RECORD*) u)->f_ac.s32])],
				0,
				0x5f9,
				0
			);
			(((HE_ACTION_RECORD*) u)->f_ac.s32)++;
			if (((HE_ACTION_RECORD*) u)->f_ac.s32 > 0x1a) {
				((HE_ACTION_RECORD*) u)->action_state = 1;
			}
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), gm_RandomMod(4) + 8, 0, 0);
		}
		else {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		}
		break;
	}
}
