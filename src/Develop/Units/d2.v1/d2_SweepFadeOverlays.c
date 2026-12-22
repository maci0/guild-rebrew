#include "Develop/Units/m_alloc/m_alloc.h"
#include "client_sprites.h"

/* Sprites flagged 8 are released and their slot cleared; the rest get flag 4.
 * Calls d2_ReleaseOverlaySprite (GOLDTL 0x00473150), not Gold's d2_ReleaseOverlaySprite. */

/* ADDRESS: GOLDDETL 0x00466330 */
void d2_SweepFadeOverlays(void)
{
	int p;
	for (p = (int) &d2_OverlaySprites; p < ((int) &d2_OverlaySprites + 0x80); p += 4) {
		int n;
		int f;
		n = *(int*) p;
		if (n != 0) {
			f = *(int*) n;
			if (f & 8) {
				d2_ReleaseOverlaySprite((char*) n);
				*(int*) p = 0;
			}
			else {
				*(int*) n = f | 4;
			}
		}
	}
}
