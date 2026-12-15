#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00424840 */
char* sbs_GetNextSet(char* set, char* name_buffer, int buffer_size)
{
	if (set != 0) {
		set = ((SBS_SET_RECORD*) set)->next_set.p;
		if (set != 0) {
			strncpy(name_buffer, set, buffer_size);
		}
	}
	return set;
}
