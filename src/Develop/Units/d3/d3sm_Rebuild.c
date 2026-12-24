#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_triangle_neighbors.h"

#include <math.h>

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define D3_MIN(a, b) ((b) < (a) ? (b) : (a))
#define D3_MAX(a, b) ((b) > (a) ? (b) : (a))

typedef struct {
	float mn[4];
	float mx[4];
} D3SM_BBOX;

typedef struct {
	char pad0[4];
	float y; /* +0x04 */
	char pad8[8];
	float u; /* +0x10 */
	float v; /* +0x14 */
	char pad18[0x41 - 0x18];
	unsigned char draw_flags; /* +0x41 */
	unsigned char depth;      /* +0x42 */
} D3SM_VERTEX;

typedef struct {
	D3SM_VERTEX* verts[3];
	char pad0c[0x24 - 0x0c];
	unsigned char flags; /* +0x24 */
} D3SM_FACE;

typedef struct {
	int key;
	D3SM_FACE* face;
} D3SM_ENTRY;

extern int g_fc2dc8;
extern int g_fc2dcc;
extern int g_fc2de0;

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
void d3_SetObjectEulerRotation(char* node, float x, float y, float z);
void d3_SetNodePosition(char* node, float* position);
void d3_SetObjectRotation(char* node, float* rotation);
void d3_UpdateAllObjectLods(void);
void d3_ExpandObjectBounds(void);
void d3_ProjectObjectToSupermap(void);
void d3_ResampleTerrainSupermap(unsigned char* terrain, int* map);
void d3_RadixSortRenderEntries(int count, int short_keys);
void d3_RelabelMatchingCells(int*, int, int);
void d3_RasterizeHeightTriangle(
	float* uvs,
	unsigned char* depths,
	int heights,
	int width,
	unsigned char flags,
	int cells,
	int steps
);

/* ADDRESS: GOLD 0x0045e610 */
/* ADDRESS: GOLDDE 0x0045e620 */
void d3sm_Rebuild(int* m, unsigned char* t)
{
	D3SM_BBOX box;
	float pts[8][4];
	float camera_position[4];
	float camera_rotation[3];
	float mn[4];
	float org[4];
	float uvs[6];
	unsigned char depths[3];
	float* f;
	int* cell;
	unsigned char* p;
	D3SM_FACE* face;
	D3SM_VERTEX* vert;
	int i;
	int j;
	int k;
	int minb;
	int maxb;
	int mini;
	int maxi;
	int steps;
	int range;
	float n0;
	float base_x;
	float side_x;
	float side_y;
	float side_z;
	float maxz;
	float dmin;
	float dmax;

	if (!m || m[8] <= 0) {
		return;
	}
	if (m[10] == 0) {
		return;
	}
	if (!d3_ActiveCamera) {
		return;
	}
	d3_SceneRenderLock++;
	camera_position[0] = *(float*) ((char*) d3_ActiveCamera + 0x4c);
	camera_position[1] = *(float*) ((char*) d3_ActiveCamera + 0x50);
	camera_position[2] = *(float*) ((char*) d3_ActiveCamera + 0x54);
	camera_rotation[0] = *(float*) ((char*) d3_ActiveCamera + 0x84);
	camera_rotation[1] = *(float*) ((char*) d3_ActiveCamera + 0x88);
	camera_rotation[2] = *(float*) ((char*) d3_ActiveCamera + 0x8c);
	d3_SetNodePositionXYZ((int) d3_ActiveCamera, 0, 0, 0);
	d3_SetObjectEulerRotation((char*) d3_ActiveCamera, 0.0f, 0.0f, 0.0f);
	d3_UpdateAllObjectLods();
	box.mn[0] = 1e10f;
	box.mn[1] = 1e10f;
	box.mn[2] = 1e10f;
	box.mx[0] = -1e10f;
	box.mx[1] = -1e10f;
	box.mx[2] = -1e10f;
	d3_VisitSceneObjects((int) d3_ActiveScene, 0, 0x40, d3_ExpandObjectBounds, &box);
	if (m[9]) {
		{
			int fill_size = m[8] * m[8] * 0x1c;
			char* fill_to = (char*) m[9];

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_to);
				int fill_len_ = (int) (fill_size);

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
				mov edi, fill_to     ; edi = destination
				mov ebx, fill_size   ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short FillTail1  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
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
				p = t + 0x13c + (i * 8 + j) * 100;
				if (maxb <= p[1]) {
					maxb = p[1];
				}
				if (minb >= p[0]) {
					minb = p[0];
				}
			}
		}
		range = maxb - minb;
		base_x = (float) minb * f[0x30] + f[0x24];
		org[1] = (float) minb * f[0x31] + f[0x25];
		org[2] = (float) minb * f[0x32] + f[0x26];
		pts[0][0] = base_x;
		pts[0][1] = org[1];
		pts[0][2] = org[2];
		n0 = *(int*) t;
		side_x = n0 * f[0x28];
		pts[1][0] = side_x + base_x;
		side_y = n0 * f[0x29];
		pts[1][1] = side_y + org[1];
		side_z = n0 * f[0x2a];
		pts[1][2] = side_z + org[2];
		pts[2][0] = n0 * f[0x2c] + base_x;
		pts[2][1] = n0 * f[0x2d] + org[1];
		pts[2][2] = n0 * f[0x2e] + org[2];
		pts[3][0] = side_x + pts[2][0];
		pts[3][1] = side_y + pts[2][1];
		pts[3][2] = side_z + pts[2][2];
		org[0] = range * f[0x30];
		org[1] = range * f[0x31];
		for (i = 0; i < 4; i++) {
			pts[4 + i][0] = pts[i][0] + org[0];
			pts[4 + i][1] = pts[i][1] + org[1];
			pts[4 + i][2] = pts[i][2] + range * f[0x32];
		}
		mn[0] = 1e10f;
		mn[1] = 1e10f;
		mn[2] = 1e10f;
		org[0] = -1e10f;
		org[1] = -1e10f;
		maxz = -1e10f;
		for (i = 0; i < 8; i++) {
			mn[0] = MIN(mn[0], pts[i][0]);
			mn[1] = MIN(mn[1], pts[i][1]);
			mn[2] = MIN(mn[2], pts[i][2]);
			org[0] = MAX(org[0], pts[i][0]);
			org[1] = MAX(org[1], pts[i][1]);
			maxz = MAX(maxz, pts[i][2]);
		}
		if (!(box.mn[1] < mn[1])) {
			box.mn[1] = mn[1];
		}
		if (!(box.mx[1] > org[1])) {
			box.mx[1] = org[1];
		}
		box.mn[0] = mn[0];
		box.mx[0] = org[0];
		box.mn[2] = mn[2];
		box.mx[2] = maxz;
	}
	base_x = box.mn[1] + 1.0f;
	*(float*) m = box.mn[0];
	*(float*) (m + 1) = base_x;
	*(float*) (m + 2) = box.mx[2];
	*(float*) (m + 4) = (box.mx[0] - box.mn[0]) / ((float) m[8] - 1.75f);
	*(float*) (m + 5) = (box.mx[1] - box.mn[1]) * 0.0039525693f;
	*(float*) (m + 6) = (box.mn[2] - box.mx[2]) / ((float) m[8] - 1.75f);
	steps = (int) (50.0f / *(float*) (m + 4) + 0.5f) / 4;
	if (steps < 1) {
		steps = 1;
	}
	else if (steps > 4) {
		steps = 4;
	}
	if (t) {
		d3_ResampleTerrainSupermap(t, m);
	}
	else {
		{
			int fill_size = m[8] * m[8];
			char* fill_to = (char*) m[10];

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_to);
				int fill_len_ = (int) (fill_size);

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
				mov edi, fill_to     ; edi = destination
				mov ebx, fill_size   ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short FillTail2  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail2:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
	}
	g_fc2dcc = 0;
	g_fc2dc8 = g_fc2de0;
	d3_VisitSceneObjects((int) d3_ActiveScene, 0, 0x40, d3_ProjectObjectToSupermap, m);
	d3_RadixSortRenderEntries(g_fc2dcc, 0);
	for (i = 0; i < g_fc2dcc; i++) {
		face = ((D3SM_ENTRY*) g_fc2de0)[i].face;
		if (face->flags & 0x40) {
			/* degenerate triangle: shift the extreme vertex and spread
			 * the plane offset over the two remaining vertices */
			dmin = 1.0e10f;
			dmax = -1.0e10f;
			for (k = 0; k < 3; k++) {
				float y = face->verts[k]->y;
				uvs[k * 2] = face->verts[k]->u;
				uvs[k * 2 + 1] = face->verts[k]->v;
				depths[k] = face->verts[k]->depth;
				if (y > dmax) {
					dmax = y;
					maxi = k;
				}
				if (y < dmin) {
					dmin = y;
					mini = k;
				}
			}
			d3_CalculateTriangleNormal((float*) face->verts[0], (float*) face->verts[1], (float*) face->verts[2], org);
			if (fabs(
					face->verts[d3_TriangleVertexNeighbors[mini].next]->y +
					face->verts[d3_TriangleVertexNeighbors[mini].previous]->y - dmin * 2.0f
				) <
				fabs(
					face->verts[d3_TriangleVertexNeighbors[maxi].next]->y +
					face->verts[d3_TriangleVertexNeighbors[maxi].previous]->y - dmax * 2.0f
				)) {
				mini = maxi;
			}
			uvs[mini * 2] -= org[0] * 0.875f;
			uvs[mini * 2 + 1] -= org[2] * 0.875f;
			uvs[((mini + 1) % 3) * 2] += org[0] * 0.875f;
			uvs[((mini + 1) % 3) * 2 + 1] += org[2] * 0.875f;
			uvs[((mini + 2) % 3) * 2] += org[0] * 0.875f;
			uvs[((mini + 2) % 3) * 2 + 1] += org[2] * 0.875f;
			for (k = 0; k < 3; k++) {
				uvs[k * 2] = D3_MAX(D3_MIN(uvs[k * 2], (float) (m[8] - 1)), 0.0f);
				uvs[k * 2 + 1] = D3_MAX(D3_MIN(uvs[k * 2 + 1], (float) (m[8] - 1)), 0.0f);
				depths[k] = face->verts[k]->depth;
			}
		}
		else {
			for (k = 0; k < 3; k++) {
				vert = face->verts[k];
				uvs[k * 2] = D3_MAX(D3_MIN(vert->u, (float) (m[8] - 1)), 0.0f);
				vert = face->verts[k];
				uvs[k * 2 + 1] = D3_MAX(D3_MIN(vert->v, (float) (m[8] - 1)), 0.0f);
				depths[k] = face->verts[k]->depth;
			}
		}
		d3_RasterizeHeightTriangle(uvs, depths, m[10], m[8], face->verts[0]->draw_flags, m[9], steps);
	}
	g_fc2dcc = 0;
	g_fc2dc8 = g_fc2de0;
	if (m[9]) {
		d3_RelabelMatchingCells(m, 0xb, 0xc);
		for (i = 0; i < m[8]; i++) {
			((int*) m[9])[i * 7] = 0xd;
			((int*) m[9])[((m[8] - 1) * m[8] + i) * 7] = 0xd;
			((int*) m[9])[(m[8] * i) * 7] = 0xd;
			((int*) m[9])[(m[8] * (i + 1) - 1) * 7] = 0xd;
		}
	}
	d3_SetNodePosition((char*) d3_ActiveCamera, camera_position);
	d3_SetObjectRotation((char*) d3_ActiveCamera, camera_rotation);
	d3_SceneRenderLock--;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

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
	int fn;
	int i;
	int j;
	int minb;
	int maxb;
	float n0;
	float mn[4];
	float org[4];
	float base_x;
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
		pts[1][0] = n0 * f[0x18] + base_x;
		pts[1][1] = n0 * f[0x19] + org[1];
		pts[1][2] = n0 * f[0x1a] + org[2];
		pts[2][0] = n0 * f[0x1c] + base_x;
		pts[2][1] = n0 * f[0x1d] + org[1];
		pts[2][2] = n0 * f[0x1e] + org[2];
		pts[3][0] = n0 * f[0x18] + pts[2][0];
		pts[3][1] = n0 * f[0x19] + pts[2][1];
		pts[3][2] = n0 * f[0x1a] + pts[2][2];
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
			mn[0] = MIN(mn[0], pts[i][0]);
			mn[1] = MIN(mn[1], pts[i][1]);
			mn[2] = MIN(mn[2], pts[i][2]);
			org[0] = MAX(org[0], pts[i][0]);
			org[1] = MAX(org[1], pts[i][1]);
			maxz = MAX(maxz, pts[i][2]);
		}
		if (!(box.mn[1] < mn[1])) {
			box.mn[1] = mn[1];
		}
		if (!(box.mx[1] > org[1])) {
			box.mx[1] = org[1];
		}
		box.mn[0] = mn[0];
		box.mx[0] = org[0];
		box.mn[2] = mn[2];
		box.mx[2] = maxz;
	}
	base_x = box.mn[1] + 1.0f;
	*(float*) m = box.mn[0];
	*(float*) (m + 1) = base_x;
	*(float*) (m + 2) = box.mx[2];
	*(float*) (m + 4) = (box.mx[0] - box.mn[0]) / ((float) m[8] - 1.75f);
	*(float*) (m + 5) = (box.mx[1] - box.mn[1]) * 0.0039525693f;
	*(float*) (m + 6) = (box.mn[2] - box.mx[2]) / ((float) m[8] - 1.75f);
	if (t) {
		d3sm_BuildFromTerrain((int*) t, m);
	}
	else {
		fn = m[8] * m[8];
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
#endif
