/* clang-format off */
#include <mmintrin.h>
/* clang-format on */
typedef void (*BLIT_FN)(short*, int*, int**, unsigned int);
extern unsigned char d3_FloorBlendWeights16[1024];
extern unsigned char d3_FloorBlendWeights32[4096];
extern unsigned char d3_FloorBlendWeights64[16384];
extern unsigned int g_fbb870, d3_FloorTexelBytes, d3_FloorWeightPitch, d3_FloorSourcePitch, d3_FloorOutputPitch;
extern BLIT_FN d3_BlitWeightedFloorRowsProc;
extern unsigned char g_631220;
/* ADDRESS: GOLD 0x0043eef0 */
/* ADDRESS: GOLDDE 0x0043eef0 */
void d3_BlitFloorTileCells(char* buffer, char* desc)
{
	int* corners[4];
	int* src;
	unsigned int y, x, ratio, s;
	int* lut;
	unsigned int off;
	unsigned char* m;
	corners[0] = (int*) d3_FloorBlendWeights16;
	corners[1] = (int*) d3_FloorBlendWeights32;
	corners[2] = (int*) d3_FloorBlendWeights64;
	ratio = *(unsigned int*) (desc + 12) / *(unsigned int*) (desc + 16);
	g_fbb870 = ratio;
	/* NOLINTNEXTLINE(misc-redundant-expression): the redundant test reproduces the native code */
	if (ratio >= 16 && ratio > 64) {
		s = 64;
	}
	else if (ratio < 16) {
		s = 16;
	}
	else {
		s = ratio;
	}
	src = corners[s >> 5];
	lut = (int*) (*(char**) desc + (2 - (s >> 5)) * 32);
	off = *(unsigned int*) (desc + 16) * s * 4 / *(unsigned int*) (desc + 12);
	y = 0;
	d3_FloorTexelBytes = off;
	d3_FloorWeightPitch = off * s;
	d3_FloorSourcePitch = off << 6;
	d3_FloorOutputPitch = *(unsigned int*) (desc + 12) * 2;
	for (; y < *(unsigned int*) (desc + 16); y++) {
		m = (unsigned char*) desc + 21 + y * 5;
		for (x = 0; x < *(unsigned int*) (desc + 16); x++) {
			off = (((((*(int*) (desc + 8) + y) * s) & 63) << 6) + (((*(int*) (desc + 4) + x) * s) & 63)) << 2;
			corners[0] = (int*) (lut[m[x - 1]] + off);
			corners[1] = (int*) (lut[m[x]] + off);
			corners[2] = (int*) (lut[m[x + 4]] + off);
			corners[3] = (int*) (lut[m[x + 5]] + off);
			off = g_fbb870;
			d3_BlitWeightedFloorRowsProc(
				(short*) buffer + (*(unsigned int*) (desc + 12) * y + x) * off,
				src,
				corners,
				off
			);
		}
	}
	if (g_631220) {
		_mm_empty();
	}
}
