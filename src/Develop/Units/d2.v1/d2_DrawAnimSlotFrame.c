#include "Develop/client_types.h"
extern Anim_100e7a0 d2_AnimationSlots[0x30];
extern char shp_ActivePalette[];
void shp_ShowShapeFromBankMode2(int x, int y, int dst, void* rec, unsigned char frame);
int d2_DrawSpriteFromSet(int x, int y, int dst, void* rec, unsigned char frame);

/* ADDRESS: GOLD 0x0047cda0 */
/* ADDRESS: GOLDDE 0x0047cdb0 */
void d2_DrawAnimSlotFrame(int slot, int dst)
{
	int off;
	void* rec;
	short y;
	short x;

	off = slot * 0x11;
	rec = *(void**) (((int) shp_ActivePalette + 0x400) + off);
	if (rec != 0) {
		x = *(short*) (((int) d2_AnimationSlots + 0xd) + off);
		y = *(short*) (((int) d2_AnimationSlots + 0xf) + off);
		if (*(int*) (((int) d2_AnimationSlots + 0x8) + off) != 0) {
			shp_ShowShapeFromBankMode2(
				x + 6,
				y + 6,
				dst,
				rec,
				*(unsigned char*) (((int) d2_AnimationSlots + 0x6) + off)
			);
		}
		d2_DrawSpriteFromSet(
			x,
			y,
			dst,
			*(void**) (((int) shp_ActivePalette + 0x400) + off),
			*(unsigned char*) (((int) d2_AnimationSlots + 0x6) + off)
		);
	}
}
