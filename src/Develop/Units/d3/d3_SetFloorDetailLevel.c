/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
typedef struct Nibbles {
	unsigned char lo : 4;
	unsigned char hi : 4;
} Nibbles;
/* SIZE 0x1 */

/* ADDRESS: GOLDTL 0x004428d0 */
/* ADDRESS: GOLDDETL 0x0043ad20 */
void d3_SetFloorDetailLevel(char* floor, unsigned char level, char update)
{
	if (((Nibbles*) (floor + 0x8037))->lo != level) {
		((Nibbles*) (floor + 0x8037))->lo = level;
		if (update) {
			d3_UpdateFloorLighting(floor);
		}
	}
}
