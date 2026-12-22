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
