/* clang-format off */
#include "d2_capacity.h"
/* clang-format on */
extern int d2_FindFreeElementSlot(void);
extern int d2_ZOrderStack, d2_MaxAllocatedElementId;
extern char* d2_Controls;
/* ADDRESS: GOLDTL 0x00469890 */
/* ADDRESS: GOLDDETL 0x0045d1b0 */
int d2_AllocateElement(void)
{
	int id;
	int base;
	int* tbl;
	int* rec;
	int i;

	id = d2_FindFreeElementSlot();
	if (id == -1) {
		return -1;
	}
	base = (id << 6) - id;
	tbl = (int*) d2_ZOrderStack;
	rec = (int*) (d2_Controls + base * 12);
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		if (tbl[i] != 0) {
			i++;
			break;
		}
	}
	if (i < 0) {
		i = 0;
	}
	tbl[i] = (int) rec;
	if (id > d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = id;
	}
	*(int*) (d2_Controls + base * 12 + 4) = 1;
	return id;
}
