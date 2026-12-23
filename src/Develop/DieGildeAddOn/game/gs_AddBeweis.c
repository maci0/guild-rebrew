#include "Develop/DieGildeAddOn/game/evidence_link.h"

/* SIZE 0x8 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];

int sprintf(char* buf, const char* fmt, ...);

/* ADDRESS: GOLDDETL 0x004e1810 */
/* ADDRESS: GOLDDE 0x004f3640 */
int gs_AddBeweis(int evidence_key, int owner)
{
	char buf[0x200];
	int slot;

	slot = gs_AllocEvidenceSlot(owner, evidence_key);
	if (slot > -1) {
		cm_CrimeEvidenceLinks[slot].owner = owner;
		cm_CrimeEvidenceLinks[slot].key = evidence_key;
		sprintf(buf, "gs_AddBeweis(): Executed---- owner = %i, st_id = %i, slot = %i", owner, evidence_key, slot);
		return 1;
	}
	return 0;
}
