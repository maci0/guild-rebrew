#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"

#include <stdlib.h>
unsigned int ahm_ExAllocAlchemist(int);

/* ADDRESS: GOLDTL 0x004cdb10 */
/* ADDRESS: GOLDDETL 0x004bb2f0 */
/* ADDRESS: GOLDDE 0x004ccf90 */
/* ADDRESS: GOLD 0x004ccf90 */
int cm_ClientExAllocAlchemist(int* p, unsigned char* out)
{
	int v;

	if (out) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	if (*&nt_ClientSocket != -1) {
		gm_NextEntityId = p[5];
	}
	else {
		p[4] = rand();
	}
	srv_SeedRandom(p[4]);
	v = ahm_ExAllocAlchemist(&p[4]);
	if (v == 0xffff) {
		return -1;
	}
	if (out) {
		out[0] = 1;
		out[1] = 1;
		*(int*) (out + 6) = 540 * v + (int) &gm_EntitySlotTable;
	}
	return 0;
}
