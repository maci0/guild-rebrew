#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

char* sbs_FindSet(int id);

/* ADDRESS: GOLDTL 0x00423c50 */
char* sbs_FindSetSample(int id, const char* name)
{
	char* r;
	char* e;

	r = 0;
	e = sbs_FindSet(id);
	if (e != 0) {
		for (r = ((SBS_SET_RECORD*) e)->first_sample.p; r != 0; r = ((SBS_SAMPLE_ENTRY*) r)->next_sample) {
			if (strcmp(r, name) == 0) {
				break;
			}
		}
	}
	return r;
}
