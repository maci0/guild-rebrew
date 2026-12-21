#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00440140 */
/* ADDRESS: GOLDDE 0x00440140 */
void d3_InvalidateFloorChunks(char* obj)
{
	int row;
	int col;
	char* cursor;

	((D3_FLOOR_GOLD*) obj)->renderFlags.c = ((D3_FLOOR_GOLD*) obj)->renderFlags.c | 1;
	cursor = obj + 0x13f;
	for (row = 8; row != 0; row--) {
		for (col = 8; col != 0; col--) {
			*cursor = 0xff;
			cursor += 0x64;
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x0043bf20 */
/* ADDRESS: GOLDDETL 0x00434be0 */
void d3_InvalidateFloorChunks(char* floor)
{
	int i;
	int j;
	char* p;

	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
	p = floor + 0x28f;
	for (j = 0; j < 8; j++) {
		for (i = 0; i < 8; i++) {
			*p = 0xff;
			p += 0x1f4;
		}
	}
}
#endif
