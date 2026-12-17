#include "Develop/Units/d2.v1/d2_surface_record.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#include <string.h>
/* ADDRESS: GOLDTL 0x0047a990 */
/* ADDRESS: GOLDDETL 0x00469980 */
unsigned int d2_BlitRgb24ShapeToSurface(int x, int y, char* shape, char* surface)
{
	u32* outputWordCursor = 0;
	u16 pixelValue;
	u16* destinationPixel;
	int rowPixelCount;
	int* rowRunCounts;
	u16 words[0x480];
	u32* runData;
	int loopIndex;

	u16* destinationRow;

	int rowsRemaining;
	int runIndex;

	u8 colorByte0;
	u8 colorByte1;
	u8 colorByte2;
	int rowIndex;
	u8* sourceColorBytes;

	if (*(int*) (shape + 0x26) != -1) {
		runData = (u32*) (shape + 0x36);
		rowRunCounts = (int*) (shape + 0x32);
		rowIndex = 0;
		if (*(u16*) (shape + 10) > rowIndex) {
			do {
				runIndex = 0;
				destinationPixel = (u16*) (((D2_SURFACE_RECORD*) surface)->f_1c.s32 +
										   ((rowIndex + y) * ((D2_SURFACE_RECORD*) surface)->f_10 + x) * 2);
				if (*rowRunCounts > 0) {
					do {
						loopIndex = 0;
						if ((int) (*runData / 3) > 0) {
							do {
								*destinationPixel = 0;
								loopIndex += 1;
							} while (loopIndex < (int) (*runData / 3));
						}
						loopIndex = 0;
						outputWordCursor = (u32*) ((int) destinationPixel + ((*runData / 3) * 2));
						if ((int) runData[1] > 0) {
							sourceColorBytes = (u8*) ((int) runData + 10);
							do {
								colorByte0 = sourceColorBytes[-2];
								colorByte1 = sourceColorBytes[-1];
								sourceColorBytes[-2] = colorByte0 >> 3;
								colorByte2 = *sourceColorBytes;
								sourceColorBytes[-1] = colorByte1 >> 3;
								*sourceColorBytes = colorByte2 >> 3;
								pixelValue =
									(((u16) (sourceColorBytes[-2]) << 5 | (u16) (sourceColorBytes[-1])) << 5 |
									 (u16) (*sourceColorBytes));
								words[loopIndex] = pixelValue;
								if (!pixelValue) {
									words[loopIndex] = 0x421;
								}
								words[loopIndex] |= 0x8000;
								loopIndex += 1;
								sourceColorBytes = sourceColorBytes + 3;
							} while (loopIndex < (int) runData[1]);
						}
						memcpy(outputWordCursor, words, runData[1] * 2);
						destinationPixel = (u16*) ((int) outputWordCursor + runData[1] * 2);
						runData = (u32*) ((int) runData + runData[1] * 3 + 8);
						runIndex += 1;
					} while (runIndex < *rowRunCounts);
				}
				rowRunCounts = (int*) runData;
				runData = (u32*) (rowRunCounts + 1);
				rowIndex += 1;
			} while (rowIndex < (int) *(u16*) (shape + 10));
			return 1;
		}
		return 1;
	}
	rowIndex = 0;
	rowsRemaining = *(u16*) (shape + 10);
	rowIndex = *(u16*) (shape + 6);
	sourceColorBytes = (u8*) (((D2_SURFACE_RECORD*) surface)->f_10 * y + x);
	destinationRow = (u16*) (((D2_SURFACE_RECORD*) surface)->f_1c.s32 + (int) sourceColorBytes * 2);
	sourceColorBytes = (u8*) (shape + 0x32);
	while (rowsRemaining > 0) {
		if (rowIndex > 0) {
			rowPixelCount = rowIndex;
			do {
				if ((*sourceColorBytes) || (sourceColorBytes[1])) {
					colorByte0 = sourceColorBytes[1];
					colorByte1 = sourceColorBytes[2];
					colorByte2 = *sourceColorBytes;
					*sourceColorBytes = colorByte2 >> 3;
					sourceColorBytes[1] = colorByte0 >> 3;
					sourceColorBytes[2] = colorByte1 >> 3;
					pixelValue =
						(((u16) (*sourceColorBytes) << 5 | (u16) (sourceColorBytes[1])) << 5 |
						 (u16) (sourceColorBytes[2]));
					*destinationRow = pixelValue;
					if (!pixelValue) {
						*destinationRow = 0x421;
					}
					*(u8*) ((int) destinationRow + 1) = *(u8*) ((int) destinationRow + 1) | 0x80;
				}
				destinationRow = destinationRow + 1;
				sourceColorBytes = sourceColorBytes + 3;
			} while (--rowPixelCount);
		}
		destinationRow = destinationRow + (((D2_SURFACE_RECORD*) surface)->f_10 - rowIndex);
		rowsRemaining--;
	}
	return 1;
}
