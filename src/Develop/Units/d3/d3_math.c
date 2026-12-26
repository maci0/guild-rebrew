/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */

#if defined(REBREW_GOLD)
#define A(i, j) (((INV_MATRIX*) a)->m[i][j])
#define O(i, j) (((INV_MATRIX*) out)->m[i][j])
#define det2x2(a, b, c, d) ((a) * (d) - (b) * (c))
/* The arguments stay without parentheses: MSVC 6 orders the x87 code by them. */
/* NOLINTBEGIN(bugprone-macro-parentheses) */
#define det3x3(a1, a2, a3, b1, b2, b3, c1, c2, c3)                                                                     \
	(a1 * det2x2(b2, b3, c2, c3) - b1 * det2x2(a2, a3, c2, c3) + c1 * det2x2(a2, a3, b2, b3))
/* NOLINTEND(bugprone-macro-parentheses) */
/* determinant of rows r, s, t and columns i, j, k */
#define MINOR(r, s, t, i, j, k) det3x3(A(r, i), A(r, j), A(r, k), A(s, i), A(s, j), A(s, k), A(t, i), A(t, j), A(t, k))
#endif

#if defined(REBREW_GOLD)
typedef struct {
	float m[4][4];
} INV_MATRIX;

#endif

#if defined(REBREW_GOLD)
extern float g_5eb788;
#endif
extern float flt_0_0;

#if !defined(REBREW_GOLD)
void d3_BuildBasisMatrixFromDir(float* dir, float angle, float* mat);
#endif

/* Three rows of four: the forward and the right axis, then the up axis, whose three values
 * have their own names. d3_UpdateCannonAimMatrices reads each row as a vector. */
const float d3_UnitAxisVectors[8] = {0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
const float d3_BasisUpX = 0.0f;
const float d3_BasisUpY = 1.0f;
const float d3_BasisUpZ = 0.0f;
const float d3_TwoPi = 6.2831855f;
float d3_ZeroVec4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
char d3_ZeroRotationVec4[16] =
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/* ADDRESS: GOLDTL 0x00451340 */
/* ADDRESS: GOLDDETL 0x00446f20 */
/* ADDRESS: GOLDDE 0x004539b0 */
void d3_LerpVec3(float* start, float* end, float t, float* out)
{
	out[0] = (end[0] - start[0]) * t + start[0];
	out[1] = (end[1] - start[1]) * t + start[1];
	out[2] = (end[2] - start[2]) * t + start[2];
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004539e0 */
/* ADDRESS: GOLDDE 0x004539f0 */
float d3_SignedPlanarAngle(float* a, float* b)
{
	float first[4];
	float second[4];
	float opposite[4];
	float cr[3];
	float orientation;
	float* secondY = &second[1];
	float* secondZ = &second[2];

	first[0] = a[0];
	first[2] = a[2];
	*secondY = 0.0f;
	first[1] = 0.0f;
	second[0] = b[0];
	*secondZ = b[2];
	d3_NormalizeVector(first);
	d3_NormalizeVector(second);
	if (CompareVector3WithinTolerance(first, second, 1.0e-7f)) {
		return g_5eb788;
	}

	opposite[0] = -second[0];
	opposite[1] = -second[1];
	opposite[2] = -second[2];
	if (CompareVector3WithinTolerance(first, opposite, 1.0e-7f)) {
		return -3.1415927f;
	}

	cr[0] = second[2] * first[1] - second[1] * first[2];
	cr[1] = second[0] * first[2] - second[2] * first[0];
	cr[2] = second[1] * first[0] - second[0] * first[1];
	orientation = d3_BasisUpX * cr[0] + d3_BasisUpY * cr[1] + d3_BasisUpZ * cr[2];
	if (orientation > g_5eb788) {
		return -acos(second[0] * first[0] + (second[2] * first[2] + second[1] * first[1]));
	}
	return acos(second[0] * first[0] + (second[2] * first[2] + second[1] * first[1])) - 6.2831855f;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00451380 */
/* ADDRESS: GOLDDETL 0x00446f60 */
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
		return (-acos(vb[2] * va[2] + vb[1] * va[1] + vb[0] * va[0]));
	}
	return (acos(vb[2] * va[2] + vb[1] * va[1] + vb[0] * va[0]) - 6.2831855f);
}

#endif
/* ADDRESS: GOLD 0x00453b30 */
/* ADDRESS: GOLDTL 0x004514d0 */
/* ADDRESS: GOLDDETL 0x004470b0 */
/* ADDRESS: GOLDDE 0x00453b40 */
float d3_WrapYawDelta(int left, int right)
{
	float value;

	value = d3_SignedPlanarAngle(left, right);
	if (value < -3.1415927f) {
		value = value + *(float*) ((char*) &d3_TwoPi);
	}
	return value;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00453b60 */
/* ADDRESS: GOLDDE 0x00453b70 */
void d3_BuildBasisMatrixFromDir(int dirArg, int angleArg, float* mat)
{
	float* dir = (float*) dirArg;
	float s;
	float c;
	float v[4];
	float t;
	float dotOffset;

	v[2] = d3_BasisUpZ;
	s = sin(*(float*) &angleArg);
	c = cos(*(float*) &angleArg);
	v[0] = d3_BasisUpX * c - d3_BasisUpY * s;
	v[1] = d3_BasisUpX * s + d3_BasisUpY * c;
	mat[8] = dir[0];
	mat[9] = dir[1];
	mat[10] = dir[2];
	d3_NormalizeVector(mat + 8);
	dotOffset = -(v[0] * mat[8] + v[2] * mat[10] + v[1] * mat[9]);
	mat[4] = dotOffset * mat[8] + v[0];
	mat[5] = dotOffset * mat[9] + v[1];
	mat[6] = dotOffset * mat[10] + v[2];
	if (1.0e-7f > (float) sqrt(mat[6] * mat[6] + mat[5] * mat[5] + mat[4] * mat[4])) {
		t = -mat[9];
		mat[4] = t * mat[8] + d3_BasisUpX;
		mat[5] = t * mat[9] + d3_BasisUpY;
		mat[6] = t * mat[10] + d3_BasisUpZ;
		if ((float) sqrt(mat[6] * mat[6] + mat[4] * mat[4] + mat[5] * mat[5]) < 1.0e-7f) {
			t = -mat[10];
			mat[4] = t * mat[8] + d3_UnitAxisVectors[0];
			mat[5] = t * mat[9] + d3_UnitAxisVectors[1];
			mat[6] = t * mat[10] + d3_UnitAxisVectors[2];
			if ((float) sqrt(mat[6] * mat[6] + mat[4] * mat[4] + mat[5] * mat[5]) < 1.0e-7f) {
				d3_SetIdentityMatrix4x4(mat);
				return;
			}
		}
	}
	d3_NormalizeVector(mat + 4);
	mat[0xb] = 0.0f;
	mat[7] = 0.0f;
	mat[3] = 0.0f;
	mat[0xf] = 1.0f;
	mat[0] = (*(mat + 5)) * mat[10] - (*(mat + 9)) * mat[6];
	mat[1] = mat[8] * mat[6] - (*(mat + 4)) * mat[10];
	mat[2] = mat[4] * mat[9] - mat[8] * mat[5];
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00451500 */
/* ADDRESS: GOLDDETL 0x004470e0 */
void d3_BuildBasisMatrixFromDir(float* dir, float angle, float* mat)
{
	float s;
	float c;
	float v[4];
	float t;
	float dotOffset;

	v[2] = d3_BasisUpZ;
	s = sin(angle);
	c = cos(angle);
	v[0] = d3_BasisUpX * c - d3_BasisUpY * s;
	v[1] = d3_BasisUpX * s + d3_BasisUpY * c;
	mat[8] = dir[0];
	mat[9] = dir[1];
	mat[10] = dir[2];
	d3_NormalizeVector(mat + 8);
	dotOffset = -(v[0] * mat[8] + v[2] * mat[10] + v[1] * mat[9]);
	mat[4] = dotOffset * mat[8] + v[0];
	mat[5] = dotOffset * mat[9] + v[1];
	mat[6] = dotOffset * mat[10] + v[2];
	if (1.0e-7f > (float) sqrt(mat[6] * mat[6] + mat[4] * mat[4] + mat[5] * mat[5])) {
		t = -mat[9];
		mat[4] = t * mat[8] + d3_BasisUpX;
		mat[5] = t * mat[9] + d3_BasisUpY;
		mat[6] = t * mat[10] + d3_BasisUpZ;
		if ((float) sqrt(mat[6] * mat[6] + mat[4] * mat[4] + mat[5] * mat[5]) < 1.0e-7f) {
			t = -mat[10];
			mat[4] = t * mat[8] + d3_UnitAxisVectors[0];
			mat[5] = t * mat[9] + d3_UnitAxisVectors[1];
			mat[6] = t * mat[10] + d3_UnitAxisVectors[2];
			if ((float) sqrt(mat[6] * mat[6] + mat[4] * mat[4] + mat[5] * mat[5]) < 1.0e-7f) {
				mat[0xe] = 0.0f;
				mat[0xd] = 0.0f;
				mat[0xc] = 0.0f;
				mat[0xb] = 0.0f;
				mat[9] = 0.0f;
				mat[8] = 0.0f;
				mat[7] = 0.0f;
				mat[6] = 0.0f;
				mat[4] = 0.0f;
				mat[3] = 0.0f;
				mat[2] = 0.0f;
				mat[1] = 0.0f;
				mat[0xf] = 1.0f;
				mat[10] = 1.0f;
				mat[5] = 1.0f;
				mat[0] = 1.0f;
				return;
			}
		}
	}
	d3_NormalizeVector(mat + 4);
	mat[0xb] = 0.0f;
	mat[7] = 0.0f;
	mat[3] = 0.0f;
	mat[0xf] = 1.0f;
	mat[0] = (*(mat + 5)) * mat[10] - (*(mat + 9)) * mat[6];
	mat[1] = mat[8] * mat[6] - (*(mat + 4)) * mat[10];
	mat[2] = mat[4] * mat[9] - mat[8] * mat[5];
}

#endif
/* ADDRESS: GOLDDETL 0x00447300 */
/* ADDRESS: GOLDDE 0x00453d60 */
void d3_WrapEulerAnglesPi(float* a, float* b, float* oa, float* ob)
{
	int k;
	float t;
	float d;
	float x;

	for (k = 0; k < 3; k++) {
		oa[k] = (fmod(a[k], 6.2831855f));
		ob[k] = t = fmod(b[k], 6.2831855f);
		d = (fabs(t - oa[k]));
		x = oa[k] + 6.2831855f;
		if (d > fabs(t - x)) {
			oa[k] = x;
		}
		else {
			x = oa[k] - 6.2831855f;
			if (d > fabs(t - x)) {
				oa[k] = x;
			}
		}
	}
}

/* Hermite blend. The parentheses around the first two terms keep c2 from */
/* evaluating the third product first. */
/* ADDRESS: GOLDTL 0x004517e0 */
/* ADDRESS: GOLDDETL 0x004473c0 */
/* ADDRESS: GOLDDE 0x00453e20 */
float d3_EvalHermiteSpline(float p0, float p1, float m0, float m1, float t)
{
	float t2;
	float t3;

	t2 = t * t;
	t3 = t * t2;
	return (p0 * (2.0f * t3 - 3.0f * t2 + 1.0f) + p1 * (3.0f * t2 - 2.0f * t3)) + m0 * (t3 - 2.0f * t2 + t) +
		   m1 * (t3 - t2);
}

/* ADDRESS: GOLDTL 0x00451840 */
/* ADDRESS: GOLDDETL 0x00447420 */
/* ADDRESS: GOLDDE 0x00453e80 */
int CompareVector3WithinTolerance(float* a, float* b, float eps)
{
	if (!(fabs(b[0] - a[0]) <= eps) || !(fabs(b[1] - a[1]) <= eps) || !(fabs(b[2] - a[2]) <= eps)) {
		return 0;
	}
	return 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00453ed0 */
/* ADDRESS: GOLDDE 0x00453ee0 */
void d3_MultiplyAffineMatrices(float* a, float* b, float* out)
{
	out[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8];
	out[1] = a[1] * b[5] + b[1] * a[0] + b[9] * a[2];
	out[2] = a[1] * b[6] + b[2] * a[0] + b[10] * a[2];
	out[3] = 0.0f;
	out[4] = a[4] * b[0] + a[6] * b[8] + a[5] * b[4];
	out[5] = b[9] * a[6] + b[5] * a[5] + b[1] * a[4];
	out[6] = b[10] * a[6] + b[6] * a[5] + b[2] * a[4];
	out[7] = 0.0f;
	out[8] = a[8] * b[0] + a[10] * b[8] + a[9] * b[4];
	out[9] = b[9] * a[10] + b[5] * a[9] + b[1] * a[8];
	out[10] = b[10] * a[10] + b[6] * a[9] + b[2] * a[8];
	out[11] = 0.0f;
	out[12] = a[12] * b[0] + a[14] * b[8] + a[13] * b[4] + b[12];
	out[13] = b[9] * a[14] + b[5] * a[13] + b[1] * a[12] + b[13];
	out[14] = b[10] * a[14] + b[6] * a[13] + b[2] * a[12] + b[14];
	out[15] = 1.0f;
}

/* ADDRESS: GOLD 0x00454030 */
/* ADDRESS: GOLDDE 0x00454040 */
void d3_TransposeMatrix4x4(int* src, int* dst)
{
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++) {
			dst[i * 4 + j] = src[j * 4 + i];
		}
	}
}

/* ADDRESS: GOLD 0x00454060 */
/* ADDRESS: GOLDDE 0x00454070 */
void d3_InvertMatrix4x4(float* a, float* out)
{
	float determinant, scale;

	determinant = A(0, 0) * MINOR(1, 2, 3, 1, 2, 3) - A(1, 0) * MINOR(0, 2, 3, 1, 2, 3) +
				  A(2, 0) * MINOR(0, 1, 3, 1, 2, 3) - A(3, 0) * MINOR(0, 1, 2, 1, 2, 3);
	if (fabs(determinant) < 1.0e-7f) {
		d3_TransposeMatrix4x4((int*) a, (int*) out);
		return;
	}
	scale = 1.0f / determinant;
	O(0, 0) = MINOR(1, 2, 3, 1, 2, 3) * scale;
	O(0, 1) = -(MINOR(0, 2, 3, 1, 2, 3) * scale);
	O(0, 2) = MINOR(0, 1, 3, 1, 2, 3) * scale;
	O(0, 3) = -(MINOR(0, 1, 2, 1, 2, 3) * scale);
	O(1, 0) = -(MINOR(1, 2, 3, 0, 2, 3) * scale);
	O(1, 1) = MINOR(0, 2, 3, 0, 2, 3) * scale;
	O(1, 2) = -(MINOR(0, 1, 3, 0, 2, 3) * scale);
	O(1, 3) = MINOR(0, 1, 2, 0, 2, 3) * scale;
	O(2, 0) = MINOR(1, 2, 3, 0, 1, 3) * scale;
	O(2, 1) = -(MINOR(0, 2, 3, 0, 1, 3) * scale);
	O(2, 2) = MINOR(0, 1, 3, 0, 1, 3) * scale;
	O(2, 3) = -(MINOR(0, 1, 2, 0, 1, 3) * scale);
	O(3, 0) = -(MINOR(1, 2, 3, 0, 1, 2) * scale);
	O(3, 1) = MINOR(0, 2, 3, 0, 1, 2) * scale;
	O(3, 2) = -(MINOR(0, 1, 3, 0, 1, 2) * scale);
	O(3, 3) = MINOR(0, 1, 2, 0, 1, 2) * scale;
}

/* ADDRESS: GOLD 0x00454500 */
/* ADDRESS: GOLDDE 0x00454510 */
void d3_SetIdentityMatrix4x4(float* m)
{
	int n;

	n = 0x40;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (m);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, m           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle clear_tail       ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	clear_tail:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	m[15] = 1.0f;
	m[10] = 1.0f;
	m[5] = 1.0f;
	m[0] = 1.0f;
}

#endif
/* ADDRESS: GOLDTL 0x004518a0 */
/* ADDRESS: GOLDDETL 0x00447480 */
/* ADDRESS: GOLDDE 0x00454560 */
void d3_NormalizeVector(float* v)
{
	float x;
	float y;
	float z;
	float len;

	z = v[2];
	y = v[1];
	x = v[0];
	len = sqrt(x * x + y * y + z * z);
	if (len != flt_0_0) {
		len = 1.0f / len;
		v[0] *= len;
		v[1] *= len;
		v[2] *= len;
	}
	else {
		v[0] = 0.0f;
		v[1] = 0.0f;
		v[2] = 0.0f;
	}
}

/* ADDRESS: GOLDDETL 0x004474e0 */
/* ADDRESS: GOLDDE 0x004545c0 */
void d3_BuildEulerRotationMatrix(float* a, float* m)
{
	float sx;
	float sy;
	float sz;
	float cx;
	float cz;
	float czsy;
	float t[2];

	sx = (sin(a[0]));
	sy = (sin(a[1]));
	sz = (sin(a[2]));
	cx = (cos(a[0]));
	t[0] = (cos(a[1]));
	cz = (cos(a[2]));
	m[11] = 0.0f;
	m[7] = 0.0f;
	m[3] = 0.0f;
	m[14] = 0.0f;
	m[13] = 0.0f;
	m[12] = 0.0f;
	m[15] = 1.0f;
	czsy = cz * sy;
	t[1] = sz * sy;
	m[0] = cz * t[0];
	m[1] = czsy * sx - cx * sz;
	m[2] = czsy * cx + sz * sx;
	m[4] = t[0] * sz;
	m[5] = cx * cz + t[1] * sx;
	m[6] = t[1] * cx - cz * sx;
	m[8] = -sy;
	m[9] = t[0] * sx;
	m[10] = t[0] * cx;
}

/* ADDRESS: GOLDDETL 0x004475b0 */
/* ADDRESS: GOLDDE 0x00454690 */
void d3_MatrixToEulerAngles(float* m, float* e)
{
	float c;

	c = (sqrt(m[0] * m[0] + m[4] * m[4]));
	if (c > 1.9073486328125e-06) {
		e[0] = (atan2(m[9], m[10]));
		e[1] = (atan2(-m[8], c));
		e[2] = (atan2(m[4], m[0]));
	}
	else {
		e[0] = (atan2(-m[6], m[5]));
		e[1] = (atan2(-m[8], c));
		e[2] = 0.0f;
	}
}

/* ADDRESS: GOLDTL 0x00451a40 */
void d3_ExtractBoxCenterAndAngles(float* corners, float* centerOut, float* anglesOut)
{
	float basis[16];
	float u[4];
	float v[4];
	float t[4];
	int i;

	basis[14] = 0.0f;
	basis[13] = 0.0f;
	basis[12] = 0.0f;
	basis[11] = 0.0f;
	basis[9] = 0.0f;
	basis[8] = 0.0f;
	basis[7] = 0.0f;
	basis[6] = 0.0f;
	basis[4] = 0.0f;
	basis[3] = 0.0f;
	basis[2] = 0.0f;
	basis[1] = 0.0f;
	basis[15] = 1.0f;
	basis[10] = 1.0f;
	basis[5] = 1.0f;
	basis[0] = 1.0f;
	u[0] = corners[0x10] - corners[0x14];
	u[1] = corners[0x11] - corners[0x15];
	u[2] = corners[0x12] - corners[0x16];
	v[0] = corners[0] - corners[4];
	v[1] = corners[1] - corners[5];
	v[2] = corners[2] - corners[6];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = corners[0x18] - corners[0x1c];
	v[1] = corners[0x19] - corners[0x1d];
	v[2] = corners[0x1a] - corners[0x1e];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = corners[8] - corners[0xc];
	v[1] = corners[9] - corners[0xd];
	v[2] = corners[0xa] - corners[0xe];
	t[0] = v[0] + u[0];
	t[1] = v[1] + u[1];
	t[2] = v[2] + u[2];
	basis[0] = t[0];
	basis[1] = t[1];
	basis[2] = t[2];
	d3_NormalizeVector(basis + 0);

	u[0] = corners[0x1c] - corners[0x14];
	u[1] = corners[0x1d] - corners[0x15];
	u[2] = corners[0x1e] - corners[0x16];
	v[0] = corners[0xc] - corners[4];
	v[1] = corners[0xd] - corners[5];
	v[2] = corners[0xe] - corners[6];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = corners[0x18] - corners[0x10];
	v[1] = corners[0x19] - corners[0x11];
	v[2] = corners[0x1a] - corners[0x12];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = corners[8] - corners[0];
	v[1] = corners[9] - corners[1];
	v[2] = corners[0xa] - corners[2];
	t[0] = v[0] + u[0];
	t[1] = v[1] + u[1];
	t[2] = v[2] + u[2];
	basis[4] = t[0];
	basis[5] = t[1];
	basis[6] = t[2];
	d3_NormalizeVector(basis + 4);

	u[0] = corners[4] - corners[0x14];
	u[1] = corners[5] - corners[0x15];
	u[2] = corners[6] - corners[0x16];
	v[0] = corners[0xc] - corners[0x1c];
	v[1] = corners[0xd] - corners[0x1d];
	v[2] = corners[0xe] - corners[0x1e];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = corners[0] - corners[0x10];
	v[1] = corners[1] - corners[0x11];
	v[2] = corners[2] - corners[0x12];
	u[0] = v[0] + u[0];
	u[1] = v[1] + u[1];
	u[2] = v[2] + u[2];
	v[0] = corners[8] - corners[0x18];
	v[1] = corners[9] - corners[0x19];
	v[2] = corners[0xa] - corners[0x1a];
	t[0] = v[0] + u[0];
	t[1] = v[1] + u[1];
	t[2] = v[2] + u[2];
	basis[8] = t[0];
	basis[9] = t[1];
	basis[10] = t[2];
	d3_NormalizeVector(basis + 8);

	d3_MatrixToEulerAngles(basis, anglesOut);

	u[0] = flt_0_0;
	u[1] = flt_0_0;
	u[2] = flt_0_0;
	for (i = 0; i < 8; i++) {
		u[0] += corners[i * 4];
		u[1] += corners[i * 4 + 1];
		u[2] += corners[i * 4 + 2];
	}
	centerOut[0] = u[0] * 0.125f;
	centerOut[1] = u[1] * 0.125f;
	centerOut[2] = u[2] * 0.125f;
}

/* ADDRESS: GOLDDETL 0x00447620 */
/* ADDRESS: GOLDDE 0x00454700 */
void d3_CalculateTriangleNormal(float* a, float* b, float* c, float* n)
{
	float dx;
	float dy;
	float dz;
	float e[4];

	dx = b[0] - a[0];
	dy = b[1] - a[1];
	dz = b[2] - a[2];
	e[0] = c[0] - a[0];
	e[1] = c[1] - a[1];
	e[2] = c[2] - a[2];
	n[0] = dy * e[2] - dz * e[1];
	n[1] = dz * e[0] - dx * e[2];
	n[2] = dx * e[1] - dy * e[0];
	d3_NormalizeVector(n);
}
