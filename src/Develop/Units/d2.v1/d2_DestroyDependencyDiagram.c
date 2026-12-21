/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDE 0x0050c4d0 */
void d2_DestroyDependencyDiagram(void)
{
	extern int d2_DependencyDiagramFormId;
	d2_FreeWindowSlot(d2_DependencyDiagramFormId);
}
