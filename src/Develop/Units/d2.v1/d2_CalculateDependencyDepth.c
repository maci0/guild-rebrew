/* clang-format off */
#include "Develop/Units/d2.v1/d2_dependency_node.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x34 */

/* ADDRESS: GOLDDETL 0x004f94c0 */
/* ADDRESS: GOLDDE 0x0050b2f0 */
int d2_CalculateDependencyDepth(int i)
{
	int a;
	int b;
	int k;
	int n;
	int p;

	a = 0;
	b = 0;
	if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth != 0xffff) {
		return ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth;
	}
	if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
		return 0;
	}
	n = d2_DependencyNodeCount;
	for (k = 0; k < n; k++) {
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a ==
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[k].item_id) {
			a = d2_CalculateDependencyDepth(k) + 1;
			break;
		}
	}
	p = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b;
	if (p == 0) {
		return a;
	}
	for (k = 0; k < n; k++) {
		if (p == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[k].item_id) {
			b = d2_CalculateDependencyDepth(k) + 1;
			break;
		}
	}
	return a > b ? a : b;
}
