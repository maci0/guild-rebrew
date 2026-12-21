typedef struct {
	int entity_id;
	int context_index;
} HISTORY_BANK_ENTRY;

typedef struct {
	int enabled;
	HISTORY_BANK_ENTRY e[8];
} HISTORY_BANK_SLOT;
/* SIZE 0x44 */

typedef struct {
	char name[0x74];
} TXT_BANK_HEADER;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
extern char str_historie_prefix[];

#include <string.h>

/* ADDRESS: GOLDTL 0x004b2070 */
/* ADDRESS: GOLDDETL 0x004a0390 */
/* ADDRESS: GOLDDE 0x004b1f30 */
void txt_ResetHistoryTextBanks(void)
{
	int j;
	int i;

	for (j = 0; j < 4; j++) {
		((HISTORY_BANK_SLOT*) hst_HistoryGroups)[j].enabled = 1;
		for (i = 0; i < 4; i++) {
			((HISTORY_BANK_SLOT*) hst_HistoryGroups)[j].e[i].entity_id = -1;
			((HISTORY_BANK_SLOT*) hst_HistoryGroups)[j].e[i].context_index = 0xffff;
		}
	}
	for (i = 0; i < 128; i++) {
		if (_strnicmp(((TXT_BANK_HEADER*) txt_TextBanks)[i].name, str_historie_prefix, 9) == 0) {
			txt_ReleaseTextBank((int) &((TXT_BANK_HEADER*) txt_TextBanks)[i]);
		}
	}
}
