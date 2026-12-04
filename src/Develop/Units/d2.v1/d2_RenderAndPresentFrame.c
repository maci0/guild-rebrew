#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDTL 0x0046ac30 */
/* ADDRESS: GOLDDE 0x0045e420 */
void __cdecl d2_RenderAndPresentFrame(void)
{
	d2_RenderAllElements(1);
	d3_PresentFrame();
}
