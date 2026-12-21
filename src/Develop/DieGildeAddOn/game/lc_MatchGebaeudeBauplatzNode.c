/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
/* clang-format on */

#ifdef REBREW_GOLD
void d3_TransformPoint(char* object, float* position, float* result);
#else
void d3_TransformPoint(char* object, float* position, float* result);
#endif

/* ADDRESS: GOLDTL 0x00598550 */
/* ADDRESS: GOLDDETL 0x0057dd00 */
/* ADDRESS: GOLDDE 0x0058fba0 */
char lc_MatchGebaeudeBauplatzNode(char* object, void* context)
{
	float position[4];
	LC_GEBAEUDE_BAUPLATZ* result;
	char* name;

	result = context;
	if (_strnicmp(object, "bk_", 3) == 0 || _strnicmp(object + 1, "bk_", 3) == 0) {
#ifdef REBREW_GOLD
		d3_TransformPoint(object, (float*) (object + 0x4c), position);
#else
		d3_TransformPoint(object, (float*) (object + 0x4c), position);
#endif
		if (CompareVector3WithinTolerance(result->position, position, 100.0f)) {
			result->node = object;
			name = strstr(object, "bk_");
			if (name != 0) {
				strcpy(result->name, name);
			}
			return 0;
		}
	}
	return 1;
}
