


#include "Develop/Unassigned/evidence_link.h"




// SIZE 0x8

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/cm_link_evidence_cmd.h"
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];

int __cdecl gs_AllocEvidenceSlot(int, int);

/* ADDRESS: GOLDDE 0x004b7450 */
int __cdecl cm_ExLinkEvidence(CM_LINK_EVIDENCE_CMD* cmd, char* response)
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
