#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00423a50 */
char* sbs_FindRootSample(char* s)
{
	char* g;
	char* p;

	p = 0;
	g = (char*) sbs_BankManager;
	if (g != 0) {
		for (p = ((SBS_SET_RECORD*) g)->first_sample.p; p != 0; p = ((SBS_SAMPLE_ENTRY*) p)->next_sample) {
			if (strcmp(p, s) == 0) {
				break;
			}
		}
	}
	return p;
}
