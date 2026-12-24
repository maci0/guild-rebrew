#include "Develop/Units/d3/d3_floor_gold.h"

#include <string.h>

extern int* d3_CachedTerrainMap;
extern int d3_TerrainLayerSurfaceTypes[8];
extern const char d3_TerrainSurfaceNames[15][9];

/* GOLD twin of GOLDTL d3sm_GetCellMaterial: the name strings sit at img + 0x1a64
 * instead of 0x7e24. */

#define D3_MIN(a, b) ((b) < (a) ? (b) : (a))
#define D3_MAX(a, b) ((b) > (a) ? (b) : (a))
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
					if (strstr(_strupr(((D3_FLOOR_GOLD*) img)->textureNames + k * 0x40), d3_TerrainSurfaceNames[i]) !=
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

#define SUPERMAP ((D3_SUPERMAP*) dstMap)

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
						/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
						 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
						 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
						 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
						 * (docs/handwritten-asm.md). */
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

void d3_CalculateTriangleNormal(void*, void*, void*, float*);

extern int* g_fc2dc8;
extern int g_fc2dcc;
extern int g_fe73f8;

typedef struct {
	unsigned char material : 6;
	unsigned char upright : 1;
	unsigned char visible : 1;
} D3_FACE_FLAGS;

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
