#include "Develop/DieGildeAddOn/game/evidence_link.h"

/* SIZE 0x8 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
extern char str_gs_AddBeweis_Executed_owner_i_st_id_i_slot_i[];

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
		sprintf(buf, str_gs_AddBeweis_Executed_owner_i_st_id_i_slot_i, owner, evidence_key, slot);
		return 1;
	}
	return 0;
}
