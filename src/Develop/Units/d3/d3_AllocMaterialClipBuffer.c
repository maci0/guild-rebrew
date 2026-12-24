#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

typedef struct D3_CLIP_PLANE {
	float x;
	float y;
	float z;
	float distance;
} D3_CLIP_PLANE;

/* SIZE 0x68 */
typedef struct D3_CLIP_PLANE_SET {
	unsigned int count;
	unsigned char owned;
	char pad05[3];
	D3_CLIP_PLANE planes[6];
} D3_CLIP_PLANE_SET;

/* SIZE 0x28 */
typedef struct D3_CLIP_FACE {
	float* vertices[3];
	char pad0c[8];
	char* material;
	char pad18[0x0c];
	unsigned char flags;
	char pad25[3];
} D3_CLIP_FACE;

extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern float d3_ZeroVec4[4];

void d3_CalculateTriangleNormal(float* a, float* b, float* c, float* n);

typedef struct D3_OUTLINE_VEC {
	float x;
	float y;
	float z;
	float w;
} D3_OUTLINE_VEC;

/* ADDRESS: GOLD 0x00454770 */
/* ADDRESS: GOLDDE 0x00454780 */
unsigned char d3_CollectHullEdges(unsigned int count, unsigned char* flags, float** points, int* out_count, float** out)
{
	unsigned int i, j, k;
	float normal[4];

	*out_count = 0;
	i = 0;
	if (i < count) {
		do {
			j = 0;
			do {
				if (i != j && flags[i * count + j] == 0) {
					d3_CalculateTriangleNormal(d3_ZeroVec4, points[i], points[j], normal);
					k = 0;
					do {
						if (k != i && k != j &&
							normal[1] * points[k][1] + normal[2] * points[k][2] + normal[0] * points[k][0] < -0.01) {
							break;
						}
						++k;
					} while (k < count);
					if (k == count) {
						out[*out_count] = points[i];
						out[++*out_count] = points[j];
						++*out_count;
						flags[j * count + i] = 1;
						flags[i * count + j] = 1;
					}
				}
				++j;
			} while (j < count);
			++i;
		} while (i < count);
	}
	return 1;
}

/* Builds the outline of a point set as start/end pairs, joining collinear hull edges.
 * The caller frees *out_points. Returns 0 for fewer than three points. */
/* ADDRESS: GOLD 0x00454880 */
/* ADDRESS: GOLDDE 0x00454890 */
unsigned char d3_CreateOutline(float** points, unsigned int count, unsigned int* out_count, float*** out_points)
{
	unsigned int edge_count;
	float** edges;
	float** outline;
	unsigned char* tried;
	unsigned char* used;
	float* start;
	float* end;
	float* a;
	float* b;
	unsigned int outline_count;
	unsigned int first;
	unsigned int last;
	unsigned int i;
	unsigned int k;
	D3_OUTLINE_VEC direction;
	D3_OUTLINE_VEC v;
	D3_OUTLINE_VEC reversed;

	if (count < 3) {
		return 0;
	}
	edges = m_alloc(count * 8 * sizeof(float*), "d3_mir:CreateOutlineMaxOut");
	tried = m_alloc((count + 8) * count, "d3_mir:track_connections");
	d3_CollectHullEdges(count, tried, points, &edge_count, edges);
	outline = m_alloc(edge_count * sizeof(float*), "d3_mir:CreateOutlineOutput");
	outline_count = 0;
	if (edge_count > 0) {
		used = tried + edge_count;
		{
			int fill_size = edge_count * 2;

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (tried);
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
				mov edi, tried       ; edi = destination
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
		used[0] = 1;
		tried[0] = 1;
		start = edges[0];
		end = edges[1];
		last = 0;
		first = 0;
		direction.x = end[0] - start[0];
		direction.y = end[1] - start[1];
		direction.z = end[2] - start[2];
		d3_NormalizeVector(&direction.x);
		do {
			for (i = 0; i < edge_count; i += 2) {
				if (tried[i] == 0 && edges[i] == end) {
					a = edges[i];
					b = edges[i + 1];
					v.x = a[0] - b[0];
					v.y = a[1] - b[1];
					v.z = a[2] - b[2];
					d3_NormalizeVector(&v.x);
					reversed.x = -v.x;
					reversed.y = -v.y;
					reversed.z = -v.z;
					if (CompareVector3WithinTolerance(&direction.x, &v.x, 0.001f) ||
						CompareVector3WithinTolerance(&direction.x, &reversed.x, 0.001f)) {
						tried[i] = 1;
						used[last] = 1;
						last = i;
						end = edges[i + 1];
						break;
					}
				}
				if (tried[i] == 0 && edges[i + 1] == start) {
					a = edges[i + 1];
					b = edges[i];
					v.x = a[0] - b[0];
					v.y = a[1] - b[1];
					v.z = a[2] - b[2];
					d3_NormalizeVector(&v.x);
					reversed.x = -v.x;
					reversed.y = -v.y;
					reversed.z = -v.z;
					if (CompareVector3WithinTolerance(&direction.x, &v.x, 0.001f) ||
						CompareVector3WithinTolerance(&direction.x, &reversed.x, 0.001f)) {
						tried[i] = 1;
						used[first] = 1;
						first = i;
						start = edges[i];
						break;
					}
				}
			}
			if (i < edge_count) {
				continue;
			}
			for (k = 0; k < outline_count; k += 2) {
				if ((outline[k] == start && outline[k + 1] == end) || (outline[k + 1] == start && outline[k] == end)) {
					break;
				}
			}
			if (k >= outline_count) {
				outline[outline_count++] = start;
				outline[outline_count++] = end;
			}
			start = 0;
			for (k = 0; k < edge_count; k += 2) {
				if (used[k] == 0) {
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (tried);
						int fill_len_ = (int) (edge_count);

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
						mov edi, tried       ; edi = destination
						mov ebx, edge_count  ; ebx = byte count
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
					first = k;
					last = k;
					used[k] = 1;
					tried[k] = 1;
					end = edges[k + 1];
					start = edges[k];
					direction.x = end[0] - start[0];
					direction.y = end[1] - start[1];
					direction.z = end[2] - start[2];
					d3_NormalizeVector(&direction.x);
					break;
				}
			}
		} while (start != 0);
	}
	m_FreeTracked(tried);
	m_FreeTracked(edges);
	*out_count = outline_count;
	*out_points = outline;
	return 1;
}

/* Builds the clip planes through the outline of the visible mirror faces that use
 * material, followed by the view frustum planes those faces cross. The caller frees
 * the set. Returns 0 when no usable outline remains. */
/* ADDRESS: GOLD 0x00454bd0 */
/* ADDRESS: GOLDDE 0x00454be0 */
void* d3_AllocMaterialClipBuffer(char* object, char* material)
{
	char* mesh;
	D3_CLIP_FACE* face;
	D3_CLIP_FACE** faces;
	float** points;
	float** outline;
	D3_CLIP_PLANE_SET* frustum;
	D3_CLIP_PLANE_SET* set;
	unsigned int face_count;
	unsigned int visible_count;
	unsigned int point_count;
	unsigned int unique_count;
	unsigned int outline_count;
	unsigned int i;
	unsigned int k;
	unsigned char clip_mask;
	unsigned char a;
	unsigned char b;
	unsigned char c;

	if (object == 0) {
		return 0;
	}
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0 || material == 0) {
		return 0;
	}
	face_count = *(unsigned int*) (mesh + 0xc);
	face = *(D3_CLIP_FACE**) (mesh + 4);
	visible_count = 0;
	for (i = 0; i < face_count; i++, face++) {
		if (face->material == material) {
			visible_count++;
		}
	}
	if (visible_count == 0) {
		return 0;
	}
	faces = m_alloc(visible_count * sizeof(*faces), "d3_mir:CrClippingPolys");
	visible_count = 0;
	face = *(D3_CLIP_FACE**) (mesh + 4);
	for (i = 0; i < face_count; i++, face++) {
		if (face->material == material && (face->flags & 0x80)) {
			faces[visible_count++] = face;
		}
	}
	points = m_alloc(visible_count * 6 * sizeof(*points), "d3_mir:CrClippingPoints");
	outline = points + visible_count * 3;
	point_count = 0;
	clip_mask = 0;
	for (i = 0; i < visible_count; i++) {
		c = *((unsigned char*) faces[i]->vertices[2] + 0x4c);
		b = *((unsigned char*) faces[i]->vertices[1] + 0x4c);
		a = *((unsigned char*) faces[i]->vertices[0] + 0x4c);
		if (!(a & b & c & 0x3f)) {
			clip_mask |= (a | b | c) & 0x3f;
			for (k = 0; k < 3; k++) {
				points[point_count++] = faces[i]->vertices[k];
			}
		}
	}
	m_FreeTracked(faces);
	unique_count = 0;
	for (i = 0; i < point_count; i++) {
		float* point = points[i];

		for (k = 0; k < point_count; k++) {
			if (outline[k] == 0 || outline[k] == point || CompareVector3WithinTolerance(outline[k], point, 0.001f)) {
				break;
			}
		}
		if (k < point_count && outline[k] == 0) {
			outline[k] = point;
			unique_count++;
		}
	}
	if (unique_count < 3) {
		m_FreeTracked(points);
		return 0;
	}
	if (!d3_CreateOutline(outline, unique_count, &outline_count, &outline)) {
		m_FreeTracked(points);
		return 0;
	}
	if (outline_count < 6) {
		m_FreeTracked(outline);
		m_FreeTracked(points);
		return 0;
	}
	m_FreeTracked(points);
	outline_count >>= 1;
	frustum = &d3_FrustumPlaneSets[clip_mask & 0x3f];
	set = m_alloc((frustum->count + outline_count) * sizeof(D3_CLIP_PLANE) + 8, "d3_mir:CrClippingPlanesFinal");
	set->count = frustum->count + outline_count;
	set->owned = 1;
	for (i = 0; i < outline_count; i++) {
		d3_CalculateTriangleNormal(d3_ZeroVec4, outline[i * 2], outline[i * 2 + 1], &set->planes[i].x);
		set->planes[i].distance =
			(set->planes[i].x * outline[i * 2][0] +
			 (set->planes[i].y * outline[i * 2][1] + set->planes[i].z * outline[i * 2][2]));
		set->planes[i].distance = -set->planes[i].distance;
	}
	m_FreeTracked(outline);
	{
		int copy_size = frustum->count * sizeof(D3_CLIP_PLANE);
		D3_CLIP_PLANE* copy_from = frustum->planes;
		D3_CLIP_PLANE* copy_to = &set->planes[outline_count];

#ifdef NOASM
		{
			char* copy_dst_ = (char*) (copy_to);
			const char* copy_src_ = (const char*) (copy_from);
			int copy_len_ = (int) (copy_size);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
		 * 4-byte destination boundary, then dwords, then the tail. Inputs:
		 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
		 * esi and edi; the compiler saves the ebx, esi and edi it sees
		 * used. Asm because the original likely used an inline asm copy
		 * macro, and no MSVC 6 memcpy spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, copy_to     ; edi = destination
			mov esi, copy_from   ; esi = source
			mov ebx, copy_size   ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short CopyTail1  ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		CopyTail1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	return set;
}
