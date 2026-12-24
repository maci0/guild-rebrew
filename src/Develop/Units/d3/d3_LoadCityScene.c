/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int sprintf(char*, const char*, ...);
/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
void d3_TraverseSceneObjects(int, int, int, void (*)(void));

/* ADDRESS: GOLDDETL 0x004fb840 */
/* ADDRESS: GOLD 0x0050d6d0 */
/* ADDRESS: GOLDDE 0x0050d6d0 */
char d3_LoadCityScene(const char* name)
{
	char path[256];

	sprintf(path, "scenes/*stadt_%s.ed3", name);
	if (!d3_LoadScene(path, 0, 0)) {
		return 0;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
	return 1;
}
