/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/client_timer.h"
/* clang-format on */
void ch_SetAnimationPaused(char*, int);

/* ADDRESS: GOLDDETL 0x004d21d0 */
void cut_PauseWorldAndCharacters(void)
{
	char** p;

	tb_SetCallbackPaused(gm_AdvanceGameClock, 1);
	for (p = ((char**) ch_CharacterSlots); (int) p < (int) (((char**) ch_CharacterSlots) + 0x300); p++) {
		if (*p != 0 && (*(unsigned char*) (*p + 0x8c) & 4) == 0) {
			ch_SetAnimationPaused(*p, 1);
		}
	}
}
