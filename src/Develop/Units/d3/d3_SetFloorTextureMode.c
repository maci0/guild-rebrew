/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
void d3_ReloadFloorTextureSlot(void);

/* ADDRESS: GOLD 0x0043f930 */
/* ADDRESS: GOLDDE 0x0043f930 */
void d3_SetFloorTextureMode(unsigned char c)
{
	int p;
	int s;

	if (c == *(unsigned char*) 0x63373c) {
		return;
	}
	d3_ReloadFloorTextureSlot();
	p = d3_CurrentFloor;
	*(unsigned char*) 0x63373c = c;
	if (p != 0) {
		d3_RefreshFloorTexturesIfPresent(p);
	}
	for (s = 0xfd7c4c; s < 0xfe744c; s += 0x3e0) {
		p = *(int*) s;
		if (p != 0 && p != d3_CurrentFloor) {
			d3_RefreshFloorTexturesIfPresent(p);
		}
	}
}
