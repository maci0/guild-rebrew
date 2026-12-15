#include <string.h>

/* ADDRESS: GOLDTL 0x00424840 */
char* sbs_GetNextSet(char* p, char* dst, int n)
{
	if (p != 0) {
		p = *(char**) (p + 0x3c);
		if (p != 0) {
			strncpy(dst, p, n);
		}
	}
	return p;
}
