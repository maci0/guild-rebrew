extern int d3_RasterRightX;
extern int d3_RasterRowWidth;
extern int d3_ShadowRasterColor;
extern int dd_SurfacePitch;
extern int dd_SurfacePitchPixels;
extern unsigned char d3_ShadowRows8Bit;
extern unsigned short* d3_RasterOutput16;
extern int d3_RasterLeftXStep;
extern int d3_RasterRightXStep;
extern int d3_RasterRowOffset;
extern int d3_RasterLeftX;

#define CEIL16(v) ((int) ((unsigned int) (v) + 65535U) >> 16)

/* Inferred: fills successive triangle spans in the selected 8/16-bit target. */
/* ADDRESS: GOLD 0x0045a730 */
/* ADDRESS: GOLDDE 0x0045a740 */
void d3_FillFlatTriangleRows(int rows)
{
	int left;
	int count;

	if (d3_ShadowRows8Bit) {
		for (count = rows; count > 0; count--) {
			left = CEIL16(d3_RasterLeftX);
			d3_RasterRowWidth = CEIL16(d3_RasterRightX) - left;
			if (d3_RasterRowWidth > 0) {
				unsigned char* dst = *(unsigned char**) &d3_RasterRowOffset + left;
#ifdef NOASM
				int k;

				for (k = 0; k < d3_RasterRowWidth; k++) {
					dst[k] = (unsigned char) d3_ShadowRasterColor;
				}
#else
				/* clang-format off */
				/* Fills the span bytewise. */
				__asm {
					mov edi, dst                  ; edi = first pixel
					mov ecx, d3_RasterRowWidth    ; ecx = pixels in the span
					mov eax, d3_ShadowRasterColor ; al = colour
					rep stosb                     ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			d3_RasterLeftX += d3_RasterLeftXStep;
			d3_RasterRightX += d3_RasterRightXStep;
			d3_RasterRowOffset += dd_SurfacePitch;
		}
	}
	else {
		for (count = rows; count > 0; count--) {
			left = CEIL16(d3_RasterLeftX);
			d3_RasterRowWidth = CEIL16(d3_RasterRightX) - left;
			if (d3_RasterRowWidth > 0) {
				unsigned short* dst = d3_RasterOutput16 + left;
#ifdef NOASM
				int k;

				for (k = 0; k < d3_RasterRowWidth; k++) {
					dst[k] = (unsigned short) d3_ShadowRasterColor;
				}
#else
				/* clang-format off */
				/* Fills the span one 16-bit pixel at a time. */
				__asm {
					mov edi, dst                  ; edi = first pixel
					mov ecx, d3_RasterRowWidth    ; ecx = pixels in the span
					mov eax, d3_ShadowRasterColor ; ax = colour
					rep stosw                     ; fill one word at a time
				}
				/* clang-format on */
#endif
			}
			d3_RasterLeftX += d3_RasterLeftXStep;
			d3_RasterRightX += d3_RasterRightXStep;
			d3_RasterOutput16 += dd_SurfacePitchPixels;
		}
	}
}
