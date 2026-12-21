#include "Develop/Units/d2.v1/d2_gui.h"
int d2_AddElementToWindow(int, int, int, int);

/* ADDRESS: GOLDDETL 0x00594bc0 */
/* ADDRESS: GOLDDE 0x005a6c40 */
void d2_AddWindowFrame(int layer, int id)
{
	d2_ReorderControlStack(d2_AddElementToWindow(0, 0, id, layer));
	d2_ReorderControlStack(d2_AddElementToWindow(0, 0x1a2, id + 1, layer));
	d2_ReorderControlStack(d2_AddElementToWindow(0, 0x78, id + 2, layer));
	d2_ReorderControlStack(d2_AddElementToWindow(0x243, 0x78, id + 3, layer));
}
