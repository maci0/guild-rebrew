typedef struct {
	float x;
	float y;
	float z;
} Vec3;
/* SIZE 0xc */

#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLDDETL 0x00411580 */
/* ADDRESS: GOLDDE 0x00411860 */
void d3_AnimateObjectTransform(char* object, Vec3* target_position, Vec3* target_rotation, int duration, int flags)
{
	d3_AnimateObjectToTransform(
		object,
		target_position->x,
		target_position->y,
		target_position->z,
		target_rotation->x,
		target_rotation->y,
		target_rotation->z,
		duration,
		flags
	);
}
