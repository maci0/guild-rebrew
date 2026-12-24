#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/client_types.h"
#pragma pack(push, 1)

/* SIZE 0x2d */
#pragma pack(pop)

/* ADDRESS: GOLD 0x004f36b0 */
/* ADDRESS: GOLDTL 0x004f57e0 */
/* ADDRESS: GOLDDETL 0x004e1880 */
/* ADDRESS: GOLDDE 0x004f36b0 */
int cm_FindFreeCrimeSlot(void)
{
	int slot;
	int i;

	slot = -1;
	for (i = 0; i < 512; i++) {
		if (cm_CrimeRecords[i].state == 0) {
			slot = i;
			i = 512;
		}
	}
	return slot;
}
