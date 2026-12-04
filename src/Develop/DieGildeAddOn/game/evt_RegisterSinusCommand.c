#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sinus[6];
void __cdecl sinus(void);


void __cdecl evt_RegisterSinusCommand(void)
{
	evt_ImportCommand(str_sinus, (void*) sinus, 7, 1, 7);
}
