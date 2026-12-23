#include "Develop/DieGildeAddOn/command/cm_alloc_spieler_cmd.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"

#include <stdlib.h>

/* ADDRESS: GOLDTL 0x004c7790 */
/* ADDRESS: GOLDDETL 0x004b4f70 */
/* ADDRESS: GOLDDE 0x004c6bf0 */
/* ADDRESS: GOLD 0x004c6bf0 */
int cm_ExAllocSpieler(CM_ALLOC_SPIELER_CMD* packet, char* reply)
{
	int v;
	int r;
	int arg;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = packet->entity_id;
	}
	else {
		packet->random_seed = rand();
	}
	srv_SeedRandom(packet->random_seed);
	v = packet->location_id;
	if (v == -1) {
		arg = 0;
	}
	else {
		v = cm_ResolveSpecialEntityId(packet, v);
		packet->location_id = v;
		arg = (int) gm_StartFilteredEntitySearch(1, 1, v);
		if (arg == 0) {
			return 1;
		}
	}
	r = (unsigned short) ((int (*)(int, int, int, unsigned short, int, int, int, int)) gm_AllocClientSpieler)(
		packet->player_type,
		packet->mother_id,
		packet->father_id,
		packet->parent_id,
		arg,
		packet->stat_a,
		packet->stat_b,
		packet->flags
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
