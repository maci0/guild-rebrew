#include "Develop/Units/d3/client_scene_loader.h"

void d3_SetNodeScaleXYZ(int scene_node, int scale_x, int scale_y, int scale_z)
{
	int scale_xyz[4];

	scale_xyz[0] = scale_x;
	scale_xyz[1] = scale_y;
	scale_xyz[2] = scale_z;
	d3_SetNodeScale((char*) scene_node, scale_xyz);
}
