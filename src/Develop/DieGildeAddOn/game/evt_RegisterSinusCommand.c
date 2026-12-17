/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_sinus[6];
void sinus(void);

void evt_RegisterSinusCommand(void)
{
	evt_ImportCommand(str_sinus, (void*) sinus, 7, 1, 7);
}
