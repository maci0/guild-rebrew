/* gm_IsNpcEntityState -- a[2] in {2,5,4,3}. */

/* ADDRESS: GOLD 0x0047dd60 */
/* ADDRESS: GOLDTL 0x0047d220 */
/* ADDRESS: GOLDDETL 0x0046c1e0 */
/* ADDRESS: GOLDDE 0x0047dd70 */
int gm_IsNpcEntityState(char* a)
{
	return a[2] == 2 || a[2] == 5 || a[2] == 4 || a[2] == 3;
}

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/net/net.h"

/* Both TL clients keep the entity pointer in ECX across the adjacent helper. */
/* ADDRESS: GOLDTL 0x0047d240 */
/* ADDRESS: GOLD 0x0047dd80 */
/* ADDRESS: GOLDDETL 0x0046c200 */
/* ADDRESS: GOLDDE 0x0047dd90 */
int ai_IsEntityTurnActive(char* entity)
{
	int client_socket;

	if (gm_IsNpcEntityState(entity) == 0) {
		return 0;
	}
	if (gm_PlayerCount == 0) {
		return 1;
	}
	client_socket = nt_ClientSocket;
	if (client_socket != -1) {
		if (((ENTITY_SLOT*) entity)->entity_id.u32 % gm_PlayerCount != nt_LocalShardIndex) {
			return 0;
		}
	}
	else {
		if (((ENTITY_SLOT*) entity)->entity_id.u32 % gm_PlayerCount != main_PlayerTurnIndex) {
			return 0;
		}
	}
	return 1;
}
