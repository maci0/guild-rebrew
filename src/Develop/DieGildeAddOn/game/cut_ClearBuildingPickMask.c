#include "Develop/Units/d3/d3_object.h"
/* ADDRESS: GOLD 0x004d0f80 */
/* ADDRESS: GOLDTL 0x004d1fd0 */
/* ADDRESS: GOLDDETL 0x004bf2c0 */
/* ADDRESS: GOLDDE 0x004d0f80 */
char cut_ClearBuildingPickMask(char* scene_object)
{
	if (((D3_OBJECT*) scene_object)->scene_kind == 3) {
		((D3_OBJECT*) scene_object)->pick_mask = 0;
	}
	return 1;
}
