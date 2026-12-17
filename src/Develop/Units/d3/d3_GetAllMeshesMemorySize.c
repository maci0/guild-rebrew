/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0045a130 */
int d3_GetAllMeshesMemorySize(void)
{
	int n;
	char* p;

	n = 0;
	d3_ResetMemoryCountFlags(0x110);
	for (p = d3_ModelListHead; p != d3_ModelListSentinel; p = *(char**) (p + 0x1f8)) {
		n += d3_GetMeshMemorySize(p);
	}
	return n;
}
