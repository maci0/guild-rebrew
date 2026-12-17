#include <stdlib.h>

/* ADDRESS: GOLDDETL 0x00404b70 */
int ch_RandomIndex(unsigned short si)
{
	int r;
	r = 0;
	if (si != 0) {
		r = rand() % (si & 0xffff);
	}
	return r;
}
