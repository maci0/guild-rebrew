/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004438b0 */
/* ADDRESS: GOLDDETL 0x0043bd00 */
char d3_TransferObjectSceneCallback(char* node, char** moveCtx)
{
	char* p;
	char* n;

	*(int*) (node + 0x20c) = (int) moveCtx[1];
	p = *(char**) (moveCtx[0] + 0xa4);
	while (p != d3_SceneRenderListTailSentinel) {
		n = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == node) {
			d3_FreeMeshObject(p);
		}
		p = n;
	}
	return 1;
}
