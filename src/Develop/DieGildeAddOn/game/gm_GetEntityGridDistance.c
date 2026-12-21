#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>

char d3_GridPointToWorld(int g, int x, int z, float* out);

/* ADDRESS: GOLDTL 0x004cf000 */
/* ADDRESS: GOLDDETL 0x004bc560 */
/* ADDRESS: GOLDDE 0x004ce200 */
float gm_GetEntityGridDistance(void* entity, int gridX, int gridZ)
{
	float world_point[8];
	struct {
		float z, x;
	} entity_xz;
	char* scene_object;

	d3_GridPointToWorld(*(int*) ((char*) d3_ActiveScene + 0xb0), gridX, gridZ, world_point);
	world_point[1] = 0.0f;
	scene_object = (char*) *(int*) ((char*) *(int*) ((char*) entity + 0x184) + 0x34);
	entity_xz.x = *(float*) (scene_object + 0x4c);
	entity_xz.z = *(float*) (scene_object + 0x54);
	world_point[4] = world_point[0] - entity_xz.x;
	return sqrt((world_point[2] - entity_xz.z) * (world_point[2] - entity_xz.z) + world_point[4] * world_point[4]);
}
