/* clang-format off */
#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00476850 */
/* ADDRESS: GOLDDE 0x00476860 */
void d2_ReleaseOverlaySprite(void* node)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (d2_OverlaySprites[i] == node) {
			d2_OverlaySprites[i] = 0;
			d3_ReleaseSceneResource(*(SCENE_RESOURCE**) ((char*) node + 0x60));
			m_FreeTracked(node);
			return;
		}
	}
}
