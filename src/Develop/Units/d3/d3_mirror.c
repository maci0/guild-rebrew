#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Units/d3/d3_storage.h"

#include <stdlib.h>
#include <string.h>

typedef struct D3_CLIP_PLANE {
	float x;
	float y;
	float z;
	float distance;
} D3_CLIP_PLANE;
typedef struct D3_CLIP_PLANE_SET {
	unsigned int count;
	unsigned char owned;
	char pad05[3];
	D3_CLIP_PLANE planes[6];
} D3_CLIP_PLANE_SET;
typedef struct D3_CLIP_FACE {
	float* vertices[3];
	char pad0c[8];
	char* material;
	char pad18[0x0c];
	unsigned char flags;
	char pad25[3];
} D3_CLIP_FACE;
typedef struct D3_OUTLINE_VEC {
	float x;
	float y;
	float z;
	float w;
} D3_OUTLINE_VEC;
typedef struct D3_MIRROR_PLANE {
	float x;
	float y;
	float z;
	float distance;
} D3_MIRROR_PLANE;
typedef struct D3_BOX_VERTEX {
	float x;
	float y;
	float z;
	char pad0c[0x44];
} D3_BOX_VERTEX;
typedef struct D3_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_VEC4;
typedef struct {
	float x;
	float y;
	float z;
	float w;
	float screen_x;
	float screen_y;
	float screen_z;
	float rhw;
	char pad20[0x20];
	int color;
	char pad44[0x0c];
} D3_MIRROR_VERTEX;
typedef struct {
	D3_MIRROR_VERTEX* vertices[3];
	int material;
	int* indices;
	SCENE_RESOURCE* resource;
	char pad18[0x0e];
	unsigned char flags;
	char pad27;
} D3_MIRROR_FACE;
typedef struct {
	char pad000[0x48];
	char bounds[0x918];
	D3_MIRROR_VERTEX* mirror_vertices;
	D3_MIRROR_FACE* mirror_faces;
	char* mirror_mesh;
	char pad96c;
	unsigned char flags;
} D3_MIRROR_INSTANCE;
typedef struct {
	unsigned char : 6;
	unsigned char visible : 1;
} D3_MIRROR_FLAGS;
typedef struct Vec3 {
	float x, y, z;
} Vec3;
typedef struct ClipFlags {
	unsigned char active : 1;
	unsigned char update : 1;
} ClipFlags;
typedef struct ObjectFlags {
	unsigned char unused : 3;
	unsigned char update : 1;
} ObjectFlags;
typedef struct Model {
	char pad[0x1e0];
	unsigned int material_count;
} Model;
typedef struct Mesh {
	char pad0[4];
	char* faces;
	char pad8[4];
	int face_count;
	Model* model;
	char** materials;
} Mesh;
typedef struct Object {
	char pad0[0x1cc];
	Mesh* mesh;
	char pad1d0[0x40];
	ObjectFlags flags;
} Object;
typedef struct ClipContext {
	Object* object;
	Mesh* mesh;
	void* buffer;
	char* material;
	char* face;
	void (*prepare)(void);
	Vec3 normal;
	float distance;
	ClipFlags flags;
} ClipContext;

extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
float d3_ReflectionPlaneNormalX;
float d3_ReflectionPlaneNormalZ;
float d3_ReflectionPlaneNormalY;
float d3_ReflectionPlaneOffset;
extern int* d3_PolyListWritePtr;
extern int d3_PolyListCount;
extern void* d3_MirrorObject;

unsigned char d3_ObjectMirrorVisible(char* object, char* context);

void d3r_CamNormal(Object*, char*, Vec3*, Vec3*);
void* CreateClippingPlanes4Texture(char* object, char* material);
void mirror_func(float* points, int count);

/* ADDRESS: GOLD 0x00454770 */
/* ADDRESS: GOLDDE 0x00454780 */
unsigned char CalcConvexHullGiftWrap(
	unsigned int count,
	unsigned char* flags,
	float** points,
	int* out_count,
	float** out
)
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
					vNormal(d3_ZeroVec4, points[i], points[j], normal);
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
unsigned char CreateOutlineFromPoints(float** points, unsigned int count, unsigned int* out_count, float*** out_points)
{
	unsigned int edge_count;
	float** edges;
	float** outline;
	unsigned char* tried;
	unsigned char* used;
	float* start;
	float* end;
	float* candidate_start;
	float* candidate_end;
	unsigned int outline_count;
	unsigned int first;
	unsigned int last;
	unsigned int i;
	unsigned int k;
	D3_OUTLINE_VEC direction;
	D3_OUTLINE_VEC candidate_direction;
	D3_OUTLINE_VEC reversed;

	if (count < 3) {
		return 0;
	}
	edges = m_alloc(count * 8 * sizeof(float*), "d3_mir:CreateOutlineMaxOut");
	tried = m_alloc((count + 8) * count, "d3_mir:track_connections");
	CalcConvexHullGiftWrap(count, tried, points, &edge_count, edges);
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
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to candidate_start 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, tried       ; edi = destination
				mov ebx, fill_size   ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short FillTail1  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at candidate_start time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at candidate_start time
			FillTail1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at candidate_start time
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
		vNormalize(&direction.x);
		do {
			for (i = 0; i < edge_count; i += 2) {
				if (tried[i] == 0 && edges[i] == end) {
					candidate_start = edges[i];
					candidate_end = edges[i + 1];
					candidate_direction.x = candidate_start[0] - candidate_end[0];
					candidate_direction.y = candidate_start[1] - candidate_end[1];
					candidate_direction.z = candidate_start[2] - candidate_end[2];
					vNormalize(&candidate_direction.x);
					reversed.x = -candidate_direction.x;
					reversed.y = -candidate_direction.y;
					reversed.z = -candidate_direction.z;
					if (vCmp(&direction.x, &candidate_direction.x, 0.001f) || vCmp(&direction.x, &reversed.x, 0.001f)) {
						tried[i] = 1;
						used[last] = 1;
						last = i;
						end = edges[i + 1];
						break;
					}
				}
				if (tried[i] == 0 && edges[i + 1] == start) {
					candidate_start = edges[i + 1];
					candidate_end = edges[i];
					candidate_direction.x = candidate_start[0] - candidate_end[0];
					candidate_direction.y = candidate_start[1] - candidate_end[1];
					candidate_direction.z = candidate_start[2] - candidate_end[2];
					vNormalize(&candidate_direction.x);
					reversed.x = -candidate_direction.x;
					reversed.y = -candidate_direction.y;
					reversed.z = -candidate_direction.z;
					if (vCmp(&direction.x, &candidate_direction.x, 0.001f) || vCmp(&direction.x, &reversed.x, 0.001f)) {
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
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to candidate_start 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, tried       ; edi = destination
						mov ebx, edge_count  ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short FillTail2  ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at candidate_start time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at candidate_start time
					FillTail2:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at candidate_start time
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
					vNormalize(&direction.x);
					break;
				}
			}
		} while (start != 0);
	}
	m_free_debug(tried);
	m_free_debug(edges);
	*out_count = outline_count;
	*out_points = outline;
	return 1;
}

/* Builds the clip planes through the outline of the visible mirror faces that use
 * material, followed by the view frustum planes those faces cross. The caller frees
 * the set. Returns 0 when no usable outline remains. */
/* ADDRESS: GOLD 0x00454bd0 */
/* ADDRESS: GOLDDE 0x00454be0 */
void* CreateClippingPlanes4Texture(char* object, char* material)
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
	m_free_debug(faces);
	unique_count = 0;
	for (i = 0; i < point_count; i++) {
		float* point = points[i];

		for (k = 0; k < point_count; k++) {
			if (outline[k] == 0 || outline[k] == point || vCmp(outline[k], point, 0.001f)) {
				break;
			}
		}
		if (k < point_count && outline[k] == 0) {
			outline[k] = point;
			unique_count++;
		}
	}
	if (unique_count < 3) {
		m_free_debug(points);
		return 0;
	}
	if (!CreateOutlineFromPoints(outline, unique_count, &outline_count, &outline)) {
		m_free_debug(points);
		return 0;
	}
	if (outline_count < 6) {
		m_free_debug(outline);
		m_free_debug(points);
		return 0;
	}
	m_free_debug(points);
	outline_count >>= 1;
	frustum = &d3_FrustumPlaneSets[clip_mask & 0x3f];
	set = m_alloc((frustum->count + outline_count) * sizeof(D3_CLIP_PLANE) + 8, "d3_mir:CrClippingPlanesFinal");
	set->count = frustum->count + outline_count;
	set->owned = 1;
	for (i = 0; i < outline_count; i++) {
		vNormal(d3_ZeroVec4, outline[i * 2], outline[i * 2 + 1], &set->planes[i].x);
		set->planes[i].distance =
			(set->planes[i].x * outline[i * 2][0] +
			 (set->planes[i].y * outline[i * 2][1] + set->planes[i].z * outline[i * 2][2]));
		set->planes[i].distance = -set->planes[i].distance;
	}
	m_free_debug(outline);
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
		/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
		 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves
		 * the ebx, esi and edi it sees used. Asm because the original likely used an inline asm
		 * copy macro, and no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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

/* Reflects each vertex and projects it into screen space. */
/* ADDRESS: GOLD 0x00454eb0 */
/* ADDRESS: GOLDDE 0x00454ec0 */
void mirror_func(float* points, int count)
{
	float reflectionDistance;
	float inverseDepth;

	if (count <= 0) {
		return;
	}

	do {
		reflectionDistance = (d3_ReflectionPlaneNormalY * points[1] + d3_ReflectionPlaneNormalZ * points[2] +
							  d3_ReflectionPlaneNormalX * points[0] - d3_ReflectionPlaneOffset) *
							 -2.0f;
		points[0] = d3_ReflectionPlaneNormalX * reflectionDistance + points[0];
		points[1] = d3_ReflectionPlaneNormalY * reflectionDistance + points[1];
		points[2] = d3_ReflectionPlaneNormalZ * reflectionDistance + points[2];
		points[7] = reflectionDistance;
		inverseDepth = 1.0f / points[2];
		points[4] =
			d3_FrameDepthBuffers.d3_ProjectionDist * points[0] * inverseDepth + d3_SceneCtxData.d3_ViewportCenterX;
		points[5] = d3_ScanHeadStorage.d3_ProjectionScaleY * points[1] * inverseDepth + d3_ViewportCenterY;
		points += 20;
		count--;
	} while (count != 0);
}

/* Reflects the object's bounding box in the mirror plane of context and tests it
 * against the mirror's clip planes. A visible box widens the frame depth range. */
/* ADDRESS: GOLD 0x00454f60 */
/* ADDRESS: GOLDDE 0x00454f70 */
unsigned char d3_ObjectMirrorVisible(char* object, char* context)
{
	char* mesh;
	char* model;
	D3_CLIP_PLANE_SET* clip;
	D3_BOX_VERTEX* box;
	D3_MIRROR_PLANE* plane;
	float offset = 0.0f;
	unsigned int i;
	unsigned int k;
	D3_VEC4 corners[8];

	if (object == 0) {
		return 0;
	}
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0) {
		return 0;
	}
	model = *(char**) (mesh + 0x10);
	if (model == 0 || context == 0) {
		return 0;
	}
	clip = *(D3_CLIP_PLANE_SET**) (context + 8);
	if (clip == 0) {
		return 0;
	}
	if (object[0x210] & 0x10) {
		box =
			(*(D3_BOX_VERTEX *
			   (**) (char*, char*, char*) )(model + 0x1f4))(object, mesh, *(char**) (object + 0x1ec) + 0x48);
	}
	else {
		box = *(D3_BOX_VERTEX**) mesh + *(int*) (mesh + 8);
	}
	plane = (D3_MIRROR_PLANE*) (context + 0x18);
	for (i = 0; i < 8; i++, box++) {
		offset = (plane->x * box->x + (plane->y * box->y + (box->z) * plane->z) - plane->distance) * -2.0f;
		corners[i].x = offset * plane->x + box->x;
		corners[i].y = offset * plane->y + box->y;
		corners[i].z = offset * plane->z + box->z;
	}
	for (i = 0; i < clip->count; i++) {
		for (k = 0; k < 8; k++) {
			if ((clip->planes[i].x * corners[k].x) + (clip->planes[i].y * corners[k].y) +
					((corners[k].z) * clip->planes[i].z) >=
				clip->planes[i].distance) {
				break;
			}
		}
		if (k >= 8) {
			return 0;
		}
	}
	for (i = 0; i < 8; i++) {
		d3_FrameDepthBuffers.d3_FrameMinDepth = min(d3_FrameDepthBuffers.d3_FrameMinDepth, corners[i].z);
		d3_FrameDepthBuffers.d3_FrameMaxDepth = max(d3_FrameDepthBuffers.d3_FrameMaxDepth, corners[i].z);
	}
	return 1;
}

/* Draws one object reflected in the plane described by context. */
/* ADDRESS: GOLD 0x004550d0 */
/* ADDRESS: GOLDDE 0x004550e0 */
char HandleMirror(char* object, char* context)
{
	char* mesh;
	D3_MIRROR_FACE* face;
	SCENE_RESOURCE* mirror_resource;
	SCENE_RESOURCE* resource;
	D3_MIRROR_VERTEX* a;
	D3_MIRROR_VERTEX* b;
	D3_MIRROR_VERTEX* c;
	unsigned char refresh;
	int count;
	int i;
	int k;

	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0 || object == (char*) D3_FRAME_VERTEX_COUNT) {
		return 1;
	}
	((D3_MIRROR_FLAGS*) (object + 0x211))->visible = d3_ObjectMirrorVisible(object, context);
	if (((D3_MIRROR_FLAGS*) (object + 0x211))->visible) {
		refresh = (context[0x28] & 2) || (object[0x210] & 8);
		if (mesh != (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_mesh) {
			if ((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_mesh != 0) {
				m_free_debug((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices);
				(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices = 0;
				m_free_debug((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces);
				(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces = 0;
			}
			(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_mesh = mesh;
			(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices =
				m_alloc(*(int*) (mesh + 8) * 0x50, "d3_mir:MirroredPoints");
			(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces =
				m_alloc(*(int*) (mesh + 0xc) * 0x28, "d3_mir:MirroredPolys");
			{
				int byte_count = *(int*) (mesh + 0xc) * 0x28;
				char* src = *(char**) (mesh + 4);
				char* dst = (char*) (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces;

#ifdef NOASM
				{
					char* copy_dst_ = (char*) (dst);
					const char* copy_src_ = (const char*) (src);
					int copy_len_ = (int) (byte_count);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the
				 * compiler saves the ebx, esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, byte_count  ; ebx = byte count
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
			face = (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces;
			for (i = 0; i < *(int*) (mesh + 0xc); i++, face++) {
				for (k = 0; k < 3; k++) {
					face->vertices[k] =
						(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices + face->indices[6 + k];
				}
			}
			refresh = 1;
		}
		if ((object[0x210] & 0x10) || ((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->flags & 0x40)) {
			(*(void (**)(char*, char*, char*))(*(char**) (mesh + 0x10) + 0x1f0))(
				object,
				mesh,
				(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->bounds
			);
			object[0x210] &= 0xef;
			refresh = 1;
		}
		if (refresh) {
			{
				int byte_count = *(int*) (mesh + 8) * 0x50;
				char* src = *(char**) mesh;
				char* dst = (char*) (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices;

#ifdef NOASM
				{
					char* copy_dst_ = (char*) (dst);
					const char* copy_src_ = (const char*) (src);
					int copy_len_ = (int) (byte_count);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the
				 * compiler saves the ebx, esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, byte_count  ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short CopyTail2  ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				CopyTail2:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
			}
			(*(void (**)(char*, int, int))(context + 0x14))(
				(char*) (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices,
				*(int*) (mesh + 8),
				0
			);
		}
		else {
			int left = *(int*) (mesh + 8);
			D3_MIRROR_VERTEX* from = *(D3_MIRROR_VERTEX**) mesh;
			D3_MIRROR_VERTEX* to = (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices;

			for (; left > 0; left--, from++, to++) {
				to->color = from->color;
				d3_FrameDepthBuffers.d3_FrameMaxDepth = max(d3_FrameDepthBuffers.d3_FrameMaxDepth, to->z);
			}
		}
		count = (*(int*) ((char*) d3_SceneCtxData.d3_InitConfig + 0x18)) - d3_PolyListCount;
		if (*(int*) (mesh + 0xc) < count) {
			count = *(int*) (mesh + 0xc);
		}
		mirror_resource = *(SCENE_RESOURCE**) (context + 0xc);
		face = (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces;
		for (; count > 0; count--, face++) {
			a = face->vertices[0];
			b = face->vertices[1];
			c = face->vertices[2];
			resource = face->resource;
			if (resource == mirror_resource) {
				continue;
			}
			if (!(a->rhw < 0.0000001f) && !(b->rhw < 0.0000001f) && !(c->rhw < 0.0000001f)) {
				continue;
			}
			if (!(face->flags & 4) && !((a->screen_x - b->screen_x) * (a->screen_y - face->vertices[2]->screen_y) <
										(a->screen_y - face->vertices[1]->screen_y) * (a->screen_x - c->screen_x))) {
				continue;
			}
			d3_PolyListWritePtr[1] = (int) face;
			if (resource) {
				*d3_PolyListWritePtr = resource - d3_TextureBank + 1;
				*(unsigned int*) &resource->pad54[0] = d3_CurrentTick;
			}
			else {
				*d3_PolyListWritePtr = 0;
			}
			face->material = *(int*) (context + 8);
			d3_PolyListWritePtr += 2;
			d3_PolyListCount++;
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x004554a0 */
/* ADDRESS: GOLDDE 0x004554b0 */
Object* d3_PrepareMirrorData(Object* object, ClipContext* context)
{
	Mesh* mesh;
	Model* model;
	char *material, *face;
	char** materials;
	unsigned int material_count, material_index;
	int face_count, i;
	unsigned char mask;
	Vec3 *normal, *point;
	char *selected_face, *camera, *selected_material;
	Object* owner;
	Vec3* direction;
	float x;

	mesh = object->mesh;
	if (mesh == 0) {
		goto done;
	}
	model = mesh->model;
	if (model == 0 || d3_MirrorObject != 0) {
		goto done;
	}

	material_count = model->material_count;
	materials = mesh->materials;
	mask = 0x20;
	for (material_index = 0; material_index < material_count; ++material_index) {
		material = *materials++;
		if (material != 0 && ((unsigned char) material[0x68] & mask)) {
			goto found_material;
		}
	}
	goto done;

found_material:
	face_count = mesh->face_count;
	if (context->flags.update) {
		context->flags.update = 0;
	}
	context->material = material;
	if (context->mesh != mesh) {
		face = mesh->faces;
		for (i = 0; i < face_count; ++i, face += 0x28) {
			if (*(char**) (face + 0x14) == material) {
				context->mesh = mesh;
				context->object = object;
				context->face = face;
				context->prepare = (void (*)(void)) mirror_func;
				break;
			}
		}
	}

	context->flags.update = object->flags.update;
	if (context->flags.update) {
		face = mesh->faces;
		for (i = 0; i < face_count; ++i, face += 0x28) {
			if (((unsigned char) face[0x24] & 0x80) && *(char**) (face + 0x14) == material) {
				break;
			}
		}
		context->flags.active = i < mesh->face_count;
		if (context->buffer != 0) {
			m_free_debug(context->buffer);
			context->buffer = 0;
		}
		if (context->flags.active) {
			selected_face = context->face;
			direction = (Vec3*) (*(char**) (selected_face + 0x10) + 0x2c);
			camera = d3_ActiveCamera;
			normal = &context->normal;
			d3r_CamNormal(object, camera, direction, normal);
			selected_face = context->face;
			selected_material = context->material;
			owner = context->object;
			point = *(Vec3**) selected_face;
			x = normal->x;
			context->distance = point->z * context->normal.z + point->y * context->normal.y + x * point->x;
			context->buffer = CreateClippingPlanes4Texture((char*) owner, selected_material);
		}
	}
	if (context->buffer != 0) {
		return d3_MirrorObject = object;
	}
done:;
}
