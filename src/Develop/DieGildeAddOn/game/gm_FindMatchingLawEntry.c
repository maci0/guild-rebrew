unsigned short gm_RandomMod(int);

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDDETL 0x0055d860 */
/* ADDRESS: GOLDDE 0x0056f260 */
int gm_FindMatchingLawEntry(int x)
{
	GM_LAW_ENTRY info;
	int y;
	int j;
	int n;
	int s;

	y = x + 3;
	j = 2;
	do {
		j--;
		s = gm_RandomMod(0x1d);
		n = 0x1d;
		do {
			gm_GetLawEntry(s, &info);
			if (info.value == 1 && info.category == 2 && info.severity == y) {
				return s;
			}
			n--;
			s = (s + 1) % 0x1d;
		} while (n != 0);
		y++;
	} while (j != 0);
	return -1;
}
