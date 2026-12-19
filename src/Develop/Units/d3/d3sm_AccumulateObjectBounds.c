#include "Develop/Units/d3/d3_camera.h"
typedef float* (*D3_OBJECT_CORNER_ROWS_FN)(char* object, char* object_context, char* draw_data);

void d3_UpdateObjectCameraTransform(char* obj, char* cam, int flag);

/* Clamps eight 0x50-byte rows of the corner buffer against the first
 * three floats: low corner to the minimum, +0x10 corner to the maximum. */
/* ADDRESS: GOLDTL 0x0045a910 */
/* ADDRESS: GOLDDETL 0x0044f9d0 */
char d3sm_AccumulateObjectBounds(char* object, float* bounds)
{
	unsigned int draw_data_address;
	char* object_context;
	unsigned char flags;
	float* corner_rows;
	float* corner_row;
	int corner_index;
	int axis;

	draw_data_address = *(unsigned int*) (object + 0x1ec);
	if (draw_data_address != 0) {
		object_context = *(char**) (object + 0x1cc);
		if (object_context != 0) {
			flags = *(unsigned char*) (object + 0x216);
			if ((flags & 3) == 0 || (flags & 0xc) != 0) {
				if ((flags & 0x20) == 0) {
					d3_UpdateObjectCameraTransform(object, d3_ActiveCamera, 0);
				}
				corner_rows =
					(*(D3_OBJECT_CORNER_ROWS_FN*) (*(char**) (object_context + 0x318) +
												   0x1f0))(object, object_context, *(char**) (object + 0x1ec) + 8);
				for (corner_index = 0; corner_index < 8; corner_index++) {
					corner_row = corner_rows + corner_index * 20;
					for (axis = 0; axis < 3; axis++) {
						bounds[axis] = (double) bounds[axis] < corner_row[axis] ? bounds[axis] : corner_row[axis];
						bounds[axis + 4] =
							(double) bounds[axis + 4] > corner_row[axis] ? bounds[axis + 4] : corner_row[axis];
					}
				}
			}
		}
	}
	return 1;
}
