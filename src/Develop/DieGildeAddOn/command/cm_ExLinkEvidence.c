#include "Develop/DieGildeAddOn/game/evidence_link.h"

/* SIZE 0x8 */

#include "Develop/DieGildeAddOn/command/cm_link_evidence_cmd.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

/* ADDRESS: GOLD 0x004c90d0 */
/* ADDRESS: GOLDTL 0x004c9c70 */
/* ADDRESS: GOLDDETL 0x004b7450 */
/* ADDRESS: GOLDDE 0x004c90d0 */
int cm_ExLinkEvidence(CM_LINK_EVIDENCE_CMD* command, char* response)
{
	int index;

	index = gs_AllocEvidenceSlot(command->owner_id, command->key);
	if (index > -1) {
		cm_CrimeEvidenceLinks[index].owner = command->owner_id;
		cm_CrimeEvidenceLinks[index].key = command->key;
	}
	if (response != 0) {
		*response = 1;
	}
	return 0;
}
