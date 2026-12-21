/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x004a9000 */
/* ADDRESS: GOLDDETL 0x00497340 */
/* ADDRESS: GOLDDE 0x004a8ee0 */
int ai_CheckAction029Predicate(int unused, char* e)
{
	if (gm_MapEntityStatRange(*(unsigned char*) (e + 0x164)) == 7 && gm_RandomMod(3) != 0) {
		return 1;
	}
	return gm_RandomMod(4) == 0;
}
