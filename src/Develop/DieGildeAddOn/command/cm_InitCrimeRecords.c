#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"
#pragma pack(push, 1)
typedef Rec2d_9a3800 Rec2d;
/* SIZE 0x2d */
#pragma pack(pop)

extern Rec2d_9a3800 cm_CrimeRecords[512];

/* ADDRESS: GOLD 0x004f4350 */
/* ADDRESS: GOLDTL 0x004f6740 */
/* ADDRESS: GOLDDE 0x004e2520 */
void cm_InitCrimeRecords(void)
{
	int i;

	cm_LastCrimeId = 0;
	for (i = 0; i < 512; i++) {
		cm_CrimeRecords[i].x16 = -1;
		cm_CrimeRecords[i].x12 = -1;
		cm_CrimeRecords[i].id = -1;
		cm_CrimeRecords[i].x25 = 0;
	}
	for (i = 0; i < 0x800; i++) {
		cm_CrimeEvidenceLinks[i].owner = -1;
		cm_CrimeEvidenceLinks[i].key = -1;
	}
}
