#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/Units/d3/d3_object.h"


/* ADDRESS: GOLDDE 0x0040b8e0 */
int __cdecl KillCharacter(char** a)
{
	return ch_DestroyCharacter(*a);
}
