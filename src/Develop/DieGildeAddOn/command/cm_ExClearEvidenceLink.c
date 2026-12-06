


#include "Develop/DieGildeAddOn/game/evidence_link.h"


/* SIZE 0x8 */

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/cm_clear_evidence_link_cmd.h"
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];

/* ADDRESS: GOLDDE 0x004b7490 */
int cm_ExClearEvidenceLink(CM_CLEAR_EVIDENCE_LINK_CMD* command, char* response)
{
	int i;

	for (i = 0; i < 0x800; i++) {
		if (cm_CrimeEvidenceLinks[i].owner == command->f_14 && cm_CrimeEvidenceLinks[i].key == command->f_10) {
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
