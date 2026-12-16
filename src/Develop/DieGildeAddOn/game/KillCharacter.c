#include "Develop/DieGildeAddOn/game/ch_script.h"

int ch_DestroyCharacter(char* e);

/* ADDRESS: GOLDDE 0x0040b8e0 */
int KillCharacter(char** character)
{
	return ch_DestroyCharacter(*character);
}
