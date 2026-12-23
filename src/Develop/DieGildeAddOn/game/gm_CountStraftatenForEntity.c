/* Count slots [p]==1 with [p-0xf]==a. */

#include "Develop/client_types.h"
extern Rec18_68da68 amt_OfficeSlots[42];
extern Rec2d_9a3800 cm_CrimeRecords[512];
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004f39b0 */
/* ADDRESS: GOLDDE 0x004f39b0 */
int gm_CountStraftatenForEntity(int a)
{
	int p;
	int n;

	n = 0;
	for (p = ((int) cm_CrimeRecords + 0x25); p < ((int) amt_OfficeSlots + 0x5); p += 0x2d) {
		if (*(int*) (p - 0xf) == a && *(int*) p == 1) {
			n++;
		}
	}
	return n;
}
#else
/* ADDRESS: GOLDTL 0x004f5da0 */
/* ADDRESS: GOLDDETL 0x004e1b80 */
int gm_CountStraftatenForEntity(int a)
{
	int p;
	int n;
	n = 0;
	for (p = ((int) cm_CrimeRecords + 0x25); p < ((int) amt_OfficeSlots + 0x5); p += 0x2d) {
		if (*(int*) (p - 0xf) == a && *(int*) p == 1) {
			n++;
		}
	}
	return n;
}
#endif
