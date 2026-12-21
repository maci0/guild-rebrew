/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[]; /* 0x00fb1020 */
#endif
#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00474190 */
/* ADDRESS: GOLDDE 0x004741a0 */
void d2_BringFormToFront(int k)
{
	int j;

	for (j = 0; j < d2_Forms[k].count; j++) {
		d2_BringWindowToFront(d2_Forms[k].wins[j]);
	}
}
#else
/* ADDRESS: GOLDTL 0x004707d0 */
/* ADDRESS: GOLDDETL 0x00463d10 */
void d2_BringFormToFront(int k)
{
	int j;

	for (j = 0; j < *(int*) (((char*) d2_Forms) + k * 0x2bc + 0x184); j++) {
		d2_BringWindowToFront(((int*) (((char*) d2_Forms) + k * 0x2bc + 4))[j]);
	}
}
#endif
