/* clang-format off */
#include <stdlib.h>
/* clang-format on */

typedef struct DiamondCell {
	int val;
	char pad[0x18];
} DiamondCell;

/* ADDRESS: GOLDTL 0x00455f80 */
/* ADDRESS: GOLDDETL 0x0044b740 */
void d3_FillDiamondAreaIfHeight(
	int value,
	int unused,
	int storeval,
	int count,
	unsigned char* p,
	DiamondCell* base,
	int centerX,
	int centerY,
	int stride,
	int areaRadius
)
{
	int v;
	int n;
	int row;
	int maxRow;
	int w;
	int i;
	int end;

	if (count <= 0) {
		return;
	}
	v = value >> 16;
	n = count;
	do {
		if ((unsigned char) v >= *p) {
			row = centerY - areaRadius;
			row = row < 0 ? 0 : row;
			maxRow = centerY + areaRadius;
			while (row <= (stride - 1 < maxRow ? stride - 1 : maxRow)) {
				w = areaRadius - abs(centerY - row);
				i = centerX - w;
				i = i < 0 ? 0 : i;
				end = centerX + w;
				while (i <= (stride - 1 < end ? stride - 1 : end)) {
					base[row * stride + i].val = storeval;
					i++;
				}
				row++;
			}
		}
		p++;
		n--;
	} while (n != 0);
}
