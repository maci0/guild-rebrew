/* clang-format off */
#include "d3_floor.h"
/* clang-format on */

/* Native expects valid coordinates and distinct low-byte region values. */
/* ADDRESS: GOLDDETL 0x00434c20 */
/* ADDRESS: GOLDDE 0x00440170 */
void d3_FillWaterRegion(
	unsigned char* regionen,
	int breite,
	int x,
	int y,
	unsigned char alte_region,
	unsigned char neue_region
)
{
	regionen[y * breite + x] = neue_region;
	if (x + 1 < breite && regionen[y * breite + x + 1] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x + 1, y, alte_region, neue_region);
	}
	if (x - 1 >= 0 && regionen[y * breite + x - 1] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x - 1, y, alte_region, neue_region);
	}
	if (y + 1 < breite && regionen[(y + 1) * breite + x] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x, y + 1, alte_region, neue_region);
	}
	if (y - 1 >= 0 && regionen[(y - 1) * breite + x] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x, y - 1, alte_region, neue_region);
	}
}
