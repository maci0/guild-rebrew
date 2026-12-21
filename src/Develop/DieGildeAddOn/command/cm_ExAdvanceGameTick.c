#include "Develop/DieGildeAddOn/game/game_timestamp.h"

#include <string.h>
#pragma intrinsic(memset)

/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* Native zero-fill spans this LightState through
 * ai_TrackedGoodPlanEntries (0xb00 bytes); no field accessed here. */
extern LightState ai_MeisterDebugState;
#include "Develop/DieGildeAddOn/game/entity_record.h"

int gm_CompareGameTime(GAME_TIMESTAMP* first_time, GAME_TIMESTAMP* second_time);

/* ADDRESS: GOLD 0x004c88a0 */
/* ADDRESS: GOLDTL 0x004c9440 */
/* ADDRESS: GOLDDETL 0x004b6c20 */
/* ADDRESS: GOLDDE 0x004c88a0 */
int cm_ExAdvanceGameTick(char* packet, char* result)
{
	int slot_index;
	ENTITY_RECORD_VIEW* slot;

	if (gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_GameTime), (GAME_TIMESTAMP*) (packet + 0x10)) < 0) {
		(*(GAME_TIMESTAMP*) &gm_GameTime) = *(GAME_TIMESTAMP*) (packet + 0x10);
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
			for (slot_index = 0; slot_index < 0x300; slot_index++) {
				slot = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[slot_index];
				if (slot->entity_index != 0xffff) {
					ai_EvaluateMeister((char*) slot);
				}
			}
			ai_StepEntityTurns();
		}
		gm_TickStampedItems();
		gm_UpdateGraveyardFlags();
	}
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
