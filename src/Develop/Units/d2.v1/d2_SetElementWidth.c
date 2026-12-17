#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stddef.h>
/* clang-format on */

typedef char GUI_GROESSE_PRUEFUNG[sizeof(GuiEnt) == 0x2ec ? 1 : -1];
typedef char GUI_BREITE_PRUEFUNG[offsetof(GuiEnt, w) == 0x14 ? 1 : -1];

void d2_CenterElement(int element);

/* ADDRESS: GOLD 0x0046c250 */
void d2_SetElementWidth(int element, int breite)
{
	d2_Controls[element].w = breite;
	d2_CenterElement(element);
}
#else
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x01015ea0 */
extern char* d2_Controls;

/* ADDRESS: GOLDTL 0x00469110 */
/* ADDRESS: GOLDDETL 0x0045ca90 */
void d2_SetElementWidth(int index, int width)
{
	((D2_CONTROL_TL*) d2_Controls)[index].width = width;
	d2_CenterElement(index);
}
#endif
