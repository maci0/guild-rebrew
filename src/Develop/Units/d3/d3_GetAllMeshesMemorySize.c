#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

int d3_GetMeshMemorySize(char* p);

/* ADDRESS: GOLDTL 0x0045a130 */
int d3_GetAllMeshesMemorySize(void)
{
	int n;
	char* p;

	n = 0;
	d3_ResetMemoryCountFlags(0x110);
	for (p = g_1042c38; p != g_1042d00; p = *(char**) (p + 0x1f8)) {
		n += d3_GetMeshMemorySize(p);
	}
	return n;
}
