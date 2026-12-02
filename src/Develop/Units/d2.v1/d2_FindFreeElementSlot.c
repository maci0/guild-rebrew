#include "Develop/Units/d2.v1/d2_capacity.h"

extern char* g_f8f080;

#if defined(REBREW_GOLD)
/* GOLD twin of GOLDTL d2_FindFreeElementSlot: 0x2ff slots of 0x2ec bytes here,
 * 0x3ff slots of 0x2f4 bytes in GOLDTL. */
/* ADDRESS: GOLD 0x00468850 */
int __cdecl d2_FindFreeElementSlot(void)
{
	int i;
	char* p;

	for (i = 0, p = (char*) ((*(int*)&g_f8f080) + 4); i < 0x2ff; i++, p += 0x2ec) {
		if (*(int*) p == 0) {
			return i;
		}
	}
	return -1;
}
#else
#if defined(REBREW_GOLDDE)
#define D2_FIND_FREE_TBL_ADDR 0xfbb300
#else
#define D2_FIND_FREE_TBL_ADDR 0x1015ea0
#endif

/* ADDRESS: GOLDTL 0x00465920 */
/* ADDRESS: GOLDDE 0x00459550 */
int __cdecl d2_FindFreeElementSlot(void)
{
	int i;
	char* p;

	for (i = 0, p = (char*) (*(int*) D2_FIND_FREE_TBL_ADDR + 4); i < d2_ELEMENT_CAPACITY - 1; i++, p += 0x2f4) {
		if (*(int*) p == 0) {
			return i;
		}
	}
	return -1;
}
#endif
