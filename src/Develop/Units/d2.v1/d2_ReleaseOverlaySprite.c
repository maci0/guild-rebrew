#ifdef REBREW_GOLD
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
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x00473150 */
/* ADDRESS: GOLDDETL 0x00466160 */
void d2_ReleaseOverlaySprite(void* node)
{
	char* p = node;
	int i;

	for (i = 0; i < 32; i++) {
		if (d2_OverlaySprites[i] == p) {
			d2_OverlaySprites[i] = 0;
			if (*(void**) (p + 0x60) != 0) {
				d3_SafeReleaseSceneResource((int) *(void**) (p + 0x60));
			}
			m_FreeTracked(p);
			return;
		}
	}
}
#endif
