#include "Develop/Units/net/net.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


/* Wall: the reference keeps p in ecx across the gm_IsNpcEntityState call and reads
 * [ecx+4] after it; no conforming C compiler may assume a call preserves ecx,
 * so the first block cannot be reproduced from C. The body matches the guard,
 * the modulo gates and both comparisons. The 96-byte extent also includes the
 * 10 nop bytes after the 86-byte body. */
/* ADDRESS: GOLDTL 0x0047d240 */
/* ADDRESS: GOLDDE 0x0046c200 */
int ai_IsEntityTurnActive(char* entity)
{
	int turn_slice;
	unsigned int seed;
	unsigned int player_count;

	if (gm_IsNpcEntityState(entity) == 0) {
		return 0;
	}
	if (gm_PlayerCount == 0) {
		return 1;
	}
	turn_slice = nt_ClientSocket;
	player_count = gm_PlayerCount;
	seed = ((ENTITY_SLOT*) entity)->entity_id.u32;
	if (turn_slice != -1) {
		if (seed % player_count != nt_LocalShardIndex) {
			return 0;
		}
	}
	else {
		if (seed % player_count != main_PlayerTurnIndex) {
			return 0;
		}
	}
	return 1;
}
