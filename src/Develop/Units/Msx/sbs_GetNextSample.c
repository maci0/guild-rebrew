#include "Develop/Units/Msx/sbs_sample_entry.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x00424790 */
char* sbs_GetNextSample(char* p, char* dst, int n)
{
	if (p != 0) {
		p = ((SBS_SAMPLE_ENTRY*) p)->next_sample;
		if (p != 0) {
			strncpy(dst, p, n);
		}
	}
	return p;
}
