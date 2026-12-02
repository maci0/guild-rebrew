#if defined(REBREW_GOLD)
#include <math.h>

void __cdecl d3_BuildEulerRotationMatrix(float*, float*);

/* ADDRESS: GOLD 0x004391d0 */
void __cdecl d3_UpdateViewFrustum(void)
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

	angle_x = atan2((*(float*)0xfe75f8), (*(float*)0xfc5348));
	(*(float*)0xfc4a20) = angle_x;
	s = sin(angle_x);
	c = cos(angle_x);
	((float*)0xfc5068)[0] = c;
	((float*)0xfc5068)[1] = 0.0f;
	((float*)0xfc5068)[2] = s;
	((float*)0xfc5068)[3] = (-2e-6f);
	((float*)0xfc5068)[4] = -c;
	((float*)0xfc5068)[5] = 0.0f;
	((float*)0xfc5068)[6] = s;
	((float*)0xfc5068)[7] = 2e-6f;
	angle_y = atan2((*(float*)0xfe75b8), -(*(float*)0xfc2944));
	(*(float*)0xfc4c4c) = angle_y;
	((float*)0xfc5068)[8] = 0.0f;
	s = sin(angle_y);
	c = cos(angle_y);
	((float*)0xfc5068)[9] = c;
	((float*)0xfc5068)[10] = s;
	((float*)0xfc5068)[11] = 2e-6f;
	((float*)0xfc5068)[12] = 0.0f;
	((float*)0xfc5068)[13] = -c;
	((float*)0xfc5068)[14] = s;
	((float*)0xfc5068)[15] = (-2e-6f);
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*)0xfc2960)[0] = (m[0] + m[4]) * (*(float*)0x5eb788) + m[8];
	((float*)0xfc2960)[1] = (m[1] + m[5]) * (*(float*)0x5eb788) + m[9];
	((float*)0xfc2960)[2] = (m[2] + m[6]) * (*(float*)0x5eb788) + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*)0xfc2960)[4] = (m[0] + m[4]) * (*(float*)0x5eb788) + m[8];
	((float*)0xfc2960)[5] = (m[1] + m[5]) * (*(float*)0x5eb788) + m[9];
	((float*)0xfc2960)[6] = (m[2] + m[6]) * (*(float*)0x5eb788) + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*)0xfc2960)[8] = (m[0] + m[4]) * (*(float*)0x5eb788) + m[8];
	((float*)0xfc2960)[9] = (m[1] + m[5]) * (*(float*)0x5eb788) + m[9];
	((float*)0xfc2960)[10] = (m[2] + m[6]) * (*(float*)0x5eb788) + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	((float*)0xfc2960)[16] = 0.0f;
	((float*)0xfc2960)[17] = 0.0f;
	((float*)0xfc2960)[18] = 1.0f;
	((float*)0xfc5068)[16] = 0.0f;
	((float*)0xfc5068)[17] = 0.0f;
	((float*)0xfc5068)[18] = 1.0f;
	((float*)0xfc5068)[19] = (*(float*)0xfe73b4);
	((float*)0xfc5068)[20] = 0.0f;
	((float*)0xfc2960)[12] = (m[0] + m[4]) * (*(float*)0x5eb788) + m[8];
	((float*)0xfc2960)[13] = (m[1] + m[5]) * (*(float*)0x5eb788) + m[9];
	((float*)0xfc2960)[14] = (m[2] + m[6]) * (*(float*)0x5eb788) + m[10];
	((float*)0xfc5068)[21] = 0.0f;
	((float*)0xfc5068)[22] = -1.0f;
	((float*)0xfc5068)[23] = -(*(float*)0xfc2564);

    for (mask = 0; mask < 64; ++mask) {
        entry = (char*)0xfc3020 + mask * 0x68;
        count = 0;
        for (bits = mask; bits != 0; bits >>= 1)
            if (bits & 1)
                ++count;
        *(unsigned int*)entry = count;
        entry[4] = 0;
        count = 0;
        for (plane = 0; plane < 6; ++plane) {
            if (mask & (1U << plane)) {
                for (i = 0; i < 4; ++i)
                    ((int*)(entry + 8))[count * 4 + i] = ((int*)0xfc5068)[plane * 4 + i];
                ++count;
            }
        }
    }
}


/* ADDRESS: GOLD 0x00439650 */
unsigned char __cdecl d3_CalcBoxFrustumMask(float* p, float* pmin, float* pmax)
{
    unsigned char mask;
    unsigned char common;
    unsigned char flags;
    float lo;
    float hi;
    float* q;
    float* planes;
    int i;

    flags = 0;
    common = 0x3f;
    planes = (float*)0xfc5068;
    q = p + 2;
    for (i = 0; i < 8; ++i) {
        mask = (planes[0] * q[-2] + (planes[1] * q[-1] + planes[2] * q[0]) < planes[3]);
        mask |= (planes[4] * q[-2] + (planes[5] * q[-1] + planes[6] * q[0]) < planes[7]) << 1;
        mask |= (planes[8] * q[-2] + (planes[9] * q[-1] + planes[10] * q[0]) < planes[11]) << 2;
        mask |= (planes[12] * q[-2] + (planes[13] * q[-1] + planes[14] * q[0]) < planes[15]) << 3;
        mask |= (q[0] < *(float*)0xfe73b4) << 4;
        mask |= (q[0] > *(float*)0xfc2564) << 5;
        flags |= mask;
        common &= mask;
        q += 0x14;
    }
    flags |= (common != 0) << 6;
    if (!(flags & 0x40)) {
        lo = 1e10f;
        hi = -1e10f;
        q = p + 2;
        for (i = 0; i < 8; ++i) {
            if (!(q[0] > lo))
                lo = q[0];
            if (!(hi > q[0]))
                hi = q[0];
            q += 0x14;
        }
        if (pmin) {
            *pmin = lo;
            if (!(*(float*)0xfc5344 < lo))
                *(float*)0xfc5344 = lo;
        }
        if (pmax) {
            *pmax = hi;
            if (!(*(float*)0xfc5338 > hi))
                *(float*)0xfc5338 = hi;
        }
    }
    return flags;
}

#else
#include <math.h>

double __cdecl atan2(double, double);
double __cdecl sin(double);
double __cdecl cos(double);

extern float g_1052bbc;
extern float g_1052bb4;
extern float d3_ProjectionDist;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_1042ce8;
extern float g_1042fa4;
extern float d3_ViewportZNear;
extern float d3_ViewportZFar;
extern float flt_0_0;
extern float g_1042fc8[24];
extern float g_10425a0[19];

void __cdecl d3_BuildEulerRotationMatrix(float* a, float* m);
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

extern float g_10432a0;
extern float g_1043294;

/* Rebuilds the view frustum: the four side planes from the half-angles of the
 * viewport, the four corner rays and the near and far planes. */
/* ADDRESS: GOLDTL 0x00437bc0 */
/* ADDRESS: GOLDDE 0x00430e10 */
void __cdecl d3_UpdateViewFrustum(void)
{
	double angle_x;
	double angle_y;
	double s;
	double c;
	float a[3];
	float m[16];

	angle_x = atan2(g_1052bbc, d3_ProjectionDist);
	g_1042ce8 = angle_x;
	s = sin(angle_x);
	c = cos(angle_x);
	g_1042fc8[0] = c;
	g_1042fc8[1] = 0.0f;
	g_1042fc8[2] = s;
	g_1042fc8[3] = -1e-7f;
	g_1042fc8[4] = -c;
	g_1042fc8[5] = 0.0f;
	g_1042fc8[6] = s;
	g_1042fc8[7] = 1e-7f;
	angle_y = atan2(g_1052bb4, -d3_ProjectionScaleY);
	g_1042fa4 = angle_y;
	g_1042fc8[8] = 0.0f;
	s = sin(angle_y);
	c = cos(angle_y);
	g_1042fc8[9] = c;
	g_1042fc8[10] = s;
	g_1042fc8[11] = 1e-7f;
	g_1042fc8[12] = 0.0f;
	g_1042fc8[13] = -c;
	g_1042fc8[14] = s;
	g_1042fc8[15] = -1e-7f;
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	g_10425a0[0] = (m[0] + m[4]) * flt_0_0 + m[8];
	g_10425a0[1] = (m[1] + m[5]) * flt_0_0 + m[9];
	g_10425a0[2] = (m[2] + m[6]) * flt_0_0 + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	g_10425a0[4] = (m[0] + m[4]) * flt_0_0 + m[8];
	g_10425a0[5] = (m[1] + m[5]) * flt_0_0 + m[9];
	g_10425a0[6] = (m[2] + m[6]) * flt_0_0 + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	g_10425a0[8] = (m[0] + m[4]) * flt_0_0 + m[8];
	g_10425a0[9] = (m[1] + m[5]) * flt_0_0 + m[9];
	g_10425a0[10] = (m[2] + m[6]) * flt_0_0 + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	g_10425a0[16] = 0.0f;
	g_10425a0[17] = 0.0f;
	g_10425a0[18] = 1.0f;
	g_1042fc8[16] = 0.0f;
	g_1042fc8[17] = 0.0f;
	g_1042fc8[18] = 1.0f;
	g_1042fc8[19] = d3_ViewportZNear;
	g_1042fc8[20] = 0.0f;
	g_10425a0[12] = (m[0] + m[4]) * flt_0_0 + m[8];
	g_10425a0[13] = (m[1] + m[5]) * flt_0_0 + m[9];
	g_10425a0[14] = (m[2] + m[6]) * flt_0_0 + m[10];
	g_1042fc8[21] = 0.0f;
	g_1042fc8[22] = -1.0f;
	g_1042fc8[23] = -d3_ViewportZFar;
}

/* Tests the eight corner rays against the four side planes and the near/far
 * depths. Returns the plane mask; bit 6 marks a corner outside every plane.
 * When the ray set is not culled, stores the extreme depths. */
/* ADDRESS: GOLDTL 0x00437ee0 */
/* ADDRESS: GOLDDE 0x00431130 */
unsigned char __cdecl d3_TestBoxAgainstFrustum(float* p, float* pmin, float* pmax)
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
		f.b = (g_1042fc8[0] * q[-2] + g_1042fc8[1] * q[-1]
			+ g_1042fc8[2] * q[0] < g_1042fc8[3]) & 1;
		f.s.b1 = (g_1042fc8[4] * q[-2] + g_1042fc8[5] * q[-1]
			+ g_1042fc8[6] * q[0] < g_1042fc8[7]);
		f.s.b2 = (g_1042fc8[8] * q[-2] + g_1042fc8[9] * q[-1]
			+ g_1042fc8[10] * q[0] < g_1042fc8[11]);
		f.s.b3 = (g_1042fc8[12] * q[-2] + g_1042fc8[13] * q[-1]
			+ g_1042fc8[14] * q[0] < g_1042fc8[15]);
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
			if (!(q[0] > lo))
				lo = q[0];
			if (!(hi > q[0]))
				hi = q[0];
			q += 0x14;
		}
		if (pmin) {
			*pmin = lo;
			if (!(g_10432a0 < lo))
				g_10432a0 = lo;
		}
		if (pmax) {
			*pmax = hi;
			if (!(g_1043294 > hi))
				g_1043294 = hi;
		}
	}
	return flags.b;
}

#endif
