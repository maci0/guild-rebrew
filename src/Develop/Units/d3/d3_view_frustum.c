#include "Develop/Units/d3/d3_object.h"
#if defined(REBREW_GOLD)
extern float d3_FrustumCornerRays[20];
extern float d3_FrustumPlanes[24];
extern float d3_FrameMinDepth;
#include <math.h>

/* ADDRESS: GOLD 0x004391d0 */
/* ADDRESS: GOLDDE 0x004391d0 */
void d3_UpdateViewFrustum(void)
{
	typedef struct FrustumPlaneSet {
		int count;
		char flag;
		char pad05[3];
		float planes[6][4];
	} FrustumPlaneSet;
	extern FrustumPlaneSet d3_FrustumPlaneSets[64];
	double angle_x;
	double angle_y;
	double s;
	double c;
	float fc;
	float a[3];
	float m[16];
	unsigned int mask;
	unsigned int bits;
	int count;
	int n;
	FrustumPlaneSet* entry;

	angle_x = atan2((d3_ViewportHalfWidth), (d3_ProjectionDist));
	(d3_FrustumHalfFovX) = angle_x;
	s = sin(angle_x);
	c = cos(angle_x);
	fc = c;
	d3_FrustumPlanes[0] = fc;
	d3_FrustumPlanes[1] = 0.0f;
	d3_FrustumPlanes[2] = s;
	d3_FrustumPlanes[3] = (-2e-6f);
	fc = -c;
	d3_FrustumPlanes[4] = fc;
	d3_FrustumPlanes[5] = 0.0f;
	d3_FrustumPlanes[6] = s;
	d3_FrustumPlanes[7] = 2e-6f;
	angle_y = atan2((d3_ViewportHalfHeight), -(d3_ProjectionScaleY));
	(d3_FrustumHalfFovY) = angle_y;
	d3_FrustumPlanes[8] = 0.0f;
	s = sin(angle_y);
	c = cos(angle_y);
	fc = c;
	d3_FrustumPlanes[9] = fc;
	d3_FrustumPlanes[10] = s;
	d3_FrustumPlanes[11] = 2e-6f;
	d3_FrustumPlanes[12] = 0.0f;
	fc = -c;
	d3_FrustumPlanes[13] = fc;
	d3_FrustumPlanes[14] = s;
	d3_FrustumPlanes[15] = (-2e-6f);
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[0] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[1] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[2] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[4] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[5] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[6] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[8] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[9] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[10] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[12] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[13] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[14] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	d3_FrustumCornerRays[16] = 0.0f;
	d3_FrustumCornerRays[17] = 0.0f;
	d3_FrustumCornerRays[18] = 1.0f;
	d3_FrustumPlanes[16] = 0.0f;
	d3_FrustumPlanes[17] = 0.0f;
	d3_FrustumPlanes[18] = 1.0f;
	d3_FrustumPlanes[19] = (d3_ViewportZNear);
	fc = -d3_ViewportZFar;
	d3_FrustumPlanes[20] = 0.0f;
	d3_FrustumPlanes[21] = 0.0f;
	d3_FrustumPlanes[22] = -1.0f;
	d3_FrustumPlanes[23] = fc;

	for (mask = 0; mask < 64; ++mask) {
		entry = &d3_FrustumPlaneSets[mask];
		count = 0;
		for (bits = mask; bits > 0; bits >>= 1) {
			if (bits & 1) {
				++count;
			}
		}
		entry->count = count;
		entry->flag = 0;
		n = 0;
		if (mask & 1) {
			entry->planes[n][0] = d3_FrustumPlanes[0];
			entry->planes[n][1] = d3_FrustumPlanes[1];
			entry->planes[n][2] = d3_FrustumPlanes[2];
			entry->planes[n][3] = d3_FrustumPlanes[3];
			++n;
		}
		if (mask & 2) {
			entry->planes[n][0] = d3_FrustumPlanes[4];
			entry->planes[n][1] = d3_FrustumPlanes[5];
			entry->planes[n][2] = d3_FrustumPlanes[6];
			entry->planes[n][3] = d3_FrustumPlanes[7];
			++n;
		}
		if (mask & 4) {
			entry->planes[n][0] = d3_FrustumPlanes[8];
			entry->planes[n][1] = d3_FrustumPlanes[9];
			entry->planes[n][2] = d3_FrustumPlanes[10];
			entry->planes[n][3] = d3_FrustumPlanes[11];
			++n;
		}
		if (mask & 8) {
			entry->planes[n][0] = d3_FrustumPlanes[12];
			entry->planes[n][1] = d3_FrustumPlanes[13];
			entry->planes[n][2] = d3_FrustumPlanes[14];
			entry->planes[n][3] = d3_FrustumPlanes[15];
			++n;
		}
		if (mask & 16) {
			entry->planes[n][0] = d3_FrustumPlanes[16];
			entry->planes[n][1] = d3_FrustumPlanes[17];
			entry->planes[n][2] = d3_FrustumPlanes[18];
			entry->planes[n][3] = d3_FrustumPlanes[19];
			++n;
		}
		if (mask & 32) {
			entry->planes[n][0] = d3_FrustumPlanes[20];
			entry->planes[n][1] = d3_FrustumPlanes[21];
			entry->planes[n][2] = d3_FrustumPlanes[22];
			entry->planes[n][3] = d3_FrustumPlanes[23];
			++n;
		}
	}
}

/* ADDRESS: GOLD 0x00439650 */
/* ADDRESS: GOLDDE 0x00439650 */
unsigned char d3_TestBoxAgainstFrustum(float* p, float* pmin, float* pmax)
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
		f.b = (q[0] * d3_FrustumPlanes[2] + q[-2] * d3_FrustumPlanes[0] + q[-1] * d3_FrustumPlanes[1] <
			   d3_FrustumPlanes[3]) &
			  1;
		f.s.b1 = q[0] * d3_FrustumPlanes[6] + q[-2] * d3_FrustumPlanes[4] + q[-1] * d3_FrustumPlanes[5] <
				 d3_FrustumPlanes[7];
		f.s.b2 = q[0] * d3_FrustumPlanes[10] + q[-2] * d3_FrustumPlanes[8] + q[-1] * d3_FrustumPlanes[9] <
				 d3_FrustumPlanes[11];
		f.s.b3 = q[0] * d3_FrustumPlanes[14] + q[-2] * d3_FrustumPlanes[12] + q[-1] * d3_FrustumPlanes[13] <
				 d3_FrustumPlanes[15];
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
		for (i = 8; i != 0; --i) {
			if (!(q[0] > lo)) {
				double z = q[0];
				lo = (float) z;
			}
			if (!((double) q[0] < hi)) {
				hi = (double) q[0];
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
			d3_FrameMaxDepth = d3_FrameMaxDepth > hi ? d3_FrameMaxDepth : hi;
		}
	}
	return flags.b;
}

#else
#include <math.h>

double atan2(double, double);
double sin(double);
double cos(double);

#include "Develop/DieGildeAddOn/game/game_data.h"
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
	fc = -c;
	d3_FrustumPlanes[4] = fc;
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
	fc = -c;
	d3_FrustumPlanes[13] = fc;
	d3_FrustumPlanes[14] = s;
	d3_FrustumPlanes[15] = -1e-7f;
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[0] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[1] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[2] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[4] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[5] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[6] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[8] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[9] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[10] = m[2] * 0.0f + m[6] * 0.0f + m[10];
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
	d3_FrustumCornerRays[12] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[13] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[14] = m[2] * 0.0f + m[6] * 0.0f + m[10];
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
				double z = q[0];
				lo = (float) z;
			}
			if (!((double) q[0] < hi)) {
				hi = (double) q[0];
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
			d3_FrameMaxDepth = d3_FrameMaxDepth > hi ? d3_FrameMaxDepth : hi;
		}
	}
	return flags.b;
}

#endif
