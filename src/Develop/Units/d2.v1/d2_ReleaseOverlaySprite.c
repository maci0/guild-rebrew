/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* Offset of the texture of an overlay sprite. */
#define SPRITE_TEXTURE 0x60

/* ADDRESS: GOLD 0x00476850 */
/* ADDRESS: GOLDTL 0x00473150 */
/* ADDRESS: GOLDDETL 0x00466160 */
/* ADDRESS: GOLDDE 0x00476860 */
void d2_ReleaseOverlaySprite(void* node)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (d2_OverlaySprites[i] == node) {
			d2_OverlaySprites[i] = 0;
#ifdef REBREW_GOLD
			d3_ReleaseSceneResource(*(SCENE_RESOURCE**) ((char*) node + SPRITE_TEXTURE));
#else
			if (*(int*) ((char*) node + SPRITE_TEXTURE) != 0) {
				d3_SafeReleaseSceneResource(*(int*) ((char*) node + SPRITE_TEXTURE));
			}
#endif
			m_FreeTracked(node);
			return;
		}
	}
}
