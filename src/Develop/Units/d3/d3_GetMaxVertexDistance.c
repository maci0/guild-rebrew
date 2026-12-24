#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_mesh.h"

#include <math.h>

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} D3_DISTANCE_VERTEX;

/* ADDRESS: GOLDDETL 0x0042e970 */
/* ADDRESS: GOLDDE 0x00434d00 */
float d3_GetMaxVertexDistance(D3_DISTANCE_VERTEX* vertices, int vertex_count)
{
	float max_distance_squared;
	float distance_squared;
	int vertex_index;

	max_distance_squared = (-1.0f);
	for (vertex_index = 0; vertex_index < vertex_count; vertex_index++) {
		distance_squared = vertices[vertex_index].x * vertices[vertex_index].x +
						   vertices[vertex_index].z * vertices[vertex_index].z +
						   vertices[vertex_index].y * vertices[vertex_index].y;
		if (!(max_distance_squared > distance_squared)) {
			max_distance_squared = distance_squared;
		}
	}
	return sqrt(max_distance_squared);
}
