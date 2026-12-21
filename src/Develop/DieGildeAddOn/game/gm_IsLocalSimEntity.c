/* clang-format off */
#include "Develop/Units/net/net.h"
/* clang-format on */
/* clang-format off */
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0047dca0 */
/* ADDRESS: GOLDDETL 0x0046cc60 */
/* ADDRESS: GOLDDE 0x0047e7f0 */
int gm_IsLocalSimEntity(char* entity)
{
	if ((nt_ClientSocket == -1 || entity[2] == 6 ||
		 *(unsigned int*) (entity + 4) % gm_PlayerCount == nt_LocalShardIndex) &&
		(*(int*) (entity + 0x1cc) & 0x3000) == 0) {
		return 1;
	}
	return 0;
}
