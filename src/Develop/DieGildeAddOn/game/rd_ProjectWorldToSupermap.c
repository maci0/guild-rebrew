/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004bd710 */
/* ADDRESS: GOLDTL 0x004bdfb0 */
/* ADDRESS: GOLDDETL 0x004abb30 */
/* ADDRESS: GOLDDE 0x004bd710 */
void rd_ProjectWorldToSupermap(float* ox, float* oy, float* position, char* object, char** ctx)
{
	float v[4];

	d3_TransformToObjectSpace(object, position, v);
#ifdef REBREW_GOLD
	*ox = (v[0] - *(float*) (*ctx + 0x90)) / *(float*) (*ctx + 0xa0);
	*oy = (v[2] - *(float*) (*ctx + 0x98)) / *(float*) (*ctx + 0xb8);
#else
	*ox = (v[0] - *(float*) (*ctx + 0x50)) / *(float*) (*ctx + 0x60);
	*oy = (v[2] - *(float*) (*ctx + 0x58)) / *(float*) (*ctx + 0x78);
#endif
}
