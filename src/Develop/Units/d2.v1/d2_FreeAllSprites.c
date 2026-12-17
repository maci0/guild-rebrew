/* clang-format off */
#include "client_sprites.h"
/* clang-format on */

void d2_ReleaseOverlaySprite(int);

/* ADDRESS: GOLDDETL 0x00466300 */
void d2_FreeAllSprites(void)
{
	int a;
	int v;

	for (a = (int) &d2_OverlaySprites; a < ((int) &d2_OverlaySprites + 0x80); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			d2_ReleaseOverlaySprite(v);
			*(int*) a = 0;
		}
	}
}
