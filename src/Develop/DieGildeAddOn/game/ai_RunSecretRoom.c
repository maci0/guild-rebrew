/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0048eaa0 */
/* ADDRESS: GOLDTL 0x0048e050 */
/* ADDRESS: GOLDDETL 0x0047cf20 */
/* ADDRESS: GOLDDE 0x0048eab0 */
int ai_RunSecretRoom(int a1, char* p, int a3)
{
	switch (*(int*) (p + 0x10)) {
	case 0:
		return ai_RunSecretRoomDomizilAttack(a1, p, a3) ? 0x41 : 0;
	case 1:
		return ai_RunSecretRoomMode1(a1, p, a3) ? 0x41 : 0;
	case 2:
		return ai_RunSecretRoomMode2(a1, p, a3) ? 0x41 : 0;
	case 3:
		return ai_RunSecretRoomSpyKiller(a1, p, a3) ? 0x41 : 0;
	}
	return 0;
}
