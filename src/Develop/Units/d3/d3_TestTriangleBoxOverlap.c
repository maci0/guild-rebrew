/* clang-format off */
#include <stdlib.h>
/* clang-format on */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00412640 */
/* ADDRESS: GOLDDE 0x00412640 */
int d3_TestTriangleBoxOverlap(float** points, float* boxMin, float* boxMax)
{
	float* pointA = points[0];
	float* pointB = points[1];
	float triMin[4];
	float triMax[4];

	triMin[0] = __min(__min((double) pointA[0], (double) pointB[0]), points[2][0]);
	triMin[1] = __min(__min(pointA[1], pointB[1]), points[2][1]);
	triMin[2] = __min(__min(pointA[2], pointB[2]), points[2][2]);
	triMax[0] = __max(__max((double) pointA[0], (double) pointB[0]), points[2][0]);
	triMax[2] = __max(__max(pointA[2], pointB[2]), points[2][2]);
	if (!(triMax[0] < boxMin[0]) && !(triMin[0] > boxMax[0]) && !(triMin[1] > boxMax[1]) && !(triMax[2] < boxMin[2]) &&
		!(triMin[2] > boxMax[2])) {
		return 1;
	}
	return 0;
}
#else
/* ADDRESS: GOLDTL 0x00413e00 */
/* ADDRESS: GOLDDETL 0x004123b0 */
int d3_TestTriangleBoxOverlap(float* pointA, float* pointB, float* pointC, float* boxMin, float* boxMax)
{
	float triMin[4];
	float triMax[4];

	triMin[0] = __min(__min(pointA[0], pointB[0]), pointC[0]);
	triMin[1] = __min(__min(pointA[1], pointB[1]), pointC[1]);
	triMin[2] = __min(__min(pointA[2], pointB[2]), pointC[2]);
	triMax[0] = __max(__max(pointA[0], pointB[0]), pointC[0]);
	triMax[2] = __max(__max(pointA[2], pointB[2]), pointC[2]);
	if (!(triMax[0] < boxMin[0]) && !(triMin[0] > boxMax[0]) && !(triMin[1] > boxMax[1]) && !(triMax[2] < boxMin[2]) &&
		!(triMin[2] > boxMax[2])) {
		return 1;
	}
	return 0;
}
#endif
