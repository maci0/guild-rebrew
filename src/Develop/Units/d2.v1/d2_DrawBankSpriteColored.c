/* clang-format off */
#include "Develop/Units/d2.v1/rgb.h"
/* clang-format on */

typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_BANK_SET;
/* SIZE 0x1c */

extern RGB_COLOR d2_ActiveTextColorRgb;

int d2_DrawTintedSprite(int, int, int, float, unsigned char, unsigned char, unsigned char);

/* ADDRESS: GOLDTL 0x0047cd20 */
/* ADDRESS: GOLDDETL 0x0046bcf0 */
int d2_DrawBankSpriteColored(int x, int y, int surface, D2_SPRITE_BANK_SET* bank, int idx)
{
	if (bank == 0) {
		return 0;
	}
	return d2_DrawTintedSprite(
			   x,
			   y,
			   bank->items[idx],
			   1.0f,
			   d2_ActiveTextColorRgb.r,
			   d2_ActiveTextColorRgb.g,
			   d2_ActiveTextColorRgb.b
		   ) != 0;
}
