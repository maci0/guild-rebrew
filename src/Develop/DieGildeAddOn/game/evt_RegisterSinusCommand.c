/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void sinus(void);

void evt_RegisterSinusCommand(void)
{
	evt_ImportCommand("sinus", (void*) sinus, 7, 1, 7);
}
