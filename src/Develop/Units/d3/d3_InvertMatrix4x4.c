/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
/* clang-format on */

typedef struct {
	float m[4][4];
} INV_MATRIX;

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
