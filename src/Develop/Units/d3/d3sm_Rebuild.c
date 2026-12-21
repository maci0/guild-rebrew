#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

typedef struct {
	float mn[4];
	float mx[4];
} D3SM_BBOX;

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
void d3sm_AccumulateObjectBounds(void);
void d3sm_DrawMeshTriangles(void);
void d3_RelabelMatchingCells(int*, int, int);

/* ADDRESS: GOLDTL 0x0045b290 */
/* ADDRESS: GOLDDETL 0x00450350 */
void d3sm_Rebuild(int* m, unsigned char* t)
{
	D3SM_BBOX box;
	float pts[8][4];
	float* f;
	int* cells;
	int* cell;
	unsigned char* bytes;
	unsigned char* p;
	int n;
	int fn;
	int i;
	int j;
	int minb;
	int maxb;
	float n0;
	float mn[4];
	float org[4];
	float base_x;
	float side_x;
	float side_y;
	float side_z;
	int range;
	float maxz;

	if (!m || m[8] <= 0) {
		return;
	}
	if (m[10] == 0) {
		return;
	}
	if (!d3_ActiveCamera) {
		return;
	}
	box.mn[0] = 1e10f;
	box.mn[1] = 1e10f;
	box.mn[2] = 1e10f;
	box.mx[0] = -1e10f;
	box.mx[1] = -1e10f;
	box.mx[2] = -1e10f;
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3sm_AccumulateObjectBounds, &box);
	if (m[9]) {
		fn = m[8] * m[8] * 0x1c;
		cells = (int*) m[9];
		/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (cells);
			int fill_len_ = (int) (fn);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, cells       ; edi = destination
			mov ebx, fn          ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		cell = (int*) m[9];
		for (i = 0; i < m[8] * m[8]; i++, cell += 7) {
			*cell = 1;
		}
	}
	if (t) {
		f = (float*) t;
		maxb = 0;
		minb = 0xff;
		for (i = 0; i < 8; i++) {
			for (j = 0; j < 8; j++) {
				p = t + 0x28c + (i * 8 + j) * 500;
				if (maxb <= p[1]) {
					maxb = p[1];
				}
				if (minb >= p[0]) {
					minb = p[0];
				}
			}
		}
		range = maxb - minb;
		base_x = (float) minb * f[0x20] + f[0x14];
		org[1] = (float) minb * f[0x21] + f[0x15];
		org[2] = (float) minb * f[0x22] + f[0x16];
		pts[0][0] = base_x;
		pts[0][1] = org[1];
		pts[0][2] = org[2];
		n0 = *(int*) t;
		side_x = n0 * f[0x18];
		pts[1][0] = side_x + base_x;
		side_y = n0 * f[0x19];
		pts[1][1] = side_y + org[1];
		side_z = n0 * f[0x1a];
		pts[1][2] = side_z + org[2];
		pts[2][0] = n0 * f[0x1c] + base_x;
		pts[2][1] = n0 * f[0x1d] + org[1];
		pts[2][2] = n0 * f[0x1e] + org[2];
		pts[3][0] = side_x + pts[2][0];
		pts[3][1] = side_y + pts[2][1];
		pts[3][2] = side_z + pts[2][2];
		org[0] = range * f[0x20];
		org[1] = range * f[0x21];
		for (i = 0; i < 4; i++) {
			pts[4 + i][0] = pts[i][0] + org[0];
			pts[4 + i][1] = pts[i][1] + org[1];
			pts[4 + i][2] = pts[i][2] + range * f[0x22];
		}
		mn[0] = 1e10f;
		mn[1] = 1e10f;
		mn[2] = 1e10f;
		org[0] = -1e10f;
		org[1] = -1e10f;
		maxz = -1e10f;
		for (i = 0; i < 8; i++) {
			if (!(pts[i][0] > mn[0])) {
				mn[0] = pts[i][0];
			}
			if (!(pts[i][1] > mn[1])) {
				mn[1] = pts[i][1];
			}
			if (!(pts[i][2] > mn[2])) {
				mn[2] = pts[i][2];
			}
			if (!(pts[i][0] < org[0])) {
				org[0] = pts[i][0];
			}
			if (!(pts[i][1] < org[1])) {
				org[1] = pts[i][1];
			}
			if (!(pts[i][2] < maxz)) {
				maxz = pts[i][2];
			}
		}
		if (!(box.mn[1] < mn[1])) {
			box.mn[1] = mn[1];
		}
		if (!(box.mx[1] > org[1])) {
			box.mx[1] = org[1];
		}
		box.mn[2] = mn[2];
		box.mn[0] = mn[0];
		box.mx[0] = org[0];
		box.mx[2] = maxz;
	}
	n = m[8];
	m[2] = *(int*) &box.mx[2];
	*(float*) (m + 1) = box.mn[1] + 1.0f;
	*(float*) m = box.mn[0];
	*(float*) (m + 4) = (box.mx[0] - box.mn[0]) / ((float) n - 1.75f);
	*(float*) (m + 5) = (box.mx[1] - box.mn[1]) * 0.0039525693f;
	*(float*) (m + 6) = (box.mn[2] - box.mx[2]) / ((float) n - 1.75f);
	if (t) {
		d3sm_BuildFromTerrain((int*) t, m);
	}
	else {
		fn = n * n;
		bytes = (unsigned char*) m[10];
		/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (bytes);
			int fill_len_ = (int) (fn);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, bytes       ; edi = destination
			mov ebx, fn          ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3sm_DrawMeshTriangles, m);
	if (m[9]) {
		d3_RelabelMatchingCells(m, 0xb, 0xc);
		for (i = 0; i < m[8]; i++) {
			((int*) m[9])[i * 7] = 0xd;
			((int*) m[9])[((m[8] - 1) * m[8] + i) * 7] = 0xd;
			((int*) m[9])[(m[8] * i) * 7] = 0xd;
			((int*) m[9])[(m[8] * (i + 1) - 1) * 7] = 0xd;
		}
	}
}
