#include "Develop/Units/d3/d3_object.h"
void d3_BuildBasisMatrixFromDir(int b, int c, float* m);
void d3_SetObjectRotation(char* p, float* v);

/* ADDRESS: GOLD 0x00455a30 */
/* ADDRESS: GOLDTL 0x004526f0 */
/* ADDRESS: GOLDDETL 0x00447fa0 */
/* ADDRESS: GOLDDE 0x00455a40 */
void d3_SetEffectDirection(char* effect, int dir, int angle)
{
	float m[16];
	float v[3];

	if (effect != 0) {
		d3_BuildBasisMatrixFromDir(dir, angle, m);
		d3_MatrixToEulerAngles(m, v);
		d3_SetObjectRotation(effect + 0xe8, v);
	}
}
