#include <math.h>

void __cdecl d3_NormalizeVector(float* v);
int __cdecl CompareVector3WithinTolerance(float* a, float* b, float eps);

#if defined(REBREW_GOLD)
extern char d3_NegPi[];

/* ADDRESS: GOLD 0x004539e0 */
float __cdecl d3_SignedPlanarAngle(float* a, float* b)
{
    float first[4];
    float second[4];
    float opposite[4];
    float cr[3];
    float orientation;

    second[1] = 0.0f;
    first[1] = 0.0f;
    first[0] = a[0];
    first[2] = a[2];
    second[0] = b[0];
    second[2] = b[2];
    d3_NormalizeVector(first);
    d3_NormalizeVector(second);
    if (CompareVector3WithinTolerance(first, second, 1.0e-7f))
        return 0.0f;
    opposite[0] = -second[0];
    opposite[1] = -second[1];
    opposite[2] = -second[2];
    if (CompareVector3WithinTolerance(first, opposite, 1.0e-7f))
        return *(float*) d3_NegPi;
    cr[0] = second[2] * first[1] - second[1] * first[2];
    cr[1] = second[0] * first[2] - second[2] * first[0];
    cr[2] = second[1] * first[0] - second[0] * first[1];
    orientation = *(float*) 0x5ebb94 * cr[0] + *(float*) 0x5ebb98 * cr[1] + *(float*) 0x5ebb9c * cr[2];
    if (orientation > 0.0f)
        return (float) -acos(second[2] * first[2] + second[1] * first[1] + second[0] * first[0]);
    return (float) (acos(second[2] * first[2] + second[1] * first[1] + second[0] * first[0]) - 6.2831854820251465);
}
#else
extern double g_662958;
extern float d3_BasisUpX;
extern float d3_BasisUpY;
extern float d3_BasisUpZ;

/* ADDRESS: GOLDTL 0x00451380 */
/* ADDRESS: GOLDDE 0x00446f60 */
float __cdecl d3_SignedPlanarAngle(float* vecA, float* vecB)
{
	float va[4];
	float vb[4];
	float nvb[4];
	float cr[3];
	float cross;

	va[0] = vecA[0];
	vb[1] = 0.0f;
	va[1] = 0.0f;
	va[2] = vecA[2];
	vb[0] = vecB[0];
	vb[2] = vecB[2];
	d3_NormalizeVector(va);
	d3_NormalizeVector(vb);
	if (CompareVector3WithinTolerance(va, vb, 1.0e-7f)) {
		return 0.0f;
	}
	nvb[0] = -vb[0];
	nvb[1] = -vb[1];
	nvb[2] = -vb[2];
	if (CompareVector3WithinTolerance(va, nvb, 1.0e-7f)) {
		return -3.1415927f;
	}
	cr[0] = vb[2] * va[1] - va[2] * vb[1];
	cr[1] = vb[0] * va[2] - vb[2] * va[0];
	cr[2] = vb[1] * va[0] - vb[0] * va[1];
	cross = d3_BasisUpX * cr[0] + d3_BasisUpY * cr[1] + d3_BasisUpZ * cr[2];
	if (cross > 0.0f) {
		return (float) (-asin(vb[2] * va[2] + va[1] * vb[1] + vb[0] * va[0]));
	}
	return (float) (asin(vb[2] * va[2] + va[1] * vb[1] + vb[0] * va[0]) - g_662958);
}
#endif
