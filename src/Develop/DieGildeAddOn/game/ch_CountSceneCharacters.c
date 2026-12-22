/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_Universes[];
/* clang-format on */
/* ADDRESS: GOLD 0x004026c0 */
/* ADDRESS: GOLDDE 0x004026c0 */
int ch_CountSceneCharacters(int id, int flag)
{
	int n;
	int p;
	int e;

	n = 0;
	for (p = (int) ch_CharacterSlots; p < ((int) ch_CharacterSlots + 0xc00); p += 4) {
		e = *(int*) p;
		if (e == 0) {
			continue;
		}
		if (id != -1 && *(int*) (e + 0x88) != id * 992 + ((int) d3_Universes)) {
			continue;
		}
		if (flag == 0 && *(int*) (*(int*) (e + 0x34) + 0x218) == 1) {
			continue;
		}
		n++;
	}
	return n;
}
