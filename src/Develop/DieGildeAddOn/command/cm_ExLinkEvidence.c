#include "Develop/DieGildeAddOn/game/evidence_link.h"


/* SIZE 0x8 */

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/cm_link_evidence_cmd.h"


/* ADDRESS: GOLD 0x004c90d0 */
/* ADDRESS: GOLDTL 0x004c9c70 */
/* ADDRESS: GOLDDE 0x004b7450 */
int cm_ExLinkEvidence(CM_LINK_EVIDENCE_CMD* cmd, char* response)
{
	int index;

	index = gs_AllocEvidenceSlot(cmd->f_14, cmd->f_10);
	if (index > -1) {
		cm_CrimeEvidenceLinks[index].owner = cmd->f_14;
		cm_CrimeEvidenceLinks[index].key = cmd->f_10;
	}
	if (response != 0) {
		*response = 1;
	}
	return 0;
}
