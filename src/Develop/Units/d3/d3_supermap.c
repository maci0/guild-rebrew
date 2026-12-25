/* clang-format off */

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_floor_gold.h"
#endif
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_floor_tl.h"
#endif
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include "Develop/Units/d3/d3sm_map_record.h"

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_camera.h"
#endif
#include "Develop/Units/d3/d3_triangle_neighbors.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdlib.h>
#include <windows.h>
/* clang-format on */

#if defined(REBREW_GOLD)
#define SUPERMAP ((D3_SUPERMAP*) dstMap)
#endif

#if !defined(REBREW_GOLD)
#define FLOOR ((D3_FLOOR_TL*) floor)
#define HEIGHT(record, x, y) ((record)->f_28.up[(y) * count + (x)])
#define ENTRY(record, x, y) (((SM_ENTRY*) (record)->f_24.vp)[(y) * count + (x)])
#endif

#if defined(REBREW_GOLD)
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

#if !defined(REBREW_GOLD)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#if defined(REBREW_GOLD)
/* Supermap record written by d3_ResampleTerrainSupermap; the offsets are native, the names inferred. */
typedef struct D3_SUPERMAP_TILE {
	int surface;
	unsigned char rest[0x18];
} D3_SUPERMAP_TILE;

typedef struct D3_SUPERMAP {
	int unknown0;
	float baseHeight;
	int unknown8[3];
	float heightScale;
	int unknown18[2];
	unsigned int size;
	D3_SUPERMAP_TILE* tiles;
	unsigned char* heights;
} D3_SUPERMAP;

typedef struct {
	unsigned char material : 6;
	unsigned char upright : 1;
	unsigned char visible : 1;
} D3_FACE_FLAGS;

#endif

#if !defined(REBREW_GOLD)
/* One cell of the super map, SIZE 0x1c. */
typedef struct SM_ENTRY {
	int material;
	unsigned char unbekannt_04[0x18];
} SM_ENTRY;

typedef float* (*D3_OBJECT_CORNER_ROWS_FN)(char* object, char* object_context, char* draw_data);

typedef struct {
	float x;
	float y;
	float z;
} D3SM_MESH_POINT;

typedef struct {
	char pad0[0x27c];
	D3SM_MESH_POINT* points; /* +0x27c */
	unsigned short* index;   /* +0x280: 3 indices per triangle */
} D3SM_MESH_ARRAYS;

typedef struct {
	char prefix[0x310];
	int count;                /* +0x310: point count */
	int ntris;                /* +0x314: triangle count */
	D3SM_MESH_ARRAYS* arrays; /* +0x318 */
} D3SM_MESH_DESC;

typedef struct {
	char pad0[8];
	float matrix[16]; /* +0x08: 4x4 transform */
} D3SM_MESH_TRANSFORM;

typedef struct {
	char pad0[0x1cc];
	D3SM_MESH_DESC* mesh; /* +0x1cc */
	char pad1d0[0x1ec - 0x1d0];
	D3SM_MESH_TRANSFORM* transform; /* +0x1ec */
	char pad1f0[0x216 - 0x1f0];
	unsigned char hideMask : 2; /* +0x216 */
	unsigned char drawHeight : 1;
	unsigned char drawEntries : 1;
	unsigned char noExtrude : 1;
	unsigned char rest : 3;
} D3SM_MESH_OBJ;

typedef struct {
	float x; /* +0x00 */
	float y; /* +0x04 */
	float z; /* +0x08 */
	char pad0c[4];
	float u; /* +0x10 */
	float v; /* +0x14 */
	char pad18[0x42 - 0x18];
	unsigned char depth; /* +0x42 */
	char pad43[0x50 - 0x43];
} D3SM_XFORM_POINT;

typedef struct {
	float x0; /* +0x00 */
	float y0; /* +0x04 */
	float z0; /* +0x08 */
	char pad0c[4];
	float ext[3]; /* +0x10: viewport extents */
	char pad1c[0x20 - 0x1c];
	int width; /* +0x20 */
	int f24;   /* +0x24 */
	int f28;   /* +0x28 */
	char pad2c[0x30 - 0x2c];
	int flags; /* +0x30 */
} D3SM_VIEWPORT_CTX;

#endif
/* SIZE 0x1c */
typedef struct Cell {
	int v;
	int pad[6];
} Cell;

typedef struct {
	float mn[4];
	float mx[4];
} D3SM_BBOX;

#if defined(REBREW_GOLD)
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

#endif
typedef struct D3_TERRAIN_HEIGHT_GRID {
	float worldOriginX;
	float worldOriginY;
	float worldOriginZ;
	int pad0c;
	float xStep;
	float heightScale;
	float zStep;
	int pad1c;
	int gridWidth;
	int pad24;
	unsigned char* heightSamples;
} D3_TERRAIN_HEIGHT_GRID;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} d3sm_Vec4;

#if defined(REBREW_GOLD)
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern int g_fe73f8;
#endif

#if !defined(REBREW_GOLD)
void d3_UpdateObjectCameraTransform(char* obj, char* cam, int flag);
void d3_RasterizeHeightTriangle(
	float* uvs,
	unsigned char* depths,
	int arg2,
	int width,
	unsigned char flags,
	int arg5,
	int steps
);
#endif

#if defined(REBREW_GOLD)
extern int g_fc2de0;
#endif
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);

#if defined(REBREW_GOLD)
void d3_SetObjectEulerRotation(char* node, float x, float y, float z);
void d3_SetNodePosition(char* node, float* position);
void d3_SetObjectRotation(char* node, float* rotation);
void d3_UpdateAllObjectLods(void);
void d3_RadixSortRenderEntries(int count, int short_keys);
void d3_RasterizeHeightTriangle(
	float* uvs,
	unsigned char* depths,
	int heights,
	int width,
	unsigned char flags,
	int cells,
	int steps
);
#endif
void d3sm_Rebuild(int* map, unsigned char* floor);

#if !defined(REBREW_GOLD)
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
char d3sm_RaycastScreenPoint(char* e, int gx, int gy, int* ox, int* oy);
#endif

const char d3_TerrainSurfaceNames[15][9] = {
	"_ill*",
	"_unk*",
	"SAND",
	"ERDE",
	"WIESE",
	"MOOR",
	"PFLASTER",
	"KIESEL",
	"FELS",
	"EIS",
	"WASSER",
	"WEG",
	"WEG",
	"_ill*",
	""
};
int d3_TerrainLayerSurfaceTypes[8] = {0};
int* d3_InteriorSupermap = 0;
int* d3_CachedTerrainMap = 0;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0045db40 */
int d3_GetTerrainSurfaceType(int x, int y, int* img)
{
	int off;
	int k;
	int i;

	off = (img[0] - 1 & y) * img[0] + (img[0] - 1 & x);
	if ((((unsigned char*) img[5])[off] & 0x80) != 0) {
		return 0;
	}
	if (d3_CachedTerrainMap != img) {
		for (k = 0; k < 8; k++) {
			d3_TerrainLayerSurfaceTypes[k] = 1;
			if (((D3_FLOOR_GOLD*) img)->textureNames[k * 0x40] != 0) {
				for (i = 0; i < 15; i++) {
					if (strstr(strupr(((D3_FLOOR_GOLD*) img)->textureNames + k * 0x40), d3_TerrainSurfaceNames[i]) !=
						0) {
						d3_TerrainLayerSurfaceTypes[k] = i;
						break;
					}
				}
			}
		}
		d3_CachedTerrainMap = img;
	}
	return d3_TerrainLayerSurfaceTypes[((unsigned char*) img[5])[off]];
}

/* ADDRESS: GOLDDE 0x0045dc00 */
void d3_ResampleTerrainSupermap(unsigned int* srcMap, int* dstMap)
{
	unsigned int dstW, srcW, scale, half, blocks, x, y, k;
	float invScaleY;
	unsigned int hist[15];
	unsigned int bestCnt, sum, sx, sy, s;
	int bestType;
	unsigned char hv;
	unsigned int st;
	unsigned int mid;
	unsigned int mask;

	dstW = SUPERMAP->size;
	srcW = srcMap[0];
	invScaleY = 1.0f / SUPERMAP->heightScale;
	scale = dstW / srcW;
	if (scale == 0) {
		D3_SUPERMAP* target = SUPERMAP;

		s = srcW / dstW;
		if (dstW > 0) {
			for (y = 0; y < dstW; y++) {
				for (x = 0; x < dstW; x++) {
					sum = 0;
					for (sy = y * s; sy < (y + 1) * s; sy++) {
						for (sx = x * s; sx < (x + 1) * s; sx++) {
							hv = ((unsigned char*) srcMap[4])[sy * srcW + sx];
							sum += (unsigned int) (int) (((double) hv * (double) ((float*) srcMap)[0x31] +
														  (double) ((float*) srcMap)[0x25] -
														  (double) SUPERMAP->baseHeight) *
														 (double) invScaleY);
						}
					}
					target->heights[y * dstW + x] = (sum / (s * s));
					{
						int n;
						char* dst;
						n = sizeof(hist);
						dst = (char*) hist;
#ifdef NOASM
						{
							char* fill_dst_ = (char*) dst;
							int fill_len_ = (int) n;

							while (fill_len_-- > 0) {
								*fill_dst_++ = 0;
							}
						}
#else
						/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte
						 * boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm
						 * because the original likely used an inline asm fill macro, and no MSVC 6
						 * memset spelling emits this sequence (docs/handwritten-asm.md). */
						/* clang-format off */
						__asm {
							mov edi, dst         ; edi = destination
							mov ebx, n           ; ebx = byte count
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
					}
					for (sy = y * s; sy < (y + 1) * s; sy++) {
						for (sx = x * s; sx < (x + 1) * s; sx++) {
							st = d3_GetTerrainSurfaceType(sx, sy, (int*) srcMap);
							hist[st]++;
						}
					}
					bestCnt = 0;
					bestType = -1;
					for (k = 0; k < 15; k++) {
						if (hist[k] > bestCnt) {
							bestCnt = hist[k];
							bestType = k;
						}
					}
					if (bestType != -1) {
						target->tiles[y * dstW + x].surface = bestType;
					}
					else {
						target->tiles[y * dstW + x].surface = 0;
					}
				}
			}
		}
	}
	else {
		for (y = 0; y < srcW; y++) {
			for (x = 0; x < srcW; x++) {
				hv = ((unsigned char*) srcMap[4])[y * srcW + x];
				SUPERMAP->heights[(y * scale) * dstW + x * scale] =
					(int) (((double) hv * (double) ((float*) srcMap)[0x31] + (double) ((float*) srcMap)[0x25] -
							(double) SUPERMAP->baseHeight) *
						   (double) invScaleY);
				SUPERMAP->tiles[(y * scale) * dstW + x * scale].surface = d3_GetTerrainSurfaceType(x, y, (int*) srcMap);
			}
		}
	}
	for (; scale > 1; scale >>= 1) {
		half = scale >> 1;
		blocks = dstW / scale;
		mask = dstW - 1;
		for (y = 0; y < blocks; y++) {
			for (x = 0; x < blocks; x++) {
				mid = (SUPERMAP->heights[(y * scale) * dstW + x * scale] +
					   SUPERMAP->heights[(y * scale) * dstW + ((x * scale + scale) & mask)] +
					   SUPERMAP->heights[((y * scale + scale) & mask) * dstW + x * scale] +
					   SUPERMAP->heights[((y * scale + scale) & mask) * dstW + ((x * scale + scale) & mask)]) /
					  4;
				SUPERMAP->heights[(y * scale) * dstW + x * scale + half] =
					(mid + (SUPERMAP->heights[(y * scale) * dstW + x * scale] +
							SUPERMAP->heights[(y * scale) * dstW + ((x * scale + scale) & mask)]) *
							   2) /
					5;
				SUPERMAP->heights[(y * scale + half) * dstW + x * scale] =
					(mid + (SUPERMAP->heights[(y * scale) * dstW + x * scale] +
							SUPERMAP->heights[((y * scale + scale) & mask) * dstW + x * scale]) *
							   2) /
					5;
				SUPERMAP->heights[(y * scale + half) * dstW + x * scale + half] = mid;
				SUPERMAP->tiles[(y * scale) * dstW + x * scale + half].surface =
					SUPERMAP->tiles[(y * scale) * dstW + x * scale].surface;
				SUPERMAP->tiles[(y * scale + half) * dstW + x * scale].surface =
					SUPERMAP->tiles[(y * scale) * dstW + x * scale].surface;
				SUPERMAP->tiles[(y * scale + half) * dstW + x * scale + half].surface =
					SUPERMAP->tiles[(y * scale) * dstW + x * scale].surface;
			}
		}
	}
}

/* ADDRESS: GOLDDE 0x0045e180 */
char d3_ExpandObjectBounds(void* obj, float* bounds)
{
	int* mesh;
	float* vertex_coords;
	int vertex_index, axis;

	mesh = ((int**) obj)[0x73];
	if (mesh != 0 && ((((unsigned char*) obj)[0x212] & 0xc) == 0 || (((unsigned char*) obj)[0x212] & 0x10) != 0)) {
		vertex_coords = (float*) mesh[0];
		for (vertex_index = 0; vertex_index < ((int**) obj)[0x73][2]; vertex_index++, vertex_coords += 0x14) {
			for (axis = 0; axis < 3; axis++) {
				bounds[axis] =
					(double) bounds[axis] < (double) vertex_coords[axis] ? bounds[axis] : vertex_coords[axis];
				bounds[axis + 4] =
					(double) bounds[axis + 4] > (double) vertex_coords[axis] ? bounds[axis + 4] : vertex_coords[axis];
			}
		}
	}
	return 1;
}

#if defined(REBREW_GOLD)
/* GOLD twin of GOLDTL d3sm_GetCellMaterial: the name strings sit at img + 0x1a64
 * instead of 0x7e24. */
#define D3_MIN(a, b) ((b) < (a) ? (b) : (a))
#endif
#if defined(REBREW_GOLD)
#define D3_MAX(a, b) ((b) > (a) ? (b) : (a))
#endif
/* ADDRESS: GOLD 0x0045e200 */
/* ADDRESS: GOLDDE 0x0045e210 */
char d3_ProjectObjectToSupermap(void* obj, void* smap)
{
	typedef struct {
		float x; /* +0x00 */
		float y;
		float z;
		char pad0c[4];
		float u; /* +0x10 */
		float v;
		char pad18[0x41 - 0x18];
		unsigned char draw_flags; /* +0x41 */
		unsigned char depth;      /* +0x42 */
		char pad43[0x50 - 0x43];
	} VERTEX;
	typedef struct {
		VERTEX* verts[3];
		char pad0c[0x24 - 0x0c];
		unsigned char f_24 : 6; /* +0x24 */
		unsigned char upright : 1;
		unsigned char visible : 1;
		char pad25;
		unsigned char flags; /* +0x26 */
		char pad27;
	} FACE;
	typedef struct {
		VERTEX* vertices;
		FACE* faces;
		int vertex_count;
		int face_count;
	} MESH;
	typedef struct {
		char pad0[0x1cc];
		MESH* mesh; /* +0x1cc */
		char pad1d0[0x212 - 0x1d0];
		unsigned char f_0 : 2; /* +0x212 */
		unsigned char hideMask : 2;
		unsigned char drawHeight : 1;
		unsigned char drawEntries : 1;
		unsigned char noExtrude : 1;
		unsigned char f_7 : 1;
	} OBJECT;
	typedef struct {
		float x0; /* +0x00 */
		float y0;
		float z0;
		char pad0c[4];
		float ext[3]; /* +0x10 */
		char pad1c[4];
		int width; /* +0x20 */
		char pad24[0x30 - 0x24];
		int flags; /* +0x30 */
	} MAP;
	OBJECT* o = (OBJECT*) obj;
	MAP* map = (MAP*) smap;
	float invScale[4];
	VERTEX* a; /* also walks the vertices */
	VERTEX* b;
	VERTEX* c;
	FACE* face;
	int i;
	int remaining_faces;
	int visible;
	int highest;
	int height;

	if (o->mesh != 0) {
		if ((map->flags & o->hideMask) && !o->drawHeight) {
			return 1;
		}
		for (i = 0; i < 3; i++) {
			invScale[i] = 1.0f / map->ext[i];
		}
		for (i = 0, a = o->mesh->vertices; i < o->mesh->vertex_count; i++, a++) {
			a->u = (a->x - map->x0) * invScale[0] + 0.875f;
			a->v = (a->z - map->z0) * invScale[2] + 0.875f;
			a->depth = (int) D3_MIN(D3_MAX((a->y - map->y0) * invScale[1], 1.0f), 254.0f);
			a->draw_flags =
				((((map->flags & o->hideMask) == 0) | (((((unsigned char*) o)[0x212] & 0x20) == 0x20) << 1)) << 1) |
				(o->drawHeight == 1);
		}
		remaining_faces = g_fe73f8 - g_fc2dcc;
		if (o->mesh->face_count < remaining_faces) {
			remaining_faces = o->mesh->face_count;
		}
		for (face = o->mesh->faces; remaining_faces > 0; remaining_faces--, face++) {
			a = face->verts[0];
			b = face->verts[1];
			c = face->verts[2];
			d3_CalculateTriangleNormal((void*) a, (void*) b, (void*) c, invScale);
			if (fabs(invScale[1]) < 0.05f && !o->noExtrude) {
				face->upright = 1;
				face->visible = 1;
			}
			else {
				if ((face->flags & 4) != 0 ||
					c->u * b->v - c->v * b->u + b->u * a->v - b->v * a->u + c->v * a->u - c->u * a->v < 0.0f) {
					visible = 1;
				}
				else {
					visible = 0;
				}
				face->upright = 0;
				face->visible = visible;
			}
			if (face->visible && (face->flags & 2) == 0 && a->u >= 0.0f && a->u < (float) map->width && a->v >= 0.0f &&
				a->v < (float) map->width && b->u >= 0.0f && b->u < (float) map->width && b->v >= 0.0f &&
				b->v < (float) map->width && c->u >= 0.0f && c->u < (float) map->width && c->v >= 0.0f &&
				c->v < (float) map->width) {
				g_fc2dc8[1] = (int) face;
				g_fc2dcc++;
				highest = a->depth;
				height = b->depth;
				if (highest <= height) {
					highest = height;
				}
				height = c->depth;
				if (highest <= height) {
					highest = height;
				}
				g_fc2dc8[0] = highest * 0x300;
				g_fc2dc8 += 2;
			}
		}
	}
	return 1;
}
#if defined(REBREW_GOLD)
#undef D3_MAX
#endif
#if defined(REBREW_GOLD)
#undef D3_MIN
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0044f3a0 */
int d3sm_GetCellMaterial(int x, int y, int* img)
{
	int off;
	int k;
	int i;

	off = (img[0] - 1 & y) * img[0] + (img[0] - 1 & x);
	if ((((unsigned char*) img[5])[off] & 0x80) != 0) {
		return 0;
	}
	if (d3_CachedTerrainMap != img) {
		for (k = 0; k < 8; k++) {
			d3_TerrainLayerSurfaceTypes[k] = 1;
			if (((D3_FLOOR_TL*) img)->textureNames[k * 0x40] != 0) {
				for (i = 0; i < 15; i++) {
					if (strstr(strupr(((D3_FLOOR_TL*) img)->textureNames + k * 0x40), d3_TerrainSurfaceNames[i]) != 0) {
						d3_TerrainLayerSurfaceTypes[k] = i;
						break;
					}
				}
			}
		}
		d3_CachedTerrainMap = img;
	}
	return d3_TerrainLayerSurfaceTypes[((unsigned char*) img[5])[off]];
}

static const float flt_1_0 = 1.0f;

#if !defined(REBREW_GOLD)
#define MAP ((D3SM_MAP_RECORD*) map)
#endif
/* ADDRESS: GOLDTL 0x0045a3a0 */
/* ADDRESS: GOLDDETL 0x0044f460 */
void d3sm_BuildFromTerrain(int* floor, int* map)
{
	unsigned int hits[15];
	unsigned int width;
	unsigned int count;
	unsigned int step;
	unsigned int half;
	unsigned int mask;
	unsigned int size;
	unsigned int n;
	unsigned int x;
	unsigned int y;
	unsigned int xx;
	unsigned int yy;
	unsigned int i;
	unsigned int sum;
	unsigned int best;
	unsigned int average;
	int material;
	float ratio;

	width = FLOOR->heightGridSide;
	count = MAP->f_20;
	ratio = flt_1_0 / MAP->f_14;
	step = count / width;
	if (step == 0) {
		D3SM_MAP_RECORD* target = MAP;

		/* Several floor cells per entry: mean height, most frequent material. */
		size = width / count;
		for (y = 0; y < count; y++) {
			for (x = 0; x < count; x++) {
				sum = 0;
				for (yy = y * size; yy < y * size + size; yy++) {
					for (xx = x * size; xx < x * size + size; xx++) {
						sum += (int) ((FLOOR->heightMap.up[yy * width + xx] * FLOOR->cellZAxisY.f32 +
									   FLOOR->floorOriginY.f32 - MAP->f_4) *
									  ratio);
					}
				}
				HEIGHT(target, x, y) = sum / (size * size);
				{
					int block_count = sizeof(hits);
					void* block_dst = hits;

#ifdef NOASM
					{
						char* fill_dst_ = (char*) (block_dst);
						int fill_len_ = (int) (block_count);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
				__asm {
					mov edi, block_dst   ; edi = destination
					mov ebx, block_count ; ebx = byte count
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
				}
				for (yy = y * size; yy < y * size + size; yy++) {
					for (xx = x * size; xx < x * size + size; xx++) {
						hits[d3sm_GetCellMaterial(xx, yy, floor)]++;
					}
				}
				best = 0;
				material = -1;
				for (i = 0; i < 15; i++) {
					if (hits[i] > best) {
						best = hits[i];
						material = i;
					}
				}
				if (material != -1) {
					ENTRY(target, x, y).material = material;
				}
				else {
					ENTRY(target, x, y).material = 0;
				}
			}
		}
		return;
	}

	/* One floor cell every step entries; the gaps are halved until filled. */
	for (y = 0; y < width; y++) {
		for (x = 0; x < width; x++) {
			HEIGHT(MAP, x * step, y * step) = (int) ((FLOOR->heightMap.up[y * width + x] * FLOOR->cellZAxisY.f32 +
													  FLOOR->floorOriginY.f32 - MAP->f_4) *
													 ratio);
			ENTRY(MAP, x * step, y * step).material = d3sm_GetCellMaterial(x, y, floor);
		}
	}
	for (; step > 1; step >>= 1) {
		half = step >> 1;
		n = count / step;
		mask = count - 1;
		for (y = 0; y < n; y++) {
			for (x = 0; x < n; x++) {
#define NEXT(i) (((i) + 1) * step & mask)
				average = (int) (HEIGHT(MAP, x * step, y * step) + HEIGHT(MAP, NEXT(x), y * step) +
								 HEIGHT(MAP, x * step, NEXT(y)) + HEIGHT(MAP, NEXT(x), NEXT(y))) /
						  4;
				HEIGHT(MAP, x * step + half, y * step) =
					(average + 2 * (HEIGHT(MAP, x * step, y * step) + HEIGHT(MAP, NEXT(x), y * step))) / 5;
				HEIGHT(MAP, x * step, y * step + half) =
					(average + 2 * (HEIGHT(MAP, x * step, y * step) + HEIGHT(MAP, x * step, NEXT(y)))) / 5;
				HEIGHT(MAP, x * step + half, y * step + half) = average;
				ENTRY(MAP, x * step + half, y * step).material = ENTRY(MAP, x * step, y * step).material;
				ENTRY(MAP, x * step, y * step + half).material = ENTRY(MAP, x * step, y * step).material;
				ENTRY(MAP, x * step + half, y * step + half).material = ENTRY(MAP, x * step, y * step).material;
#undef NEXT
			}
		}
	}
}
#if !defined(REBREW_GOLD)
#undef MAP
#endif

/* Clamps eight 0x50-byte rows of the corner buffer against the first
 * three floats: low corner to the minimum, +0x10 corner to the maximum. */
/* ADDRESS: GOLDTL 0x0045a910 */
/* ADDRESS: GOLDDETL 0x0044f9d0 */
char d3sm_AccumulateObjectBounds(char* object, float* bounds)
{
	unsigned int draw_data_address;
	char* object_context;
	unsigned char flags;
	float* corner_rows;
	float* corner_row;
	int corner_index;
	int axis;

	draw_data_address = *(unsigned int*) (object + 0x1ec);
	if (draw_data_address != 0) {
		object_context = *(char**) (object + 0x1cc);
		if (object_context != 0) {
			flags = *(unsigned char*) (object + 0x216);
			if ((flags & 3) == 0 || (flags & 0xc) != 0) {
				if ((flags & 0x20) == 0) {
					d3_UpdateObjectCameraTransform(object, d3_ActiveCamera, 0);
				}
				corner_rows =
					(*(D3_OBJECT_CORNER_ROWS_FN*) (*(char**) (object_context + 0x318) +
												   0x1f0))(object, object_context, *(char**) (object + 0x1ec) + 8);
				for (corner_index = 0; corner_index < 8; corner_index++) {
					corner_row = corner_rows + corner_index * 20;
					for (axis = 0; axis < 3; axis++) {
						bounds[axis] = (double) bounds[axis] < corner_row[axis] ? bounds[axis] : corner_row[axis];
						bounds[axis + 4] =
							(double) bounds[axis + 4] > corner_row[axis] ? bounds[axis + 4] : corner_row[axis];
					}
				}
			}
		}
	}
	return 1;
}

#if !defined(REBREW_GOLD)
#define D3_MIN(a, b) ((b) < (a) ? (b) : (a))
#endif
#if !defined(REBREW_GOLD)
#define D3_MAX(a, b) ((b) > (a) ? (b) : (a))
#endif
/* ADDRESS: GOLDTL 0x0045a9d0 */
/* ADDRESS: GOLDDETL 0x0044fa90 */
char d3sm_DrawMeshTriangles(D3SM_MESH_OBJ* object, D3SM_VIEWPORT_CTX* map)
{
	D3SM_MESH_OBJ* o = object;
	D3SM_VIEWPORT_CTX* c = map;
	D3SM_MESH_DESC* mesh;
	D3SM_MESH_ARRAYS* arrays;
	D3SM_XFORM_POINT* pts;
	D3SM_XFORM_POINT* out;
	D3SM_XFORM_POINT* p;
	D3SM_XFORM_POINT* p0;
	D3SM_XFORM_POINT* p1;
	D3SM_XFORM_POINT* p2;
	float* extp;
	float uvs[6];
	unsigned char depths[3];
	float plane[4];
	int width;
	float fwidth;
	float limit;
	float depth;
	float area;
	float dmax;
	float dmin;

	unsigned char flagbyte;
	unsigned char ext;
	unsigned char visible;
	int steps;
	int k;

	int i;
	int maxi;
	int mini;

	mesh = o->mesh;
	if (mesh == 0) {
		return 1;
	}
	if (o->transform == 0) {
		return 1;
	}
	if ((c->flags & o->hideMask) && !o->drawHeight) {
		return 1;
	}

	pts = m_alloc(mesh->count * 0x50, "d3sm:Points");
	/* pack the draw flags for the renderer */
	flagbyte = ((((c->flags & o->hideMask) == 0) | ((o->drawEntries == 1) << 1)) << 1) | (o->drawHeight == 1);
	extp = c->ext;
	steps = (int) (50.0f / c->ext[0] + 0.5f) / 4;
	steps = D3_MAX(D3_MIN(steps, 4), 1);
	for (k = 0; k < 3; k++, extp++) {
		plane[k] = 1.0f / *extp;
	}

	/* transform each instance vertex and project it into the viewport */
	for (i = 0, out = pts; i < mesh->count; i++, out++) {
		out->x = mesh->arrays->points[i].z * o->transform->matrix[8] +
				 mesh->arrays->points[i].y * o->transform->matrix[4] +
				 o->transform->matrix[0] * mesh->arrays->points[i].x + o->transform->matrix[12];
		out->y = mesh->arrays->points[i].z * o->transform->matrix[9] +
				 mesh->arrays->points[i].y * o->transform->matrix[5] +
				 o->transform->matrix[1] * mesh->arrays->points[i].x + o->transform->matrix[13];
		out->z = mesh->arrays->points[i].z * o->transform->matrix[10] +
				 mesh->arrays->points[i].y * o->transform->matrix[6] +
				 o->transform->matrix[2] * mesh->arrays->points[i].x + o->transform->matrix[14];
		out->u = (out->x - c->x0) * plane[0] + 0.875f;
		out->v = (out->z - c->z0) * plane[2] + 0.875f;
		out->depth = (int) D3_MIN(D3_MAX((out->y - c->y0) * plane[1], 1.0f), 254.0f);
	}

	/* walk the triangles; reject and clip against near plane and viewport */
	for (i = 0; i < mesh->ntris; i++) {
		p0 = &pts[mesh->arrays->index[i * 3]];
		p1 = &pts[mesh->arrays->index[i * 3 + 1]];
		p2 = &pts[mesh->arrays->index[i * 3 + 2]];

		d3_CalculateTriangleNormal(p0, p1, p2, plane);

		if (fabs(plane[1]) < 0.05f && !o->noExtrude) {
			ext = 1;
		}
		else {
			area = p2->u * p1->v - p1->u * p2->v + p1->u * p0->v - p0->u * p1->v + p0->u * p2->v - p2->u * p0->v;
			visible = (area < 0.0f);
			ext = 0;
			if (!visible) {
				continue;
			}
		}
		if (!(p0->u >= 0.0f)) {
			continue;
		}
		width = c->width;
		fwidth = (float) width;
		if (!(p0->u < fwidth)) {
			continue;
		}
		if (!(p0->v >= 0.0f)) {
			continue;
		}
		if (!(p0->v < fwidth)) {
			continue;
		}
		if (!(p1->u >= 0.0f)) {
			continue;
		}
		if (!(p1->u < fwidth)) {
			continue;
		}
		if (!(p1->v >= 0.0f)) {
			continue;
		}
		if (!(p1->v < fwidth)) {
			continue;
		}
		if (!(p2->u >= 0.0f)) {
			continue;
		}
		if (!(p2->u < fwidth)) {
			continue;
		}
		if (!(p2->v >= 0.0f)) {
			continue;
		}
		if (!(p2->v < fwidth)) {
			continue;
		}

		if (ext != 0) {
			/* degenerate triangle: shift the extreme vertex and spread
			 * the plane offset over the two remaining vertices */
			dmax = -1.0e10f;
			dmin = 1.0e10f;
			k = 0;
			arrays = mesh->arrays;
			for (; k < 3; k++) {
				p = &pts[arrays->index[i * 3 + k]];
				depth = p->y;
				uvs[k * 2] = p->u;
				uvs[k * 2 + 1] = p->v;
				depths[k] = p->depth;
				if (depth > dmax) {
					dmax = depth;
					maxi = k;
				}
				if (depth < dmin) {
					dmin = depth;
					mini = k;
				}
			}
			if (fabs(
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[mini].next]].y +
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[mini].previous]].y - dmin * 2.0f
				) <
				fabs(
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[maxi].next]].y +
					pts[arrays->index[i * 3 + d3_TriangleVertexNeighbors[maxi].previous]].y - dmax * 2.0f
				)) {
				mini = maxi;
			}
			uvs[mini * 2] -= plane[0] * 0.875f;
			uvs[mini * 2 + 1] -= plane[2] * 0.875f;
			uvs[((mini + 1) % 3) * 2] += plane[0] * 0.875f;
			uvs[((mini + 1) % 3) * 2 + 1] += plane[2] * 0.875f;
			uvs[((mini + 2) % 3) * 2] += plane[0] * 0.875f;
			uvs[((mini + 2) % 3) * 2 + 1] += plane[2] * 0.875f;
			for (k = 0; k < 3; k++) {
				uvs[k * 2] = D3_MAX(D3_MIN(uvs[k * 2], (float) (width - 1)), 0.0f);
				uvs[k * 2 + 1] = D3_MAX(D3_MIN(uvs[k * 2 + 1], (float) (width - 1)), 0.0f);
				depths[k] = pts[arrays->index[i * 3 + k]].depth;
			}
		}
		else {
			k = 0;
			limit = (float) (width - 1);
			arrays = mesh->arrays;
			for (; k < 3; k++) {
				uvs[k * 2] = D3_MAX(D3_MIN(pts[arrays->index[i * 3 + k]].u, limit), 0.0f);
				uvs[k * 2 + 1] = D3_MAX(D3_MIN(pts[arrays->index[i * 3 + k]].v, limit), 0.0f);
				depths[k] = pts[arrays->index[i * 3 + k]].depth;
			}
		}
		d3_RasterizeHeightTriangle(uvs, depths, c->f28, width, flagbyte, c->f24, steps);
	}

	m_FreeTracked(pts);
	return 1;
}
#if !defined(REBREW_GOLD)
#undef D3_MAX
#endif
#if !defined(REBREW_GOLD)
#undef D3_MIN
#endif

#endif
/* ADDRESS: GOLDDETL 0x00450290 */
/* ADDRESS: GOLDDE 0x0045e560 */
void d3_RelabelMatchingCells(char* g, int from, int to)
{
	int j;
	int i;
	Cell* c;

	for (j = 1; j < *(int*) (g + 0x20) - 1; j++) {
		c = &(*(Cell**) (g + 0x24))[*(int*) (g + 0x20) * j + 1];
		for (i = 1; i < *(int*) (g + 0x20) - 1; i++, c++) {
			if (c->v == from && (c[-*(int*) (g + 0x20)].v == from || c[-*(int*) (g + 0x20)].v == to) &&
				(c[*(int*) (g + 0x20)].v == from || c[*(int*) (g + 0x20)].v == to) &&
				(c[-1].v == from || c[-1].v == to) && (c[1].v == from || c[1].v == to)) {
				c->v = to;
			}
		}
	}
}

#if defined(REBREW_GOLD)
#define D3_MIN(a, b) ((b) < (a) ? (b) : (a))
#endif
#if defined(REBREW_GOLD)
#define D3_MAX(a, b) ((b) > (a) ? (b) : (a))
#endif
#if defined(REBREW_GOLD)
#define g_fc2dc8 (*(int*) &g_fc2dc8)
#endif
#if defined(REBREW_GOLD)
#define d3_ExpandObjectBounds ((void (*)(void)) d3_ExpandObjectBounds)
#endif
#if defined(REBREW_GOLD)
#define d3_ProjectObjectToSupermap ((void (*)(void)) d3_ProjectObjectToSupermap)
#endif
#if defined(REBREW_GOLD)
#define d3_ResampleTerrainSupermap ((void (*)(unsigned char*, int*)) d3_ResampleTerrainSupermap)
#endif
#if defined(REBREW_GOLD)
#define d3_RelabelMatchingCells ((void (*)(int*, int, int)) d3_RelabelMatchingCells)
#endif
#if !defined(REBREW_GOLD)
#define d3sm_AccumulateObjectBounds ((void (*)(void)) d3sm_AccumulateObjectBounds)
#endif
#if !defined(REBREW_GOLD)
#define d3sm_DrawMeshTriangles ((void (*)(void)) d3sm_DrawMeshTriangles)
#endif
#if !defined(REBREW_GOLD)
#define d3_RelabelMatchingCells ((void (*)(int*, int, int)) d3_RelabelMatchingCells)
#endif
/* ADDRESS: GOLD 0x0045e610 */
/* ADDRESS: GOLDDE 0x0045e620 */
/* ADDRESS: GOLDTL 0x0045b290 */
/* ADDRESS: GOLDDETL 0x00450350 */
void d3sm_Rebuild(int* m, unsigned char* t)
{
#ifdef REBREW_GOLD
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
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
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
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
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
#else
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
#endif
}
#if !defined(REBREW_GOLD)
#undef d3_RelabelMatchingCells
#endif
#if !defined(REBREW_GOLD)
#undef d3sm_DrawMeshTriangles
#endif
#if !defined(REBREW_GOLD)
#undef d3sm_AccumulateObjectBounds
#endif
#if defined(REBREW_GOLD)
#undef d3_RelabelMatchingCells
#endif
#if defined(REBREW_GOLD)
#undef d3_ResampleTerrainSupermap
#endif
#if defined(REBREW_GOLD)
#undef d3_ProjectObjectToSupermap
#endif
#if defined(REBREW_GOLD)
#undef d3_ExpandObjectBounds
#endif
#if defined(REBREW_GOLD)
#undef g_fc2dc8
#endif
#if defined(REBREW_GOLD)
#undef D3_MAX
#endif
#if defined(REBREW_GOLD)
#undef D3_MIN
#endif

/* Creates the shadow map of a floor; a negative size leaves out the entries. */
/* ADDRESS: GOLD 0x0045eea0 */
/* ADDRESS: GOLDTL 0x0045b700 */
/* ADDRESS: GOLDDETL 0x004507c0 */
/* ADDRESS: GOLDDE 0x0045eeb0 */
char* d3sm_CreateMap(int* floor, int n, int mode)
{
	D3SM_MAP_RECORD* map;

	map = 0;
	if (n != 0) {
		map = m_alloc(0x34, "d3_sm:Create");
		map->f_30 = mode;
		map->f_20 = abs(n);
		map->f_28.vp = m_alloc(map->f_20 * map->f_20, "d3_sm:CreateHeight");
		if (n > 0) {
			map->f_24.vp = m_alloc(map->f_20 * map->f_20 * 0x1c, "d3_sm:CreateEntries");
		}
		else {
			map->f_24.vp = 0;
		}
		if (map->f_28.vp != 0) {
			d3sm_Rebuild((int*) map, (unsigned char*) floor);
		}
#ifdef REBREW_GOLD
		if (n < 0) {
			OutputDebugStringA("d3sm_Create(shadow)\n");
		}
		else {
			OutputDebugStringA("d3sm_Create\n");
		}
#endif
	}
	return (char*) map;
}

/* ADDRESS: GOLDTL 0x0045b790 */
/* ADDRESS: GOLDDETL 0x00450850 */
/* ADDRESS: GOLD 0x0045ef50 */
/* ADDRESS: GOLDDE 0x0045ef60 */
void d3sm_Destroy(char* object)
{
	if (!object) {
		return;
	}
#ifdef REBREW_GOLD
	if (object == *(char**) ((char*) d3_TerrainLayerSurfaceTypes + 0x20)) {
		OutputDebugStringA("d3sm_Destroy(shadow)\n");
	}
	else {
		OutputDebugStringA("d3sm_Destroy\n");
	}
#endif
	if (*(void**) (object + 0x24)) {
		m_FreeTracked(*(void**) (object + 0x24));
		*(void**) (object + 0x24) = 0;
	}
	if (*(void**) (object + 0x28)) {
		m_FreeTracked(*(void**) (object + 0x28));
		*(void**) (object + 0x28) = 0;
	}
	m_FreeTracked(object);
}

/* ADDRESS: GOLD 0x0045efb0 */
/* ADDRESS: GOLDTL 0x0045b7e0 */
/* ADDRESS: GOLDDETL 0x004508a0 */
/* ADDRESS: GOLDDE 0x0045efc0 */
char d3sm_FindNearestValidCell(int grid, int startCol, int startRow, int* outCol, int* outRow)
{
	int* base;
	int n;
	int i = 0;
	int rowEnd;
	int row;
	int colEnd;
	int col;
	int span;
	int type;

	if (grid == 0) {
		return 0;
	}
	base = ((D3SM_MAP_RECORD*) grid)->f_24.ip;
	if (base == 0) {
		return 0;
	}
	if (outCol == 0) {
		return 0;
	}
	if (outRow == 0) {
		return 0;
	}
	n = ((D3SM_MAP_RECORD*) grid)->f_20;
	for (; i < n; i++) {
		rowEnd = (n - 1 < i + startRow) ? n - 1 : i + startRow;
		row = (startRow - i < 0) ? 0 : startRow - i;
		while (row <= rowEnd) {
			span = i - abs(startRow - row);
			colEnd = (n - 1 < startCol + span) ? n - 1 : startCol + span;
			col = (startCol - span < 0) ? 0 : startCol - span;
			while (col <= colEnd) {
				if (row >= 0 && row < n && col >= 0 && col < n) {
					type = base[(((D3SM_MAP_RECORD*) grid)->f_20 * row + col) * 7];
					if (type != 0 && type != 0x0d) {
						*outCol = col;
						*outRow = row;
						return 1;
					}
				}
				col++;
			}
			row++;
		}
	}
	return 0;
}

/* SIZE 0x2c */
/* ADDRESS: GOLDDETL 0x004509e0 */
/* ADDRESS: GOLDDE 0x0045f100 */
char d3_GridPointToWorld(D3_TERRAIN_HEIGHT_GRID* g, int x, int z, float* out)
{
	if (g != 0 && x >= 0 && x < g->gridWidth && z >= 0 && z < g->gridWidth) {
		out[0] = x * g->xStep + g->worldOriginX;
		out[1] = g->heightSamples[g->gridWidth * z + x] * g->heightScale + g->worldOriginY;
		out[2] = z * g->zStep + g->worldOriginZ;
		return 1;
	}
	return 0;
}

/* Bilinear sample of a byte texture: returns 0 for a sample outside the
 * texture or a missing coordinate output, else the interpolated height
 * through *out.  tex[8] is the edge length, tex[10] the byte plane. */
/* ADDRESS: GOLDTL 0x0045b990 */
/* ADDRESS: GOLDDETL 0x00450a50 */
/* ADDRESS: GOLD 0x0045f160 */
/* ADDRESS: GOLDDE 0x0045f170 */
char d3sm_3D2SuperMap(float* tex, float* pt, int* outx, int* outy, float* out)
{
	int x;
	int y;
	float s;
	float fx;
	float fy;
	float t10;
	float t01;

	if (tex == 0) {
		return 0;
	}
	x = ((pt[0] - tex[0]) / tex[4]);
	y = ((pt[2] - tex[2]) / tex[6]);
	if (x < 0 || x >= *(int*) (tex + 8) || y < 0 || y >= *(int*) (tex + 8) || outx == 0 || outy == 0) {
		return 0;
	}
	*outx = x;
	*outy = y;
	if (out != 0) {
		s = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * y + x] + 0.5f) * tex[5] + tex[1];
		fy = (pt[2] - (y * tex[6] + tex[2])) / tex[6];
		t10 = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * ((y + 1) & (*(int*) (tex + 8) - 1)) + x] +
			   0.5f) *
				  tex[5] +
			  tex[1];
		fx = (pt[0] - (x * tex[4] + tex[0])) / tex[4];
		t01 = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * y + ((x + 1) & (*(int*) (tex + 8) - 1))] +
			   0.5f) *
				  tex[5] +
			  tex[1];
		*out = (t01 - s) * fx + (t10 - s) * fy + s;
	}
	return 1;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_TransposeMatrix4x4 ((void (*)(float*, float*)) d3_TransposeMatrix4x4)
#endif
/* ADDRESS: GOLDDE 0x0045f2b0 */
char d3sm_RaycastScreenPoint(float* smap, int sx, int sy, int* outX, int* outY)
{
	char* cam;
	float m[16];
	d3sm_Vec4 p;
	d3sm_Vec4 o;
	d3sm_Vec4 uv;
	float t;
	int ix;
	int iz;
	int mapSize;

	if (smap == 0) {
		return 0;
	}
	cam = (char*) d3_ActiveCamera;
	o.x = *(float*) (cam + 0x4c) - smap[0];
	o.y = *(float*) (cam + 0x50) - smap[1];
	o.z = *(float*) (cam + 0x54) - smap[2];
	o.x = o.x / smap[4];
	o.y = o.y / smap[5];
	o.z = o.z / smap[6];
	uv.x = ((float) sx - d3_ViewportCenterX) / d3_ProjectionDist;
	uv.y = ((float) sy - d3_ViewportCenterY) / d3_ProjectionScaleY;
	d3_TransposeMatrix4x4((float*) (cam + 0x18c), m);
	p.x = m[4] * uv.y + m[0] * uv.x + m[8];
	p.y = m[5] * uv.y + m[1] * uv.x + m[9];
	p.z = m[6] * uv.y + m[2] * uv.x + m[10];
	p.x = p.x / smap[4];
	p.y = p.y / smap[5];
	p.z = p.z / smap[6];
	if (fabs(p.x) < 0.0001f && fabs(p.z) < 0.0001f) {
		ix = (int) o.x;
		iz = (int) o.z;
		if (p.y > 0.0f) {
			if ((float) ((unsigned char**) smap)[10][((int*) smap)[8] * iz + ix] < o.y) {
				return 0;
			}
		}
		*outX = ix;
		*outY = iz;
		return 1;
	}
	t = 1.0f / (float) (fabs(p.x) > fabs(p.z) ? fabs(p.x) : fabs(p.z));
	p.x = p.x * t;
	p.y = p.y * t;
	p.z = p.z * t;
	mapSize = ((int*) smap)[8];
	while (o.x >= (float) -mapSize * 0.75f && o.x < (float) mapSize * 1.75f && o.z >= (float) -mapSize * 1.75f &&
		   o.z < (float) mapSize * 1.75f) {
		if (o.x >= 0.0f && o.x < (float) mapSize && o.z >= 0.0f && o.z < (float) mapSize) {
			if ((float) ((unsigned char**) smap)[10][(int) (o.z + 0.5f) * mapSize + (int) (o.x + 0.5f)] >= o.y) {
				*outX = (int) (o.x + 0.5f);
				*outY = (int) (o.z + 0.5f);
				return 1;
			}
		}
		o.x = o.x + p.x;
		o.y = o.y + p.y;
		o.z = o.z + p.z;
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef d3_TransposeMatrix4x4
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0045bad0 */
/* ADDRESS: GOLDDETL 0x00450b90 */
char d3sm_RaycastScreenPoint(char* e, int gx, int gy, int* ox, int* oy)
{
	float m[16];
	d3sm_Vec4 p;
	d3sm_Vec4 o;
	d3sm_Vec4 uv;
	float t;
	int ix;
	int iz;
	int iw;
	int cell;

	if (e == 0) {
		return 0;
	}
	o.x = *(float*) (d3_ActiveCamera + 0x4c) - *(float*) (e + 0);
	o.y = *(float*) (d3_ActiveCamera + 0x50) - *(float*) (e + 4);
	o.z = *(float*) (d3_ActiveCamera + 0x54) - *(float*) (e + 8);
	o.x = o.x / *(float*) (e + 0x10);
	o.y = o.y / *(float*) (e + 0x14);
	o.z = o.z / *(float*) (e + 0x18);
	uv.x = ((float) gx - d3_ViewportCenterX) / d3_ProjectionDist;
	uv.y = ((float) gy - d3_ViewportCenterY) / d3_ProjectionScaleY;
	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));
	p.x = m[4] * uv.y + m[0] * uv.x + m[8];
	p.y = m[5] * uv.y + m[1] * uv.x + m[9];
	p.z = m[6] * uv.y + m[2] * uv.x + m[10];
	p.x = p.x / *(float*) (e + 0x10);
	p.y = p.y / *(float*) (e + 0x14);
	p.z = p.z / *(float*) (e + 0x18);
	if (fabs(p.x) < 0.0001f && fabs(p.z) < 0.0001f) {
		ix = (int) o.x;
		iz = (int) o.z;
		if (p.y > flt_0_0) {
			cell = *(unsigned char*) (*(int*) (e + 0x28) + *(int*) (e + 0x20) * iz + ix);
			if ((float) cell < o.y) {
				return 0;
			}
		}
		*ox = ix;
		*oy = iz;
		return 1;
	}
	t = 1.0f / (float) (fabs(p.x) > fabs(p.z) ? fabs(p.x) : fabs(p.z));
	p.x = p.x * t;
	p.y = p.y * t;
	p.z = p.z * t;
	if (!(o.x >= flt_0_0)) {
		return 0;
	}
	iw = *(int*) (e + 0x20);
	t = (float) iw;
	do {
		if (!(o.x < t)) {
			return 0;
		}
		if (!(o.z >= flt_0_0)) {
			return 0;
		}
		if (!(o.z < t)) {
			return 0;
		}
		iz = (int) o.z;
		cell = *(unsigned char*) (*(int*) (e + 0x28) + iw * iz + (int) o.x);
		if ((float) cell >= o.y) {
			*ox = (int) o.x;
			*oy = (int) o.z;
			return 1;
		}
		o.x = o.x + p.x;
		o.y = o.y + p.y;
		o.z = o.z + p.z;
	} while (o.x >= flt_0_0);
	return 0;
}

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

#endif
