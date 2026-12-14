#include "Develop/DieGildeAddOn/game/game_timestamp.h"

#include <string.h>

/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* Native zero-fill spans this LightState through
 * ai_TrackedGoodPlanEntries (0xb00 bytes); no field accessed here. */
extern LightState ai_MeisterDebugState;
#include "Develop/DieGildeAddOn/game/entity_record.h"

int gm_CompareGameTime(GAME_TIMESTAMP*, GAME_TIMESTAMP*);

/* ADDRESS: GOLD 0x004c88a0 */
/* ADDRESS: GOLDTL 0x004c9440 */
/* ADDRESS: GOLDDE 0x004b6c20 */
int cm_ExAdvanceGameTick(char* x, char* out)
{
	int i;

	if (gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_GameTime), (GAME_TIMESTAMP*) (x + 0x10)) < 0) {
		(*(GAME_TIMESTAMP*) &gm_GameTime) = *(GAME_TIMESTAMP*) (x + 0x10);
		if (he_ActionsTickEnabled != 0) {
			he_RunDueActions();
		}
		if (gm_PopulationTickEnabled != 0) {
			gm_StepCityPopulation();
			if ((*(GAME_TIMESTAMP*) &gm_GameTime).minute % 6 == 0) {
				gm_CollectPopulationStats();
			}
		}
		if (ai_TickEnabled != 0) {
			ai_UpdateAllEntityDrives();
		}
		memset(&ai_MeisterDebugState, 0, 0xb00);
		if (ai_TickEnabled != 0) {
			ai_DispatchedTradeCount = 0;
			for (i = 0; i < 0x300; i++) {
				if (*(unsigned short*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i])) != 0xffff) {
					ai_EvaluateMeister(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]));
				}
			}
			ai_StepEntityTurns();
		}
		gm_TickStampedItems();
		gm_UpdateGraveyardFlags();
	}
	if (out != 0) {
		*out = 1;
	}
	return 0;
}
