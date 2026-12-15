#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00424840 */
char* sbs_GetNextSet(char* p, char* dst, int n)
{
	if (p != 0) {
		p = ((SBS_SET_RECORD*) p)->next_set.p;
		if (p != 0) {
			strncpy(dst, p, n);
		}
	}
	return p;
}
