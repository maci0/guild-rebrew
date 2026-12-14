#include "Develop/DieGildeAddOn/command/cm_alloc_spieler_cmd.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>
extern int cm_LastEntityId;
int cm_ResolveSpecialEntityId(void*, int);
int gm_AllocClientSpieler(int, int, int, unsigned short, int, int, int, int);

/* ADDRESS: GOLDTL 0x004c7790 */
/* ADDRESS: GOLDDE 0x004b4f70 */
int cm_ExAllocSpieler(CM_ALLOC_SPIELER_CMD* packet, char* reply)
{
	int v;
	int r;
	int arg;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = packet->f_10;
	}
	else {
		packet->f_26 = rand();
	}
	srv_SeedRandom(packet->f_26);
	v = packet->f_1f;
	if (v == -1) {
		arg = 0;
	}
	else {
		v = cm_ResolveSpecialEntityId(packet, v);
		packet->f_1f = v;
		arg = (int) gm_StartFilteredEntitySearch(1, 1, v);
		if (arg == 0) {
			return 1;
		}
	}
	r = (unsigned short) gm_AllocClientSpieler(
		packet->f_14,
		packet->f_15,
		packet->f_19,
		packet->f_1d,
		arg,
		packet->f_23,
		packet->f_24,
		packet->f_25
	);
	if (r == 0xffff) {
		return 1;
	}
	r = r * 540;
	cm_LastEntityId = *(int*) (gm_EntitySlotTable + r + 4);
	if (reply != 0) {
		reply[0] = 1;
		reply[1] = 1;
		*(char**) (reply + 6) = gm_EntitySlotTable + r;
	}
	return 0;
}
