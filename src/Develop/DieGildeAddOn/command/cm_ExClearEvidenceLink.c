#include "Develop/DieGildeAddOn/command/cm_clear_evidence_link_cmd.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"

/* ADDRESS: GOLD 0x004c9110 */
/* ADDRESS: GOLDTL 0x004c9cb0 */
/* ADDRESS: GOLDDETL 0x004b7490 */
/* ADDRESS: GOLDDE 0x004c9110 */
int cm_ExClearEvidenceLink(CM_CLEAR_EVIDENCE_LINK_CMD* command, char* response)
{
	int i;

	for (i = 0; i < 0x800; i++) {
		if (cm_CrimeEvidenceLinks[i].owner == command->owner_id && cm_CrimeEvidenceLinks[i].key == command->key) {
			cm_CrimeEvidenceLinks[i].owner = -1;
			cm_CrimeEvidenceLinks[i].key = -1;
			if (response != 0) {
				*response = 1;
			}
			return 0;
		}
	}
	return 1;
}
