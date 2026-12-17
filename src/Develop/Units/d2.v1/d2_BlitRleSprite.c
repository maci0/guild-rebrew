extern int d2_ClipTop;
extern int d2_ClipBottom;
extern int d2_RenderSurfaceWidth;
extern int d2_RleSpriteDataOffset;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;

/* Unnamed blitter scratch words, kept as globals like the native code. */
#define d2_RleSpriteRowSkip (*(int*) 0x0100eb60)
#define d2_RleSpriteRows (*(int*) 0x0100eb68)

/* Copies an RLE sprite to a 16-bit surface, clipped to d2_ClipTop and
 * d2_ClipBottom. Each row is a span count followed by (skip bytes, pixel
 * count, pixels) spans. The native routine is hand-written assembly that also
 * carries three unreachable blend loops; they are not reproduced. */
/* ADDRESS: GOLDTL 0x0047a320 */
void d2_BlitRleSprite(int x, int y, int dst_bits, int sprite)
{
	char* shape = (char*) sprite;
	char* dst;
	char* src;
	int height = *(unsigned short*) (shape + 0xa);
	int top;
	int over;
	int rows;
	int spans;
	unsigned int count;

	if (y + height <= d2_ClipTop || y >= d2_ClipBottom) {
		return;
	}
	top = y;
	d2_RleSpriteRows = height;
	d2_RleSpriteDataOffset = 0x32;
	dst = (char*) dst_bits + x * 2;
	d2_RleSpriteRowSkip = (d2_RenderSurfaceWidth - *(short*) (shape + 6)) * 2;
	if (d2_ClipTop - y > 0) {
		d2_RleSpriteDataOffset = *(int*) (shape + *(int*) (shape + 0x2a) + (d2_ClipTop - y) * 4);
		d2_RleSpriteRows -= d2_ClipTop - y;
		top = d2_ClipTop;
	}
	over = y + height - d2_ClipBottom;
	if (over > 0) {
		d2_RleSpriteRows -= over;
		if (d2_RleSpriteRows <= 0) {
			return;
		}
	}
	rows = d2_RleSpriteRows;
	dst += (unsigned int) (d2_RenderSurfaceWidth * 2) * (unsigned int) top;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = *(short*) (shape + 6);
	d2_LastDrawnShapeHeight = *(short*) (shape + 0xa);
	src = shape + d2_RleSpriteDataOffset;
	do {
		spans = *(int*) src;
		src += 4;
		do {
			dst += *(int*) src;
			count = *(unsigned int*) (src + 4);
			src += 8;
			if (count != 0) {
				if (count & 1) {
					*(short*) dst = *(short*) src;
					dst += 2;
					src += 2;
				}
				for (count >>= 1; count != 0; count--) {
					*(int*) dst = *(int*) src;
					dst += 4;
					src += 4;
				}
			}
		} while (--spans != 0);
		dst += d2_RleSpriteRowSkip;
	} while (--rows != 0);
}
