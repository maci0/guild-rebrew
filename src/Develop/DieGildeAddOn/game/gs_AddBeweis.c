#include "Develop/Unassigned/evidence_link.h"


// SIZE 0x8

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
extern char str_gs_AddBeweis_Executed_owner_i_st_id_i_slot_i[];

int __cdecl sprintf(char* buf, const char* fmt, ...);

/* ADDRESS: GOLDDE 0x004e1810 */
int __cdecl gs_AddBeweis(int a, int b)
{
	char buf[0x200];
	int k;

	k = gs_AllocEvidenceSlot(b, a);
	if (k > -1) {
		cm_CrimeEvidenceLinks[k].owner = b;
		cm_CrimeEvidenceLinks[k].key = a;
		sprintf(buf, str_gs_AddBeweis_Executed_owner_i_st_id_i_slot_i, b, a, k);
		return 1;
	}
	return 0;
}
