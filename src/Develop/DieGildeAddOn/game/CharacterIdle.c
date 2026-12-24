/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
/* clang-format on */

char str_CharacterIdle_Invalid_character[] = "CharacterIdle(): Invalid character";
extern char str_CharacterIdle_Invalid_character[];

void evt_LogScriptError(void*, int, void*);

/* ADDRESS: GOLDDETL 0x0040c8d0 */
/* ADDRESS: GOLDDE 0x0040cba0 */
int CharacterIdle(int** charakter_argument)
{
	void* g;

	if (*charakter_argument == 0) {
		g = *(void**) ((char*) &evt_CurrentScript);
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), str_CharacterIdle_Invalid_character);
		return 0;
	}
	return *(*charakter_argument + 0x128 / 4) == 0;
}
