#include "Develop/Units/d2.v1/anim_slot.h"
void shp_ShowShapeFromBankMode2(int x, int y, int dst, void* rec, unsigned char frame);
int d2_DrawSpriteFromSet(int x, int y, int dst, void* rec, unsigned char frame);

/* ADDRESS: GOLD 0x0047cda0 */
/* ADDRESS: GOLDDE 0x0047cdb0 */
void d2_DrawAnimSlotFrame(int slot, int dst)
{
	short x;
	short y;

	if (d2_AnimationSlots[slot].seq != 0) {
		x = d2_AnimationSlots[slot].x;
		y = d2_AnimationSlots[slot].y;
		if (d2_AnimationSlots[slot].looping != 0) {
			shp_ShowShapeFromBankMode2(
				x + 6,
				y + 6,
				dst,
				d2_AnimationSlots[slot].seq,
				(unsigned char) d2_AnimationSlots[slot].w6
			);
		}
		d2_DrawSpriteFromSet(x, y, dst, d2_AnimationSlots[slot].seq, (unsigned char) d2_AnimationSlots[slot].w6);
	}
}
