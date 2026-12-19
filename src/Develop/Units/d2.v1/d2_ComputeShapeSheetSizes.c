/* clang-format off */
#include <math.h>
#include <string.h>
/* clang-format on */

extern int d2_MaxTextureSize;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0047a570 */
/* ADDRESS: GOLDDETL 0x00469560 */
int d2_ComputeShapeSheetSizes(int shapeCount, int cellW, int cellH, int* countOut, int* sizesOut, int allowSplit)
{
	int tmp[8];
	int n;
	int size;
	int cols;
	int rows;
	int prod;
	int sheetCount;
	int extraSheets;

	unsigned int i;
	int k;

	if (cellW > cellH) {
		n = cellW;
	}
	else {
		n = cellH;
	}
	if (shapeCount > 1) {
		cols = (sqrt(shapeCount) + 1.0);
	}
	else {
		cols = shapeCount;
	}
	n = cols * n;
	i = n;
	size = 0;
	do {
		if (i <= 0) {
			break;
		}
		i >>= 1;
		size++;
	} while (size < 0x18);
	size--;
	if (size < 1) {
		size = 1;
	}
	size = 1 << size;
	if (size < n) {
		size += size;
	}
	if (d2_MaxTextureSize < size) {
		size = d2_MaxTextureSize;
	}
	if ((float) n / (float) size < 0.9f && size > 0x40 && allowSplit != 0 && size / 2 > cellW && size / 2 > cellH) {
		size >>= 1;
	}
	cols = size / cellW;
	cols = (1.0f > (float) cols + 0.5f ? 1.0f : (float) cols + 0.5f);
	rows = size / cellH;
	rows = (1.0f > (float) rows + 0.5f ? 1.0f : (float) rows + 0.5f);
	prod = cols * rows;
	sheetCount = shapeCount / prod < 1 ? 1 : shapeCount / prod;
	for (k = 0; k < sheetCount; k++) {
		sizesOut[k] = size;
	}
	if (sheetCount >= 1 && shapeCount % prod != 0 && shapeCount > prod && allowSplit != 0) {
		{
			int nested;

			d2_ComputeShapeSheetSizes(shapeCount % prod, cellW, cellH, &nested, tmp, 0);
			if (nested > 0) {
				extraSheets = nested;
				memcpy(&sizesOut[sheetCount], tmp, extraSheets * 4);
				sheetCount += extraSheets;
			}
		}
	}
	*countOut = sheetCount;
	return 1;
}
