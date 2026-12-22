/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDE 0x0050c4d0 */
void d2_CloseDependencyDiagram(void)
{
	extern int d2_DependencyDiagramFormId;
	d2_DestroyForm(d2_DependencyDiagramFormId);
}
