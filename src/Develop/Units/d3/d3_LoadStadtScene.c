/* clang-format off */
#include <stdio.h>
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
void d3_VisitSceneNodes(int obj, int a, int b, int cb);

/* ADDRESS: GOLD 0x0050d6d0 */
/* ADDRESS: GOLDDE 0x0050d6d0 */
char d3_LoadStadtScene(int name)
{
	char buf[256];

	sprintf(buf, "scenes/*stadt_%s.ed3", name);
	if (d3_LoadSceneStream(buf, 0, 0) == 0) {
		return 0;
	}
	d3_VisitSceneNodes(d3_ActiveScene, 0, 6, (int) d3_InitBuildingSceneAnimRates);
	return 1;
}
