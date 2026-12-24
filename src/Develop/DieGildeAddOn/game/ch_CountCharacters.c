/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char d3_Universes[];
#ifdef REBREW_GOLD
#define UNIVERSE_SIZE 0x3e0
#else
#define UNIVERSE_SIZE 0x3dc
#endif

/* ADDRESS: GOLDTL 0x00402ba0 */
/* ADDRESS: GOLDDETL 0x00402430 */
/* ADDRESS: GOLD 0x004026c0 */
/* ADDRESS: GOLDDE 0x004026c0 */
int ch_CountCharacters(int contextIndexArg, int includeTypeOne)
{
	int count;
	void** p;
	void* e;

	count = 0;
	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0) {
			if (contextIndexArg == -1 ||
				*(int*) ((char*) e + 0x88) == (int) (d3_Universes + contextIndexArg * UNIVERSE_SIZE)) {
				if (includeTypeOne != 0 || *(int*) (*(int*) ((char*) e + 0x34) + 0x218) != 1) {
					count++;
				}
			}
		}
		p++;
	} while ((int) p < ((int) &ch_CharacterSlots + 0xc00));
	return count;
}
