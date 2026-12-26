#include "Develop/Units/d2.v1/d2_gui.h"

void d2_AddElementToWindow(int, unsigned short, int, int);

/* ADDRESS: GOLD 0x004d8c70 */

/* ADDRESS: GOLDDE 0x004d8c70 */
void d2_AddPageCounterElement(int unused, void* ctx)
{
	(void) unused;
	d2_AddElementToWindow(0x8c, (short) (0x44 - *(short*) ((char*) ctx + 0x2c) * 10), 0x4df, d2_CurrentWindowId);
	(*(int*) ((char*) ctx + 0x2c))++;
}
