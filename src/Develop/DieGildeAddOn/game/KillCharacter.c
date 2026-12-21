#include "Develop/DieGildeAddOn/game/ch_script.h"

int ch_DestroyCharacter(char* e);

/* ADDRESS: GOLDDETL 0x0040b8e0 */
/* ADDRESS: GOLDDE 0x0040bbb0 */
int KillCharacter(char** character)
{
	return ch_DestroyCharacter(*character);
}
