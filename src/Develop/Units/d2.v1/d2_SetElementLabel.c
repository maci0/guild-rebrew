/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0046bc60 */
/* ADDRESS: GOLDDE 0x0046bc70 */
void d2_SetValueGaugeLabel(int a, char* b)
{
	strncpy((char*) (d2_Controls + a) + 0x9c, b, 0x3f);
}
