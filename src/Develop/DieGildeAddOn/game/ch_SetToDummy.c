/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern float d3_UnitAxisVectors[3];
void d3_TransformPoint(char* src, char* pos, float* out);
void d3_TransformDirection(char* src, float* v, float* out);
void d3_SetObjectRotation(char* h, float* v);

/* ADDRESS: GOLDDETL 0x004023b0 */
/* ADDRESS: GOLDDE 0x00402640 */
void ch_SetToDummy(char* obj, char* src)
{
	float v[3];
	float b[3];
	float a[4];

	if (obj != 0) {
		d3_TransformPoint(src, src + 0x4c, a);
		v[0] = 0.0f;
		v[1] = 0.0f;
		v[2] = 0.0f;
		d3_TransformDirection(src, d3_UnitAxisVectors, b);
		v[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, b);
		d3_SetObjectRotation(*(char**) (obj + 0x34), v);
		ch_SetPosition(obj, a, 1);
	}
}
