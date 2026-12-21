/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004e0a40 */
/* ADDRESS: GOLDDE 0x004f2870 */
int gm_FindLawByKindAndSub(char* obj, int sub, GM_LAW_ENTRY* out)
{
	int i;

	for (i = 0; i < 29; i++) {
		if (obj[0x166] == ((GM_LAW_ENTRY*) gm_LawEntries)[i].kind && sub == ((GM_LAW_ENTRY*) gm_LawEntries)[i].sub) {
			*out = ((GM_LAW_ENTRY*) gm_LawEntries)[i];
			return 1;
		}
	}
	return 0;
}
