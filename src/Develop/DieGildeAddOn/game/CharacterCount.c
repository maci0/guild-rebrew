/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* CharacterCount: count nodes with [n+0x88]==[0x67a370]. */

/* ADDRESS: GOLD 0x0040cd70 */
/* ADDRESS: GOLDTL 0x0040dca0 */
/* ADDRESS: GOLDDETL 0x0040caa0 */
/* ADDRESS: GOLDDE 0x0040cd70 */
int CharacterCount(void)
{
	int i;
	int n;
	int find;
	find = d3_ActiveScene;
	n = 0;
	for (i = (int) ch_CharacterSlots; i < (int) ch_CharacterSlots + 0xc00; i += 4) {
		int p;
		p = *(int*) i;
		if (p != 0 && *(int*) (p + 0x88) == find) {
			n++;
		}
	}
	return n;
}
