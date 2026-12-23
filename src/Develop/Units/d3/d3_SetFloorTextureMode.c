/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_Universes[];
extern unsigned char g_63373c;
/* clang-format on */
void d3_ResetFloorTileCache(void);

/* ADDRESS: GOLD 0x0043f930 */
/* ADDRESS: GOLDDE 0x0043f930 */
void d3_SetFloorTextureMode(unsigned char c)
{
	int p;
	int s;

	if (c == g_63373c) {
		return;
	}
	d3_ResetFloorTileCache();
	p = d3_CurrentFloor;
	g_63373c = c;
	if (p != 0) {
		d3_RefreshFloorTexturesIfPresent(p);
	}
	for (s = ((int) d3_Universes + 0xac); s < ((int) &d3_Universes + 0xf8ac); s += 0x3e0) {
		p = *(int*) s;
		if (p != 0 && p != d3_CurrentFloor) {
			d3_RefreshFloorTexturesIfPresent(p);
		}
	}
}
