/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
struct Node;
void FreeVideoListNode(struct Node* node);

/* ADDRESS: GOLDTL 0x0041f5f0 */
/* ADDRESS: GOLDDETL 0x0041c820 */
/* ADDRESS: GOLDDE 0x00423530 */
int CloseVideo(int id)
{
	char* node;

	node = FindVideoById(id);
	if (node != 0) {
		ReleaseVideoInterfaces(node);
		FreeVideoListNode((struct Node*) node);
		return 1;
	}
	return 0;
}
