#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLD 0x0046bc60 */
void __cdecl d2_SetElementLabel(int a, char* b)
{
	strncpy((char*) (d2_Controls + a) + 0x9c, b, 0x3f);
}
