/* clang-format off */
#include <math.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

void d3_TransformPoint(char* src, char* pos, float* out);

extern float d3_UnitAxisVectors[3];

/* ADDRESS: GOLD 0x00448ac0 */
/* ADDRESS: GOLDTL 0x00444700 */
/* ADDRESS: GOLDDETL 0x0043c490 */
/* ADDRESS: GOLDDE 0x00448ac0 */
float d3_ComputeYawToTarget(char* obj, float* target)
{
	float pos[4];
	float td[4];
	float a[4];
	float r[4];
	float y;
	float dot;
	float ang;
	float s;
	float c;

	d3_TransformToObjectSpace(obj, d3_UnitAxisVectors, a);
	d3_TransformPoint(obj, obj + 0x4c, pos);
	a[0] -= pos[0];
	a[2] -= pos[2];
	a[1] = 0.0f;
	td[0] = target[0] - pos[0];
	td[2] = target[2] - pos[2];
	td[1] = 0.0f;
	d3_NormalizeVector(td);
	d3_NormalizeVector(a);
	y = td[1] * a[1];
	dot = (td[0] * a[0] + td[2] * a[2]) + y;
	ang = (float) acos(((-1.0f > dot ? -1.0f : dot) < 1.0f) ? (-1.0f > dot ? -1.0f : dot) : 1.0f);
	s = (float) sin(1.5707963267948966);
	c = (float) cos(1.5707963267948966);
	r[0] = s * a[2] + c * a[0];
	r[2] = c * a[2] - s * a[0];
	if ((td[2] * r[2] + td[0] * r[0]) + y > 0.0f) {
		ang = -ang;
	}
	return ang;
}
