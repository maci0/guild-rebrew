#ifdef REBREW_GOLD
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
#else
extern char d2_Controls[];

void strncpy(int, int, int);

/* ADDRESS: GOLDDETL 0x0045c500 */
void d2_SetValueGaugeLabel(int slot, int label)
{
	strncpy(*(int*) &d2_Controls + slot * 0x2f4 + 0xa8, label, 0x3f);
}
#endif
