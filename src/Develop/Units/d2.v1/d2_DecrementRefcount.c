extern char* d2_FileObjTable;

#include "Develop/Units/Error/error_message.h"

/* ADDRESS: GOLD 0x0046cab0 */
/* ADDRESS: GOLDDE 0x0046cac0 */
void d2_DecrementRefcount(int i)
{
	char* e;
	int* p;

	e = d2_FileObjTable + i * 0x54;
	if ((*(int*) (e + 0x3c) == 5 || *(int*) (e + 0x3c) == 8) && *(int*) (e + 0x30) == 0) {
		i = *(int*) (e + 0x4c);
	}
	p = (int*) (d2_FileObjTable + i * 0x54 + 0x40);
	if (*p > 0) {
		*p -= 1;
		return;
	}
	ReportClientMessage("d2_SubRefcount: invalid refcount!");
}
