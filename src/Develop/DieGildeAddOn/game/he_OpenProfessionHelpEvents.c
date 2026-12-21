/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern short g_77e0a4;
extern int g_77e0a8;

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00555fc0 */
/* ADDRESS: GOLDDE 0x005679b0 */
void he_OpenProfessionHelpEvents(char* o)
{
	int k;

	k = gm_MapEntityStatRange(
		((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->stat_category
	);
	if (k == 1 || k == 2 || k == 3) {
		he_OpenHelpEvents("help_events_hw");
	}
	else if (k == 5 || k == 6) {
		he_OpenHelpEvents("help_events_alpa");
	}
	else if (k == 7) {
		he_OpenHelpEvents("help_events_kirche");
	}
	else if (k == 4) {
		he_OpenHelpEvents("help_events_wirt");
	}
	else if (k == 11) {
		he_OpenHelpEvents("help_events_dieb");
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	*(int*) (o + 0x52) = (*(int*) he_HelpEvents);
	*(short*) (o + 0x56) = g_77e0a4;
	*(int*) (o + 0x58) = g_77e0a8;
}
