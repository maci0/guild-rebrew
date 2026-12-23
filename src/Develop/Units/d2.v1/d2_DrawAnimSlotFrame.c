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
		x = *(short*) (0x00f8a52d + off);
		y = *(short*) (0x00f8a52f + off);
		if (*(int*) (0x00f8a528 + off) != 0) {
			shp_ShowShapeFromBankMode2(x + 6, y + 6, dst, rec, *(unsigned char*) (0x00f8a526 + off));
		}
		d2_DrawSpriteFromSet(
			x,
			y,
			dst,
			*(void**) (((int) shp_ActivePalette + 0x400) + off),
			*(unsigned char*) (0x00f8a526 + off)
		);
	}
}
