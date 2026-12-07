#include "Develop/Units/d3/d3_object.h"
#include <math.h>


#if defined(REBREW_GOLD)
extern char d3_NegPi[];

extern float g_5eb788;
extern float g_5eb7d8;
extern float g_5ebb94;
extern float g_5ebb98;
extern float g_5ebb9c;
extern double g_5eb838;
extern void d3_NormalizeVector(float *);
extern int CompareVector3WithinTolerance(float *, float *, float);
extern double __cdecl acos(double);
/* ADDRESS: GOLD 0x004539e0 */
float __cdecl d3_SignedPlanarAngle(float *a, float *b)
{
    float first[4];
    float second[4];
    float opposite[4];
    float cr[3];
    float orientation;
    float *secondY = &second[1];
    float *secondZ = &second[2];

    first[0] = a[0];
    first[2] = a[2];
    *secondY = 0.0f;
    first[1] = 0.0f;
    second[0] = b[0];
    *secondZ = b[2];
    d3_NormalizeVector(first);
    d3_NormalizeVector(second);
    if (CompareVector3WithinTolerance(first, second, 1.0e-7f))
        return g_5eb788;

    opposite[0] = -second[0];
    opposite[1] = -second[1];
    opposite[2] = -second[2];
    if (CompareVector3WithinTolerance(first, opposite, 1.0e-7f))
        return g_5eb7d8;

    cr[0] = second[2] * first[1] - second[1] * first[2];
    cr[1] = second[0] * first[2] - second[2] * first[0];
    cr[2] = second[1] * first[0] - second[0] * first[1];
    orientation = g_5ebb94 * cr[0] + g_5ebb98 * cr[1] + g_5ebb9c * cr[2];
    if (orientation > g_5eb788)
        return -acos(second[0] * first[0] + (second[2] * first[2] + second[1] * first[1]));
    return acos(second[0] * first[0] + (second[2] * first[2] + second[1] * first[1])) - g_5eb838;
}
#else
extern double dbl_two_pi;
extern float d3_BasisUpX;
extern float d3_BasisUpY;
extern float d3_BasisUpZ;

/* ADDRESS: GOLDTL 0x00451380 */
/* ADDRESS: GOLDDE 0x00446f60 */
float d3_SignedPlanarAngle(float* vecA, float* vecB)
{
	float va[4];
	float vb[4];
	float nvb[4];
	float cr[3];
	float cross;
	float* vbY = &vb[1];
	float* vbZ = &vb[2];

	va[0] = vecA[0];
	*vbY = 0.0f;
	va[1] = 0.0f;
	va[2] = vecA[2];
	vb[0] = vecB[0];
	*vbZ = vecB[2];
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
	cr[0] = vb[2] * va[1] - vb[1] * va[2];
	cr[1] = vb[0] * va[2] - vb[2] * va[0];
	cr[2] = vb[1] * va[0] - vb[0] * va[1];
	cross = d3_BasisUpX * cr[0] + d3_BasisUpY * cr[1] + d3_BasisUpZ * cr[2];
	if (cross > 0.0f) {
		return (-asin(vb[2] * va[2] + vb[1] * va[1] + vb[0] * va[0]));
	}
	return (asin(vb[2] * va[2] + vb[1] * va[1] + vb[0] * va[0]) - dbl_two_pi);
}
#endif
