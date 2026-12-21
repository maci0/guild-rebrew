#include "Develop/Units/d3/d3_object.h"

int strcmpi(int, int);

/* ADDRESS: GOLDDETL 0x004115f0 */
/* ADDRESS: GOLD 0x004118d0 */
/* ADDRESS: GOLDDE 0x004118d0 */
char d3_MatchObjectNameCallback(int scene_object, int search_name)
{
	if (strcmpi(scene_object, search_name) == 0) {
		*&d3_FoundSceneObject = scene_object;
		return 0;
	}
	return 1;
}
