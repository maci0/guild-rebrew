#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"

STRAFTAT_RECORD cm_CrimeRecords[512];
CRIME_EVIDENCE_LINK cm_CrimeEvidenceLinks[0x800];

/* ADDRESS: GOLD 0x004f4350 */
/* ADDRESS: GOLDTL 0x004f6740 */
/* ADDRESS: GOLDDETL 0x004e2520 */
/* ADDRESS: GOLDDE 0x004f4350 */
void cm_InitCrimeRecords(void)
{
	int i;

	cm_LastCrimeId = 0;
	for (i = 0; i < 512; i++) {
		cm_CrimeRecords[i].target_id = -1;
		cm_CrimeRecords[i].owner_id = -1;
		cm_CrimeRecords[i].id = -1;
		cm_CrimeRecords[i].state = 0;
	}
	for (i = 0; i < 0x800; i++) {
		cm_CrimeEvidenceLinks[i].owner = -1;
		cm_CrimeEvidenceLinks[i].key = -1;
	}
}
