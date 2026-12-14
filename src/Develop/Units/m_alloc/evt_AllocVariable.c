#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

#pragma intrinsic(memset)

extern char str_evt_var[8];

/* ADDRESS: GOLD 0x00428eb0 */
/* ADDRESS: GOLDTL 0x00427740 */
/* ADDRESS: GOLDDE 0x004221a0 */
int evt_AllocVariable(char* obj, int type, int count)
{
	int size;
	int* rec;

	size = 0;
	if (type == 1) {
		size = 4;
	}
	else if (type == 2) {
		size = 1;
	}
	else if (type == 6) {
		size = 0x60;
	}
	else if (type == 7) {
		size = 4;
	}
	else {
		__asm {
			int 3
		}
	}
	rec = (int*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108));
	*rec = (*rec ^ type) & 0xf ^ *rec;
	*(int*) (*(int*) (obj + 0x114) * 0x30 + 0x2c + *(int*) (obj + 0x108)) = (int) m_alloc(size * count, str_evt_var);
	memset((void*) *(int*) (*(int*) (obj + 0x114) * 0x30 + 0x2c + *(int*) (obj + 0x108)), 0, size * count);
	*(int*) (*(int*) (obj + 0x114) * 0x30 + 0x24 + *(int*) (obj + 0x108)) = count;
	return *(int*) (obj + 0x108) + (*(int*) (obj + 0x114))++ * 0x30;
}
