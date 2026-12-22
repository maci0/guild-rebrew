/* clang-format off */
#include "Develop/Units/d2.v1/client_sprites.h"
/* clang-format on */

/* ADDRESS: GOLDDE 0x00476b40 */
void d2_ClearOverlaySprites(void)
{
	char** p;
	/* Native comparison treats the cursor addresses as signed 32-bit values. */
	for (p = d2_OverlaySprites; (int) p < (int) (d2_OverlaySprites + 32); p++) {
		if (*p != 0) {
			d2_ReleaseOverlaySprite(*p);
			*p = 0;
		}
	}
}
