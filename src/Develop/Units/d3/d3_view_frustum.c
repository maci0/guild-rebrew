#include "Develop/Units/d3/d3_object.h"
#if defined(REBREW_GOLD)
#include <math.h>

/* ADDRESS: GOLD 0x004391d0 */
void d3_UpdateViewFrustum(void)
{
	double angle_x;
	double angle_y;
	double s;
	double c;
	float a[3];
	float m[16];
	unsigned int mask;
	unsigned int bits;
	unsigned int count;
	unsigned int plane;
	unsigned int i;
	char* entry;

	angle_x = atan2((*(float*) 0xfe75f8), (*(float*) 0xfc5348));
	(*(float*) 0xfc4a20) = angle_x;
	s = sin(angle_x);
	c = cos(angle_x);
	((float*) 0xfc5068)[0] = c;
	((float*) 0xfc5068)[1] = 0.0f;
	((float*) 0xfc5068)[2] = s;
	((float*) 0xfc5068)[3] = (-2e-6f);
	((float*) 0xfc5068)[4] = -c;
	((float*) 0xfc5068)[5] = 0.0f;
	((float*) 0xfc5068)[6] = s;
	((float*) 0xfc5068)[7] = 2e-6f;
	angle_y = atan2((*(float*) 0xfe75b8), -(*(float*) 0xfc2944));
	(*(float*) 0xfc4c4c) = angle_y;
	((float*) 0xfc5068)[8] = 0.0f;
	s = sin(angle_y);
	c = cos(angle_y);
	((float*) 0xfc5068)[9] = c;
	((float*) 0xfc5068)[10] = s;
	((float*) 0xfc5068)[11] = 2e-6f;
	((float*) 0xfc5068)[12] = 0.0f;
	((float*) 0xfc5068)[13] = -c;
	((float*) 0xfc5068)[14] = s;
	((float*) 0xfc5068)[15] = (-2e-6f);
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) 0xfc2960)[0] = (m[0] + m[4]) * (*(float*) 0x5eb788) + m[8];
	((float*) 0xfc2960)[1] = (m[1] + m[5]) * (*(float*) 0x5eb788) + m[9];
	((float*) 0xfc2960)[2] = (m[2] + m[6]) * (*(float*) 0x5eb788) + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) 0xfc2960)[4] = (m[0] + m[4]) * (*(float*) 0x5eb788) + m[8];
	((float*) 0xfc2960)[5] = (m[1] + m[5]) * (*(float*) 0x5eb788) + m[9];
	((float*) 0xfc2960)[6] = (m[2] + m[6]) * (*(float*) 0x5eb788) + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) 0xfc2960)[8] = (m[0] + m[4]) * (*(float*) 0x5eb788) + m[8];
	((float*) 0xfc2960)[9] = (m[1] + m[5]) * (*(float*) 0x5eb788) + m[9];
	((float*) 0xfc2960)[10] = (m[2] + m[6]) * (*(float*) 0x5eb788) + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*) 0xfc2960)[16] = 0.0f;
	((float*) 0xfc2960)[17] = 0.0f;
	((float*) 0xfc2960)[18] = 1.0f;
	((float*) 0xfc5068)[16] = 0.0f;
	((float*) 0xfc5068)[17] = 0.0f;
	((float*) 0xfc5068)[18] = 1.0f;
	((float*) 0xfc5068)[19] = (*(float*) 0xfe73b4);
	((float*) 0xfc5068)[20] = 0.0f;
	((float*) 0xfc2960)[12] = (m[0] + m[4]) * (*(float*) 0x5eb788) + m[8];
	((float*) 0xfc2960)[13] = (m[1] + m[5]) * (*(float*) 0x5eb788) + m[9];
	((float*) 0xfc2960)[14] = (m[2] + m[6]) * (*(float*) 0x5eb788) + m[10];
	((float*) 0xfc5068)[21] = 0.0f;
	((float*) 0xfc5068)[22] = -1.0f;
	((float*) 0xfc5068)[23] = -(*(float*) 0xfc2564);

	for (mask = 0; mask < 64; ++mask) {
		entry = (char*) 0xfc3020 + mask * 0x68;
		count = 0;
		for (bits = mask; bits != 0; bits >>= 1) {
			if (bits & 1) {
				++count;
			}
		}
		*(unsigned int*) entry = count;
		entry[4] = 0;
		count = 0;
		for (plane = 0; plane < 6; ++plane) {
			if (mask & (1U << plane)) {
				for (i = 0; i < 4; ++i) {
					((int*) (entry + 8))[count * 4 + i] = ((int*) 0xfc5068)[plane * 4 + i];
				}
				++count;
			}
		}
	}
}

/* ADDRESS: GOLD 0x00439650 */
unsigned char d3_CalcBoxFrustumMask(float* p, float* pmin, float* pmax)
{
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} s;
	} f;
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} s;
	} common;
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} s;
	} flags;
	float lo;
	float hi;
	int i;
	float* q;

	flags.b = 0;
	common.b = 0x3f;
	q = p + 2;
	for (i = 8; i != 0; --i) {
		f.b = (q[0] * ((float*) 0xfc5068)[2] + q[-1] * ((float*) 0xfc5068)[1] + q[-2] * ((float*) 0xfc5068)[0] <
			   ((float*) 0xfc5068)[3]) &
			  1;
		f.s.b1 = q[0] * ((float*) 0xfc5068)[6] + q[-1] * ((float*) 0xfc5068)[5] + q[-2] * ((float*) 0xfc5068)[4] <
				 ((float*) 0xfc5068)[7];
		f.s.b2 = q[0] * ((float*) 0xfc5068)[10] + q[-1] * ((float*) 0xfc5068)[9] + q[-2] * ((float*) 0xfc5068)[8] <
				 ((float*) 0xfc5068)[11];
		f.s.b3 = q[0] * ((float*) 0xfc5068)[14] + q[-1] * ((float*) 0xfc5068)[13] + q[-2] * ((float*) 0xfc5068)[12] <
				 ((float*) 0xfc5068)[15];
		f.s.b4 = (q[0] < *(float*) 0xfe73b4);
		f.s.b5 = (q[0] > *(float*) 0xfc2564);
		flags.b |= f.b;
		common.b &= f.b;
		q += 0x14;
	}
	flags.s.b6 = (common.b != 0);
	if ((flags.b & 0x40) == 0) {
		lo = 1e10f;
		hi = -1e10f;
		q = p + 2;
		for (i = 8; i != 0; --i) {
			if (!(q[0] > lo)) {
				lo = q[0];
			}
			if (!(hi > q[0])) {
				hi = q[0];
			}
			q += 0x14;
		}
		if (pmin) {
			*pmin = lo;
			if (!(*(float*) 0xfc5344 < lo)) {
				*(float*) 0xfc5344 = lo;
			}
		}
		if (pmax) {
			*pmax = hi;
			if (!(hi < *(float*) 0xfc5338)) {
				*(float*) 0xfc5338 = hi;
			}
		}
	}
	return flags.b;
}

#else
#include <math.h>

double atan2(double, double);
double sin(double);
double cos(double);

extern float d3_ViewportHalfWidth;
extern float d3_ViewportHalfHeight;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_FrustumHalfFovX;
extern float d3_FrustumHalfFovY;
extern float d3_ViewportZFar;
extern float flt_0_0;
extern float d3_FrustumPlanes[24];
extern float d3_FrustumCornerRays[19];

typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} MaskBits;

typedef union {
	unsigned char b;
	MaskBits s;
} Mask;

extern float d3_FrameMinDepth;
extern float d3_FrameMaxDepth;

/* Rebuilds the view frustum: the four side planes from the half-angles of the
 * viewport, the four corner rays and the near and far planes. */
/* ADDRESS: GOLDTL 0x00437bc0 */
/* ADDRESS: GOLDDETL 0x00430e10 */
void d3_UpdateViewFrustum(void)
{
	double angle_x;
	double angle_y;
	double s;
	double c;
	float fc;
	float a[3];
	float m[16];

	angle_x = atan2(d3_ViewportHalfWidth, d3_ProjectionDist);
	d3_FrustumHalfFovX = angle_x;
	s = sin(angle_x);
	c = cos(angle_x);
	fc = c;
	d3_FrustumPlanes[0] = fc;
	d3_FrustumPlanes[1] = 0.0f;
	d3_FrustumPlanes[2] = s;
	d3_FrustumPlanes[3] = -1e-7f;
	d3_FrustumPlanes[4] = -c;
	d3_FrustumPlanes[5] = 0.0f;
	d3_FrustumPlanes[6] = s;
	d3_FrustumPlanes[7] = 1e-7f;
	angle_y = atan2(d3_ViewportHalfHeight, -d3_ProjectionScaleY);
	d3_FrustumHalfFovY = angle_y;
	d3_FrustumPlanes[8] = 0.0f;
	s = sin(angle_y);
	c = cos(angle_y);
	fc = c;
	d3_FrustumPlanes[9] = fc;
	d3_FrustumPlanes[10] = s;
	d3_FrustumPlanes[11] = 1e-7f;
	d3_FrustumPlanes[12] = 0.0f;
	d3_FrustumPlanes[13] = -c;
	d3_FrustumPlanes[14] = s;
	d3_FrustumPlanes[15] = -1e-7f;
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[0] = (m[0] + m[4]) * flt_0_0 + m[8];
	d3_FrustumCornerRays[1] = (m[1] + m[5]) * flt_0_0 + m[9];
	d3_FrustumCornerRays[2] = (m[2] + m[6]) * flt_0_0 + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[4] = (m[0] + m[4]) * flt_0_0 + m[8];
	d3_FrustumCornerRays[5] = (m[1] + m[5]) * flt_0_0 + m[9];
	d3_FrustumCornerRays[6] = (m[2] + m[6]) * flt_0_0 + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[8] = (m[0] + m[4]) * flt_0_0 + m[8];
	d3_FrustumCornerRays[9] = (m[1] + m[5]) * flt_0_0 + m[9];
	d3_FrustumCornerRays[10] = (m[2] + m[6]) * flt_0_0 + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[16] = 0.0f;
	d3_FrustumCornerRays[17] = 0.0f;
	d3_FrustumCornerRays[18] = 1.0f;
	d3_FrustumPlanes[16] = 0.0f;
	d3_FrustumPlanes[17] = 0.0f;
	d3_FrustumPlanes[18] = 1.0f;
	d3_FrustumPlanes[19] = d3_ViewportZNear;
	d3_FrustumPlanes[20] = 0.0f;
	d3_FrustumCornerRays[12] = (m[0] + m[4]) * flt_0_0 + m[8];
	d3_FrustumCornerRays[13] = (m[1] + m[5]) * flt_0_0 + m[9];
	d3_FrustumCornerRays[14] = (m[2] + m[6]) * flt_0_0 + m[10];
	d3_FrustumPlanes[23] = -d3_ViewportZFar;
	d3_FrustumPlanes[21] = 0.0f;
	d3_FrustumPlanes[22] = -1.0f;
}

/* Tests the eight corner rays against the four side planes and the near/far
 * depths. Returns the plane mask; bit 6 marks a corner outside every plane.
 * When the ray set is not culled, stores the extreme depths. */
/* ADDRESS: GOLDTL 0x00437ee0 */
/* ADDRESS: GOLDDETL 0x00431130 */
unsigned char d3_TestBoxAgainstFrustum(float* p, float* pmin, float* pmax)
{
	Mask f;
	Mask common;
	Mask flags;
	float lo;
	float hi;
	float* q;
	int i;

	flags.b = 0;
	common.b = 0x3f;
	q = p + 2;
	for (i = 0; i < 8; i++) {
		f.b = (d3_FrustumPlanes[0] * q[-2] + d3_FrustumPlanes[1] * q[-1] + d3_FrustumPlanes[2] * q[0] <
			   d3_FrustumPlanes[3]) &
			  1;
		f.s.b1 =
			(d3_FrustumPlanes[4] * q[-2] + d3_FrustumPlanes[5] * q[-1] + d3_FrustumPlanes[6] * q[0] <
			 d3_FrustumPlanes[7]);
		f.s.b2 =
			(d3_FrustumPlanes[8] * q[-2] + d3_FrustumPlanes[9] * q[-1] + d3_FrustumPlanes[10] * q[0] <
			 d3_FrustumPlanes[11]);
		f.s.b3 =
			(d3_FrustumPlanes[12] * q[-2] + d3_FrustumPlanes[13] * q[-1] + d3_FrustumPlanes[14] * q[0] <
			 d3_FrustumPlanes[15]);
		f.s.b4 = (q[0] < d3_ViewportZNear);
		f.s.b5 = (q[0] > d3_ViewportZFar);
		flags.b |= f.b;
		common.b &= f.b;
		q += 0x14;
	}
	flags.s.b6 = (common.b != 0);
	if ((flags.b & 0x40) == 0) {
		lo = 1e10f;
		hi = -1e10f;
		q = p + 2;
		for (i = 0; i < 8; i++) {
			if (!(q[0] > lo)) {
				lo = q[0];
			}
			if (!(q[0] < hi)) {
				hi = q[0];
			}
			q += 0x14;
		}
		if (pmin) {
			*pmin = lo;
			if (!(d3_FrameMinDepth < lo)) {
				d3_FrameMinDepth = lo;
			}
		}
		if (pmax) {
			*pmax = hi;
			if (!(d3_FrameMaxDepth > hi)) {
				d3_FrameMaxDepth = hi;
			}
		}
	}
	return flags.b;
}

#endif
