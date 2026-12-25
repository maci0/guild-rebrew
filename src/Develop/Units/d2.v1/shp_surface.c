/* clang-format off */

#if !defined(REBREW_GOLD)
#define d2_DrawBankSpriteScaled d2_DrawBankSpriteScaled_in_header
#define d2_SetQuadAlpha d2_SetQuadAlpha_in_header
#define d2_SetQuadVertexColor d2_SetQuadVertexColor_in_header
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/Units/d2.v1/d2_surface_record.h"
#include <math.h>
#endif
#include <stdio.h>

#if !defined(REBREW_GOLD)
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/render_quad.h"
#endif

#if !defined(REBREW_GOLD)
#undef d2_DrawBankSpriteScaled
#undef d2_SetQuadAlpha
#undef d2_SetQuadVertexColor
#endif
/* clang-format on */

#if !defined(REBREW_GOLD)
#define MINR(a, b) ((b) < (a) ? (b) : (a))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define LEVEL(c) ((unsigned char) MAX(MINR((c) * 1.25, 255.0), 16.0))
#endif

#if !defined(REBREW_GOLD)
typedef struct {
	int left, top, right, bottom;
} SHAPE_PACK_RECT;

typedef struct {
	int word[6];
} SHAPE_PACK_HDR;

/* One texture part of a shape: its corner in the surface and the surface. */
typedef struct {
	float u;
	float v;
	D2_SURFACE_RECORD* surface;
} SHAPE_PACK_TEXTURE;

#endif
#pragma pack(push, 1)

#if !defined(REBREW_GOLD)
/* Shape-bank/list prefixes used below; packed for native widths. */
typedef struct {
	unsigned int kind;
	unsigned short count;
	unsigned short width;
	unsigned short height;
	char pad_a[0xa];
	unsigned char f_14;
	char pad_15;
	unsigned short f_16;
	int shapes;
	int use_dxt5;
} D2_SHAPE_BANK;

typedef struct {
	char pad_0[9];
	unsigned char kind;
	char pad_a[0x20];
	unsigned short count;
	unsigned short width;
	unsigned short height;
	char pad_30[0x12];
	unsigned char f_42;
	unsigned short f_43;
} D2_SHAPE_LIST;

typedef struct {
	char pad_0[4];
	unsigned short f_4;
	unsigned short f_6;
	unsigned short f_8;
	unsigned short f_a;
} D2_SHAPE_DIMS;

#endif
#pragma pack(pop)

#if !defined(REBREW_GOLD)
typedef struct Surface {
	char pad0[0x10];
	int pitch;
	char pad14[0x1c - 0x14];
	unsigned int* bits;
} Surface;

/* SIZE 0x20 */
typedef struct Run {
	unsigned int skip;
	unsigned int count;
	unsigned char rgb[1];
} Run;

typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;

typedef struct {
	char pad0[0x48];
	int refs;
} D2_SHAPE_SURFACE;

typedef struct {
	char pad0[0x24];
	int count;
	D2_SHAPE_SURFACE** items;
} D2_SHAPE_NODE;

typedef struct {
	char pad0[0x4];
	unsigned short count;
	char pad6[0x12];
	D2_SHAPE_NODE** nodes;
} D2_SHAPE_BANK_d2_AppendShapeNode;

typedef struct Item {
	char pad0[0x48];
	int refs;
	int size;
} Item;

/* SIZE 0x50 */
typedef struct Group {
	char pad0[0x24];
	int count;
	Item** items;
	int pad2c;
	void* extra;
} Group;

typedef struct {
	char pad0[0x4];
	unsigned short count;
	char pad6[0x12];
	void** nodes;
} D2_ANIM_TRACK_LIST;

typedef struct TexDesc {
	int pad0;
	int w;
	int h;
	int rest[7];
	int fmt;
	int rest2[0xc];
} TexDesc;

/* SIZE 0x5c */
typedef struct Tex {
	char pad0[0x24];
	void* surf;
	char pad28[0x4c - 0x28];
	int bytes;
} Tex;

typedef struct Img {
	char pad0[0x28];
	int fmt;
} Img;

typedef struct Tiles {
	short x;
	short w;
	short y;
	short h;
	char pad8[0x28 - 8];
	Tex** tex;
	int pad2c;
	int* hdr;
	int tile;
} Tiles;

typedef struct Vtx {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	float u;
	float v;
} Vtx;

typedef struct Tex_d2_BuildQuadVertices {
	char pad0[0x20];
	int handle;
	char pad24[0x54 - 0x24];
	int size;
} Tex_d2_BuildQuadVertices;

typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	float u;
	float v;
} D2_QUAD_VERTEX;

typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	float u;
	float v;
} D2_VERTEX;

typedef struct {
	D2_VERTEX v[6];
	int tex;
} D2_QUAD;

typedef struct {
	char pad_0[0x20];
	int handle;
	char pad_24[0x54 - 0x24];
	int size;
} D2_TEX;

typedef struct {
	unsigned short field_0;
	unsigned short tile;
	char pad_4[0x24 - 4];
	int count;
	int** lists;
	int count2;
	int* cells;
	int size;
} D2_SPRITE;

typedef struct {
	float u;
	float v;
	D2_TEX* tex;
} D2_SPRITE_CELL;

typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} Rect47bf;

typedef int(__stdcall* D2_QUAD_VB_FN)(void*, int, int, int, int, int);

typedef int(__stdcall* f)(void*);

typedef int(__stdcall* Shader47c4e0Fn)(D3D_DEVICE_VIEW*, int);

typedef int(__stdcall* Stream47c4e0Fn)(D3D_DEVICE_VIEW*, int, int, int);

typedef int(__stdcall* D2_SET_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, int);

typedef int(__stdcall* D2_SET_STREAM_SOURCE_FN)(D3D_DEVICE_VIEW*, int, int, int);

typedef struct Device Device;

typedef struct Snd Snd;

typedef struct {
	char p0[0x14];
	int(__stdcall* Draw)(Snd*, int, void*);
	int(__stdcall* Release)(Snd*);
} SndVtbl;

typedef struct {
	char p0[0x2c];
	int(__stdcall* Lock)(Device*, unsigned int, unsigned int, void*, unsigned int);
	int(__stdcall* Unlock)(Device*);
	char p34[0x88 - 0x34];
	int(__stdcall* Begin)(Device*);
	int(__stdcall* End)(Device*);
	char p90[0x38];
	int(__stdcall* SetRenderState)(Device*, int, int);
	char pcc[0x28];
	int(__stdcall* SelectBank)(Device*, int, int);
	char pf8[0x20];
	int(__stdcall* SelectSample)(Device*, int, int, int);
} DevVtbl;

struct Device {
	DevVtbl* vtbl;
};

struct Snd {
	SndVtbl* vtbl;
};

/* the 0xa8 byte prefix copied per entry */
typedef struct {
	char p0[0xa8];
} BankData;

/* sample descriptor filled for one draw call */
typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
} Sample;

/* SIZE 0x1c */
typedef struct {
	float x;
	float y;
	float z;
	float w;
	int color;
	float u;
	float v;
} Vert;

/* SIZE 0xa8 */
typedef struct {
	Vert v[6];
} Verts;

/* SIZE 0xac */
typedef struct {
	Verts vs;
	int pad;
} Quad;

typedef struct VB VB;

typedef struct {
	char p0[0x2c];
	int(__stdcall* Lock)(VB*, int, int, void**, int);
	int(__stdcall* Unlock)(VB*);
} VBVtbl;

struct VB {
	VBVtbl* vtbl;
};

typedef int(__stdcall* D3D_SCENE_FN)(D3D_DEVICE_VIEW*);

typedef int(__stdcall* D3D_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, int);

typedef int(__stdcall* D3D_DRAW_FN)(D3D_DEVICE_VIEW*, int, int, int);

typedef struct Tex_d2_DrawSurfaceQuad Tex_d2_DrawSurfaceQuad;

typedef struct {
	char p0[0x38];
	int(__stdcall* GetLevelDesc)(Tex_d2_DrawSurfaceQuad*, int, void*);
} TexVtbl;

struct Tex_d2_DrawSurfaceQuad {
	TexVtbl* vtbl;
};

/* SIZE 0x20 */
typedef struct {
	char pad0[0x18];
	int width;
	int height;
} TexDesc_d2_DrawSurfaceQuad;

typedef int(__stdcall* Scene47c9c0Fn)(D3D_DEVICE_VIEW*);

typedef int(__stdcall* Texture47c9c0Fn)(D3D_DEVICE_VIEW*, int, int);

typedef int(__stdcall* Draw47c9c0Fn)(D3D_DEVICE_VIEW*, int, int, int);

/* SIZE 0x1c */
typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_SET;

/* SIZE 0x1c */
typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_FRAME_SET;

/* SIZE 0x1c */
typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_BANK;

/* SIZE 0x1c */
typedef struct {
	char pad0[0x18];
	int* items;
} D2_HIGHLIGHT_SPRITE_SET;

typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_BANK_SET;

typedef struct Anim {
	void* seq;
	unsigned char frame;
	unsigned char b5;
	unsigned short w6;
	int looping;
	char running;
	char padd;
	short x;
	short y;
	short pad12;
} Anim;

typedef struct Tint {
	unsigned char level;                     /* 0x0 */
	unsigned char pad1;                      /* 0x1 */
	unsigned char pad2_0 : 1;                /* 0x2 bit 0 */
	unsigned char force_full_resolution : 1; /* 0x2 bit 1 */
	unsigned char pad2_hi : 6;               /* 0x2 bits 2-7 */
	unsigned char pad3;                      /* 0x3 */
} Tint;

#endif

#if !defined(REBREW_GOLD)
extern int d2_TextureSurfaceCount;
extern int d2_TextureMemoryBytes;
void ReportMessage(char*);
char* d2_CreateSurface(int*, int);
int d2_LockSurface(char*);
void d2_UpdateTextureBytes(char*);
void d2_ReleaseSurface(char*);
long __stdcall D3DXLoadSurfaceFromSurface(int, int, int*, int, int, int*, int, unsigned int);
extern RGB_COLOR shp_KeyColor;
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
void d2_ReadSurfacePixel(int, int, Tex*, RGB_COLOR*);
void d2_WriteSurfacePixel(int, int, unsigned char, unsigned char, unsigned char, Tex*);
void d2_SetQuadVertexColor(RENDER_QUAD* q, unsigned char r, unsigned char g, unsigned char b);
extern int tp_d2_QuadVertexBuffer;
extern int d2_QuadVertexBufferBound;
#endif

#if defined(REBREW_GOLD)
void d2_BlitShape(int a, int b, int c, void* shape);
#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x1c */
extern RGB_COLOR d2_ActiveTextColorRgb;
extern Anim_100e7a0 d2_AnimationSlots[0x30];
int d3_LoadOrReuseTexture(char* name, Tint tint, int flags, int control);
void d3_LoadTextureSurface(int texture);
int d2_GetBankEntry(char* p, int i);
RENDER_QUAD* d2_QueueTexturedQuad(int x, int y, int w, int h, int tex, Rect47bf* src);
RENDER_QUAD* d2_QueueClippedTexturedQuad(float u, float v, int w, int h, Tex_d2_BuildQuadVertices* tex, int x, int y);
int d2_FlushQueuedQuads(int idx, void* sndArg, char* src);
int d2_DrawSpriteFromSet(int x, int y, int unused, D2_SPRITE_SET* set, int idx);
#endif

#if !defined(REBREW_GOLD)
int d2_DefaultShapeSurfaceFmt = 25;
int d2_UseDxt5Textures = 1;
int d2_MaxTextureSize = 1024;
int d2_QueuedQuadCount = 0;
int d2_DrawDepthIndex = 0;
int d2_TextureSurfaceCount = 0;
int d2_TextureMemoryBytes = 0;
int tp_d2_QuadVertexBuffer = 0;
int d2_QuadVertexBufferBound = 0;
#endif

#if !defined(REBREW_GOLD)
/*
 * Number and size of the surfaces that hold shapeCount cells. Stands above
 * d2_BuildShapeBank so that the compiler sees that countOut does not escape.
 */
/* ADDRESS: GOLDTL 0x0047a570 */
/* ADDRESS: GOLDDETL 0x00469560 */
int d2_ComputeShapeSheetSizes(int shapeCount, int cellW, int cellH, int* countOut, int* sizesOut, int allowSplit)
{
	int tmp[8];
	int n;
	int size;
	int cols;
	int rows;
	int prod;
	int sheetCount;
	int extraSheets;

	unsigned int i;
	int k;

	if (cellW > cellH) {
		n = cellW;
	}
	else {
		n = cellH;
	}
	if (shapeCount > 1) {
		cols = (sqrt(shapeCount) + 1.0);
	}
	else {
		cols = shapeCount;
	}
	n = cols * n;
	i = n;
	size = 0;
	do {
		if (i <= 0) {
			break;
		}
		i >>= 1;
		size++;
	} while (size < 0x18);
	size--;
	if (size < 1) {
		size = 1;
	}
	size = 1 << size;
	if (size < n) {
		size += size;
	}
	if (d2_MaxTextureSize < size) {
		size = d2_MaxTextureSize;
	}
	if ((float) n / (float) size < 0.9f && size > 0x40 && allowSplit != 0 && size / 2 > cellW && size / 2 > cellH) {
		size >>= 1;
	}
	cols = size / cellW;
	cols = (1.0f > (float) cols + 0.5f ? 1.0f : (float) cols + 0.5f);
	rows = size / cellH;
	rows = (1.0f > (float) rows + 0.5f ? 1.0f : (float) rows + 0.5f);
	prod = cols * rows;
	sheetCount = shapeCount / prod < 1 ? 1 : shapeCount / prod;
	for (k = 0; k < sheetCount; k++) {
		sizesOut[k] = size;
	}
	if (sheetCount >= 1 && shapeCount % prod != 0 && shapeCount > prod && allowSplit != 0) {
		{
			int nested;

			d2_ComputeShapeSheetSizes(shapeCount % prod, cellW, cellH, &nested, tmp, 0);
			if (nested > 0) {
				extraSheets = nested;
				memcpy(&sizesOut[sheetCount], tmp, extraSheets * 4);
				sheetCount += extraSheets;
			}
		}
	}
	*countOut = sheetCount;
	return 1;
}

/* ADDRESS: GOLDTL 0x0047a710 */
/* ADDRESS: GOLDDETL 0x00469700 */
int d2_DrawShapeToArgbSurface(int x, int y, char* hdr, Surface* s)
{
	int* runs;
	int j;
	int k;
	unsigned int* out;
	unsigned char buf[0x1200];
	unsigned int* dst;
	Run* r;
	int n;
	int m;

	if (*(int*) (hdr + 0x26) != -1) {
		runs = (int*) (hdr + 0x32);
		r = (Run*) (hdr + 0x36);
		for (j = 0; j < *(unsigned short*) (hdr + 0xa); j++) {
			dst = s->bits + (j + y) * s->pitch + x;
			for (k = 0; k < *runs; k++) {
				for (m = 0; m < (int) (r->skip / 3); m++) {
					((unsigned char*) &dst[m])[3] = 0;
					buf[m * 4 + 2] = 0;
					buf[m * 4 + 1] = 0;
					buf[m * 4] = 0;
				}
				out = dst + r->skip / 3;
				n = r->count;
				for (m = 0; m < n; m++) {
					if ((r->count >= 4 && m == 0) || m == n - 1) {
						buf[m * 4 + 3] = 0xc0;
					}
					else {
						buf[m * 4 + 3] = 0xff;
					}
					{
						unsigned char* px;

						px = &r->rgb[m * 3];
						buf[m * 4 + 2] = LEVEL(px[0]);
						buf[m * 4 + 1] = LEVEL(px[1]);
						buf[m * 4] = LEVEL(px[2]);
					}
				}
				memcpy(out, buf, n * 4);
				dst = out + r->count;
				r = (Run*) ((unsigned char*) r + r->count * 3 + 8);
			}
			runs = (int*) r;
			r = (Run*) ((unsigned char*) r + 4);
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x0047a990 */
/* ADDRESS: GOLDDETL 0x00469980 */
unsigned int d2_BlitRgb24ShapeToSurface(int x, int y, char* shape, char* surface)
{
	u32* outputWordCursor;
	u16 pixelValue;
	u16* destinationPixel;
	int rowPixelCount;
	int* rowRunCounts;
	u16 words[0x480];
	u32* runData;
	int loopIndex;

	u16* destinationRow;

	int rowsRemaining;
	int runIndex;

	u8 colorByte0;
	u8 colorByte1;
	u8 colorByte2;
	int rowIndex;
	u8* sourceColorBytes;

	if (*(int*) (shape + 0x26) != -1) {
		runData = (u32*) (shape + 0x36);
		rowRunCounts = (int*) (shape + 0x32);
		rowIndex = 0;
		if (*(u16*) (shape + 10) > rowIndex) {
			do {
				runIndex = 0;
				destinationPixel = (u16*) (((D2_SURFACE_RECORD*) surface)->f_1c.s32 +
										   ((rowIndex + y) * ((D2_SURFACE_RECORD*) surface)->f_10 + x) * 2);
				if (*rowRunCounts > 0) {
					do {
						loopIndex = 0;
						if ((int) (*runData / 3) > 0) {
							do {
								*destinationPixel = 0;
								loopIndex += 1;
							} while (loopIndex < (int) (*runData / 3));
						}
						loopIndex = 0;
						outputWordCursor = (u32*) ((int) destinationPixel + ((*runData / 3) * 2));
						if ((int) runData[1] > 0) {
							sourceColorBytes = (u8*) ((int) runData + 10);
							do {
								colorByte0 = sourceColorBytes[-2];
								colorByte1 = sourceColorBytes[-1];
								sourceColorBytes[-2] = colorByte0 >> 3;
								colorByte2 = *sourceColorBytes;
								sourceColorBytes[-1] = colorByte1 >> 3;
								*sourceColorBytes = colorByte2 >> 3;
								pixelValue =
									(((u16) (sourceColorBytes[-2]) << 5 | (u16) (sourceColorBytes[-1])) << 5 |
									 (u16) (*sourceColorBytes));
								words[loopIndex] = pixelValue;
								if (!pixelValue) {
									words[loopIndex] = 0x421;
								}
								words[loopIndex] |= 0x8000;
								loopIndex += 1;
								sourceColorBytes = sourceColorBytes + 3;
							} while (loopIndex < (int) runData[1]);
						}
						memcpy(outputWordCursor, words, runData[1] * 2);
						destinationPixel = (u16*) ((int) outputWordCursor + runData[1] * 2);
						runData = (u32*) ((int) runData + runData[1] * 3 + 8);
						runIndex += 1;
					} while (runIndex < *rowRunCounts);
				}
				rowRunCounts = (int*) runData;
				runData = (u32*) (rowRunCounts + 1);
				rowIndex += 1;
			} while (rowIndex < (int) *(u16*) (shape + 10));
			return 1;
		}
		return 1;
	}
	rowIndex = 0;
	rowsRemaining = *(u16*) (shape + 10);
	rowIndex = *(u16*) (shape + 6);
	sourceColorBytes = (u8*) (((D2_SURFACE_RECORD*) surface)->f_10 * y + x);
	destinationRow = (u16*) (((D2_SURFACE_RECORD*) surface)->f_1c.s32 + (int) sourceColorBytes * 2);
	sourceColorBytes = (u8*) (shape + 0x32);
	while (rowsRemaining > 0) {
		if (rowIndex > 0) {
			rowPixelCount = rowIndex;
			do {
				if ((*sourceColorBytes) || (sourceColorBytes[1])) {
					colorByte0 = sourceColorBytes[1];
					colorByte1 = sourceColorBytes[2];
					colorByte2 = *sourceColorBytes;
					*sourceColorBytes = colorByte2 >> 3;
					sourceColorBytes[1] = colorByte0 >> 3;
					sourceColorBytes[2] = colorByte1 >> 3;
					pixelValue =
						(((u16) (*sourceColorBytes) << 5 | (u16) (sourceColorBytes[1])) << 5 |
						 (u16) (sourceColorBytes[2]));
					*destinationRow = pixelValue;
					if (!pixelValue) {
						*destinationRow = 0x421;
					}
					*destinationRow |= 0x8000;
				}
				destinationRow = destinationRow + 1;
				sourceColorBytes = sourceColorBytes + 3;
			} while (--rowPixelCount);
		}
		destinationRow = destinationRow + (((D2_SURFACE_RECORD*) surface)->f_10 - rowIndex);
		rowsRemaining--;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00469bc0 */
void* d2_AllocShapeBuffer(int wordCount, int entryCount, int unused)
{
	void* p;

	p = m_alloc(0x38, "shape");
	*(int*) ((char*) p + 0x24) = wordCount;
	*(int*) ((char*) p + 0x28) = (int) m_alloc(wordCount * 4, "shape_surf");
	*(int*) ((char*) p + 0x2c) = entryCount;
	*(int*) ((char*) p + 0x30) = (int) m_alloc(entryCount * 12, "shape_u_coords");
	return p;
}

/* SIZE 0x1c */
/* ADDRESS: GOLDTL 0x0047ac20 */
/* ADDRESS: GOLDDETL 0x00469c10 */
void d2_AppendShapeNode(D2_SHAPE_NODE* n, D2_SHAPE_BANK_d2_AppendShapeNode* l)
{
	int i;

	l->nodes[l->count] = n;
	for (i = 0; i < n->count; i++) {
		n->items[i]->refs++;
	}
	l->count++;
}

/* ADDRESS: GOLDTL 0x0047ac60 */
/* ADDRESS: GOLDDETL 0x00469c50 */
void d2_ReleaseSurfaceGroup(Group* surfaceGroup)
{
	int itemIndex;

	for (itemIndex = 0; itemIndex < surfaceGroup->count; itemIndex++) {
		surfaceGroup->items[itemIndex]->refs--;
		if (surfaceGroup->items[itemIndex]->refs <= 0) {
			d2_TextureMemoryBytes -= surfaceGroup->items[itemIndex]->size;
			d2_ReleaseSurface(surfaceGroup->items[itemIndex]);
			d2_TextureSurfaceCount--;
		}
	}
	m_FreeTracked(surfaceGroup->extra);
	surfaceGroup->extra = 0;
	m_FreeTracked(surfaceGroup->items);
	surfaceGroup->items = 0;
	m_FreeTracked(surfaceGroup);
}

/* ADDRESS: GOLDTL 0x0047acf0 */
/* ADDRESS: GOLDDETL 0x00469ce0 */
char* d2_BuildShapeBank(char* list)
{
	D2_SHAPE_LIST* src = (D2_SHAPE_LIST*) list;
	D2_SHAPE_BANK* bank;
	int sizes[0x20];
	char path[0x100];
	int hdr[0x17];
	SHAPE_PACK_RECT srcRect;
	SHAPE_PACK_RECT dstRect;
	D2_SURFACE_RECORD* surface;
	int flag = 0;
	int sheets;
	int i;
	int j;
	int k;
	int maxw;

	bank = (D2_SHAPE_BANK*) m_alloc(0x20, "plyshpbank");
	bank->kind = src->kind;
	bank->count = 0;
	bank->width = src->width;
	bank->height = src->height;
	bank->f_14 = src->f_42;
	bank->f_16 = src->f_43;
	bank->shapes = (int) m_alloc(src->count * 4, "plyshpshapes");
	if (bank->kind == 2) {
		bank->use_dxt5 = 0;
	}
	else {
		bank->use_dxt5 = 1;
	}
	maxw = -1;
	if (src->count > 1 && (src->width >= 0x80 || src->height >= 0x80)) {
		int minw;
		int minh;
		int maxh;

		minw = 0x800;
		maxw = -1;
		minh = 0x800;
		maxh = -1;
		for (i = 0; i < src->count; i++) {
			D2_SHAPE_DIMS* shape;
			int w;
			int h;

			shape = (D2_SHAPE_DIMS*) d2_GetShapeListEntry(list, i);
			w = shape->f_6;
			if (w > maxw) {
				maxw = w;
			}
			else if (w < minw) {
				minw = w;
			}
			h = shape->f_a;
			if (h > maxh) {
				maxh = h;
			}
			else if (h < minh) {
				minh = h;
			}
		}
		/* NOLINTNEXTLINE(bugprone-branch-clone): two stores keep the native stack slot order. */
		if ((float) maxw / (float) minw > 2.0f) {
			flag = 1;
		}
		else if ((float) maxh / (float) minh > 2.0f) {
			flag = 1;
		}
	}
	if ((int) bank->width > d2_MaxTextureSize || bank->width > 0x200) {
		flag = 1;
	}
	if (flag) {
		for (i = 0; i < src->count; i++) {
			D2_SHAPE_DIMS* shape;
			D2_SHAPE_ENTRY* node;
			int split;
			int sourceCols;
			int packed;
			int sz;
			int rows;
			int y;

			shape = (D2_SHAPE_DIMS*) d2_GetShapeListEntry(list, i);
			sz = d2_NextPowerOfTwo(shape->f_6 < shape->f_a ? shape->f_6 : shape->f_a);
			if (sz >= d2_MaxTextureSize) {
				sz = d2_MaxTextureSize;
			}
			if (sz < 0x40) {
				sz = 0x40;
			}
			sourceCols = (float) shape->f_6 / (float) sz + 0.99f;
			rows = (float) shape->f_a / (float) sz + 0.99f;
			sheets = rows * sourceCols;
			split = sheets;
			for (k = 0; k < sheets; k++) {
				sizes[k] = sz;
			}
			if (sheets >= 4) {
				int n = d2_MaxTextureSize;
				if (n > 0x200) {
					n = 0x200;
				}
				if (sz < n) {
					if (d2_ComputeShapeSheetSizes(sheets, sz, sz, &packed, sizes, 1)) {
						sheets = packed;
					}
				}
			}
			node = ((D2_SHAPE_ENTRY * (*)(int, int) ) d2_AllocShapeBuffer)(sheets, split);
			node->f_2.u16 = shape->f_6;
			node->f_6.u16 = shape->f_a;
			node->f_0.u16 = 0;
			node->f_4.u16 = 0;
			((SHAPE_PACK_TEXTURE*) node->f_30.p)[0].u = 0;
			((SHAPE_PACK_TEXTURE*) node->f_30.p)[0].v = 0;
			node->f_34.u32 = sz;
			memset(hdr, 0, sizeof(hdr));
			hdr[1] = sz > shape->f_6 ? sz : shape->f_6;
			hdr[2] = sz > shape->f_a ? sz : shape->f_a;
			hdr[0xa] = 0x15;
			surface = (D2_SURFACE_RECORD*) d2_CreateSurface(hdr, 0x20);
			d2_LockSurface((char*) surface);
			d2_DrawShapeToArgbSurface(0, 0, (char*) shape, (char*) surface);
			d2_UnlockSurface((char*) surface);
			y = 0;
			for (j = 0; j < sheets; j++) {
				D2_SURFACE_RECORD* surf;
				int n;

				memset(hdr, 0, sizeof(hdr));
				n = sizes[j];
				hdr[1] = n;
				hdr[2] = n;
				if (d2_UseDxt5Textures != 0) {
					hdr[0xa] = 0x35545844;
				}
				else {
					hdr[0xa] = d2_DefaultShapeSurfaceFmt;
				}
				surf = (D2_SURFACE_RECORD*) d2_CreateSurface(hdr, 0);
				srcRect.top = (j / sourceCols) * sz;
				srcRect.bottom = srcRect.top + sz;
				srcRect.left = (j % sourceCols) * sz;
				srcRect.right = srcRect.left + sz;
				if (split != sheets) {
					int cols = n / sz;
					int cells = cols * cols;

					for (k = 0; k < cells && y < split; y++, k++) {
						int left = (k % cols) * sz;
						int top = (k / cols) * sz;

						dstRect.left = left;
						dstRect.top = top;
						dstRect.right = left + sz;
						dstRect.bottom = top + sz;
						srcRect.top = (y / sourceCols) * sz;
						srcRect.bottom = srcRect.top + sz;
						srcRect.left = (y % sourceCols) * sz;
						srcRect.right = srcRect.left + sz;
						D3DXLoadSurfaceFromSurface(
							surf->f_24.s32,
							0,
							(int*) &dstRect,
							surface->f_24.s32,
							0,
							(int*) &srcRect,
							-1,
							0xff000000
						);
						((SHAPE_PACK_TEXTURE*) node->f_30.p)[y].u = (float) left / (float) surf->f_54;
						((SHAPE_PACK_TEXTURE*) node->f_30.p)[y].v = (float) top / (float) surf->f_58;
						((SHAPE_PACK_TEXTURE*) node->f_30.p)[y].surface = surf;
					}
				}
				else {
					D3DXLoadSurfaceFromSurface(
						surf->f_24.s32,
						0,
						0,
						surface->f_24.s32,
						0,
						(int*) &srcRect,
						-1,
						0xff000000
					);
					((SHAPE_PACK_TEXTURE*) node->f_30.p)[j].u = 0;
					((SHAPE_PACK_TEXTURE*) node->f_30.p)[j].v = 0;
					((SHAPE_PACK_TEXTURE*) node->f_30.p)[j].surface = surf;
				}
				node->f_28.ip[j] = (int) surf;
				d2_UpdateTextureBytes((char*) surf);
				d2_TextureMemoryBytes += surf->f_4c;
				d2_TextureSurfaceCount++;
			}
			d2_AppendShapeNode((char*) node, (char*) bank);
			for (k = 0; k < node->f_2c; k++) {
				if (((SHAPE_PACK_TEXTURE*) node->f_30.p)[k].surface == 0) {
					__asm {
						int 3 ; breakpoint trap
					}
				}
			}
			d2_ReleaseSurface((char*) surface);
		}
	}
	else {
		int x;

		if (!d2_ComputeShapeSheetSizes(src->count, bank->width, bank->height, &sheets, sizes, 1)) {
			m_FreeTracked(bank);
			return 0;
		}
		x = 0;
		for (i = 0; i < sheets; i++) {
			int sz;

			memset(hdr, 0, sizeof(hdr));
			sz = sizes[i];
			hdr[0xa] = d2_DefaultShapeSurfaceFmt;
			hdr[1] = sz;
			hdr[2] = sz;
			surface = (D2_SURFACE_RECORD*) d2_CreateSurface(hdr, 0);
			d2_TextureSurfaceCount++;
			if (surface == 0) {
				m_FreeTracked(bank);
				return 0;
			}
			if (d2_LockSurface((char*) surface) != 0) {
				int cols = sz / bank->width;
				int rows = sz / bank->height;
				int cells = rows * cols;
				int firstShape;

				for (j = 0, firstShape = x; j < cells && x < src->count; x++, j++) {
					D2_SHAPE_DIMS* shape;
					D2_SHAPE_ENTRY* node;
					int left = bank->width * (j % cols);
					int top = bank->height * (j / cols);

					shape = (D2_SHAPE_DIMS*) d2_GetShapeListEntry(list, x);
					if (d2_DefaultShapeSurfaceFmt == 0x15) {
						d2_DrawShapeToArgbSurface(left, top, (char*) shape, (char*) surface);
					}
					else if (d2_DefaultShapeSurfaceFmt == 0x19) {
						d2_BlitRgb24ShapeToSurface(left, top, (char*) shape, (char*) surface);
					}
					node = ((D2_SHAPE_ENTRY * (*)(int, int) ) d2_AllocShapeBuffer)(1, 1);
					node->f_0.u16 = shape->f_4;
					node->f_2.u16 = shape->f_6;
					node->f_4.u16 = shape->f_8;
					node->f_6.u16 = shape->f_a;
					*(SHAPE_PACK_HDR*) ((char*) node + 9) = *(SHAPE_PACK_HDR*) ((char*) shape + 0xe);
					*node->f_28.ip = (int) surface;
					((SHAPE_PACK_TEXTURE*) node->f_30.p)[0].u = (float) left / (float) sz;
					((SHAPE_PACK_TEXTURE*) node->f_30.p)[0].v = (float) top / (float) sz;
					((SHAPE_PACK_TEXTURE*) node->f_30.p)[0].surface = surface;
					node->f_34.u32 = shape->f_6;
					d2_AppendShapeNode((char*) node, (char*) bank);
				}
				d2_UnlockSurface((char*) surface);
				sprintf(path, "d:\\develop\\d2_test\\textures\\surf%02i.bmp", d2_TextureSurfaceCount);
				if (d2_UseDxt5Textures != 0 && bank->use_dxt5 != 0) {
					D2_SURFACE_RECORD* base;

					memset(hdr, 0, sizeof(hdr));
					hdr[1] = surface->f_4;
					hdr[2] = surface->f_8;
					hdr[0xa] = 0x35545844;
					base = (D2_SURFACE_RECORD*) d2_CreateSurface(hdr, 0);
					D3DXLoadSurfaceFromSurface(base->f_24.s32, 0, 0, surface->f_24.s32, 0, 0, -1, 0xff000000);
					for (k = firstShape; k < x; k++) {
						D2_SHAPE_ENTRY* entry = d2_GetBankEntry((char*) bank, k);

						*entry->f_28.ip = (int) base;
						(*(int*) (*entry->f_28.ip + 0x48))++;
					}
					d2_ReleaseSurface((char*) surface);
					d2_UpdateTextureBytes((char*) base);
					d2_TextureMemoryBytes += base->f_4c;
				}
				else {
					d2_TextureMemoryBytes += surface->f_4c;
				}
			}
		}
	}
	if (bank->count != src->count) {
		__asm {
			int 3 ; breakpoint trap
		}
		ReportMessage("Invalid shapebank created...");
	}
	return (char*) bank;
}

/* SIZE 0x1c */
/* ADDRESS: GOLDTL 0x0047b5d0 */
/* ADDRESS: GOLDDETL 0x0046a5c0 */
void d2_FreeAnimTrackList(D2_ANIM_TRACK_LIST* l)
{
	int i;

	for (i = 0; i < l->count; i++) {
		d2_ReleaseSurfaceGroup(l->nodes[i], l);
	}
	m_FreeTracked(l->nodes);
	l->nodes = 0;
	m_FreeTracked(l);
}

/* ADDRESS: GOLDTL 0x0047b620 */
/* ADDRESS: GOLDDETL 0x0046a610 */
int d2_GetBankEntry(char* p, int i)
{
	if (i >= *(unsigned short*) (p + 4)) {
		return 0;
	}
	return *(int*) (*(int*) (p + 0x18) + i * 4);
}

/* ADDRESS: GOLDTL 0x0047b640 */
/* ADDRESS: GOLDDETL 0x0046a630 */
Tiles* d2_CreateTiledSurface(int x, int y, int w, int h, Img* img, int size)
{
	TexDesc d;
	Tiles* res;
	Tex* t;
	Tex* t2;
	int tile;
	int cols;
	int rows;
	int cells;
	int i;
	int px_x;
	int px_y;

	tile = w < h ? w : h;
	if (size) {
		tile = size;
	}
	if (tile >= d2_MaxTextureSize) {
		tile = d2_MaxTextureSize;
	}
	cols = (w / (float) tile + 0.99f);
	rows = (h / (float) tile + 0.99f);
	cells = cols * rows;
	res = ((Tiles * (*)(int, int) ) d2_AllocShapeBuffer)(cells, cells);
	res->w = w;
	res->h = h;
	res->x = 0;
	res->y = 0;
	res->hdr[0] = 0;
	res->hdr[1] = 0;
	res->tile = tile;
	for (i = 0; i < cells; i++) {
		memset(&d, 0, sizeof(d));
		d.w = tile;
		d.h = tile;
		d.fmt = img->fmt;
		t = d2_CreateSurface(&d, 0);
		d2_TextureSurfaceCount++;
		d2_BlitSurfaceToSurface(i % cols * tile + x, i / cols * tile + y, tile, tile, img, 0, 0, t);
		if (shp_KeyColor.r || shp_KeyColor.g || shp_KeyColor.b) {
			RGB_COLOR px;

			d2_LockSurface(t);
			for (px_y = 0; px_y < tile; px_y++) {
				for (px_x = 0; px_x < tile; px_x++) {
					d2_ReadSurfacePixel(px_x, px_y, t, &px);
					if (px.r == shp_KeyColor.r && px.g == shp_KeyColor.g && px.b == shp_KeyColor.b) {
						d2_WriteSurfacePixel(px_x, px_y, 0, 0, 0, t);
					}
				}
			}
			d2_UnlockSurface(t);
		}
		memset(&d, 0, sizeof(d));
		d.w = tile;
		d.h = tile;
		if (d2_UseDxt5Textures) {
			d.fmt = 0x35545844;
		}
		else {
			d.fmt = d2_DefaultShapeSurfaceFmt;
		}
		t2 = d2_CreateSurface(&d, 0);
		D3DXLoadSurfaceFromSurface(t2->surf, 0, 0, t->surf, 0, 0, -1, 0xff000000);
		d2_ReleaseSurface(t);
		d2_UpdateTextureBytes(t2);
		d2_TextureMemoryBytes += t2->bytes;
		res->tex[i] = t2;
	}
	return res;
}

/* SIZE 0x1c */
/* ADDRESS: GOLDTL 0x0047b8b0 */
/* ADDRESS: GOLDDETL 0x0046a8a0 */
int d2_BuildQuadVertices(int x, int y, int w, int h, Vtx* v)
{
	v[0].x = (x - 0.5f);
	v[0].y = (y - 0.5f);
	v[0].z = 0.0f;
	v[0].rhw = 1.0f;
	v[0].color = 0xffffffff;
	v[0].u = 0.0f;
	v[0].v = 0.0f;
	v[1].x = (w + (x - 0.5f));
	v[1].y = (y - 0.5f);
	v[1].z = 0.0f;
	v[1].rhw = 1.0f;
	v[1].color = 0xffffffff;
	v[1].u = 1.0f;
	v[1].v = 0.0f;
	v[2].x = (x - 0.5f);
	v[2].y = (h + (y - 0.5f));
	v[2].z = 0.0f;
	v[2].rhw = 1.0f;
	v[2].color = 0xffffffff;
	v[2].u = 0.0f;
	v[2].v = 1.0f;
	v[3].x = (w + (x - 0.5f));
	v[3].y = (y - 0.5f);
	v[3].z = 0.0f;
	v[3].rhw = 1.0f;
	v[3].color = 0xffffffff;
	v[3].u = 1.0f;
	v[3].v = 0.0f;
	v[4].x = (w + (x - 0.5f));
	v[4].y = (h + (y - 0.5f));
	v[4].z = 0.0f;
	v[4].rhw = 1.0f;
	v[4].color = 0xffffffff;
	v[4].u = 1.0f;
	v[4].v = 1.0f;
	v[5].x = (x - 0.5f);
	v[5].y = (h + (y - 0.5f));
	v[5].z = 0.0f;
	v[5].rhw = 1.0f;
	v[5].color = 0xffffffff;
	v[5].u = 0.0f;
	v[5].v = 1.0f;
	return 1;
}

/* ADDRESS: GOLDTL 0x0047b9a0 */
/* ADDRESS: GOLDDETL 0x0046a990 */
void d2_SetQuadVertexColor(RENDER_QUAD* q, unsigned char r, unsigned char g, unsigned char b)
{
	int i;

	for (i = 0; i < 6; i++) {
		q->v[i].color = 0xff000000 | (r << 16) | (g << 8) | b;
	}
}

/* SIZE 0x1c */
/* ADDRESS: GOLDTL 0x0047b9f0 */
/* ADDRESS: GOLDDETL 0x0046a9e0 */
void d2_SetQuadAlpha(D2_QUAD_VERTEX* verts, unsigned char alpha)
{
	int i;

	for (i = 0; i < 6; i++) {
		verts[i].color &= 0xffffff;
		verts[i].color |= alpha << 24;
	}
}

/* ADDRESS: GOLDTL 0x0047ba20 */
/* ADDRESS: GOLDDETL 0x0046aa10 */
int d2_QueueScaledQuad(int x, int y, D2_SHAPE_ENTRY* image, float scale)
{
	float ox;
	int w;
	float oy;
	int h;
	int tw;
	float term;
	float z;
	float rhw;
	float fw;
	float fh;
	RENDER_QUAD* rec;

	rec = 0;
	ox = 0.0f;
	oy = 0.0f;
	if (image != 0) {
		w = image->f_2.u16;
		h = image->f_6.u16;

		if (d2_QueuedQuadCount >= 0x400) {
			d2_FlushQueuedQuads(0, 0, 0);
			if (d2_QueuedQuadCount >= 0x400) {
				return 0;
			}
		}

		rec = &d2_QueuedQuads[d2_QueuedQuadCount];

		if ((float) w * scale + (float) x < (float) d2_ClipLeft || x > d2_ClipRight ||
			(float) h * scale + (float) y < (float) d2_ClipTop || y > d2_ClipBottom) {
			return 0;
		}

		if (x < d2_ClipLeft) {
			ox = (float) (d2_ClipLeft - x);
			x = d2_ClipLeft;
			w = (int) ((float) image->f_2.u16 - ox);
		}

		if (y < d2_ClipTop) {
			oy = (float) (d2_ClipTop - y);
			y = d2_ClipTop;
			h = (int) ((float) image->f_6.u16 - oy);
		}

		if ((float) w * scale + (float) x > (float) d2_ClipRight) {
			w = d2_ClipRight - x;
		}

		if ((float) h * scale + (float) y > (float) d2_ClipBottom) {
			h = (int) ((float) (d2_ClipBottom - y) / scale);
		}

		if (w <= 0 || h <= 0 ||
			d2_BuildQuadVertices(
				x,
				y,
				(int) ((float) w * scale + 0.5f),
				(int) ((float) h * scale + 0.5f),
				(Vtx*) rec
			) == 0) {
			return 0;
		}

		rec->tex = ((int*) *image->f_28.ip)[8];
		tw = ((int*) *image->f_28.ip)[1];

		ox = ox / (float) tw;
		oy = oy / (float) tw;

		term = (float) d2_DrawDepthIndex * 0.001f;
		z = 1.0f - term;
		rec->v[0].z = z;
		rhw = term + 0.01f;
		rec->v[0].rhw = rhw;
		rec->v[0].u = ox + *(float*) image->f_30.ip;
		rec->v[0].v = oy + ((float*) image->f_30.ip)[1];

		rec->v[1].z = z;
		rec->v[1].rhw = rhw;
		fw = (float) w / (float) tw;
		rec->v[1].u = ox + (fw + *(float*) image->f_30.ip);
		rec->v[1].v = oy + ((float*) image->f_30.ip)[1];

		rec->v[2].z = z;
		rec->v[2].rhw = rhw;
		rec->v[2].u = ox + *(float*) image->f_30.ip;
		fh = (float) h / (float) tw;
		rec->v[2].v = fh + ((float*) image->f_30.ip)[1] + oy;

		rec->v[3].z = z;
		rec->v[3].rhw = rhw;
		rec->v[3].u = fw + *(float*) image->f_30.ip + ox;
		rec->v[3].v = oy + ((float*) image->f_30.ip)[1];

		rec->v[4].z = z;
		rec->v[4].rhw = rhw;
		rec->v[4].u = fw + *(float*) image->f_30.ip + ox;
		rec->v[4].v = fh + ((float*) image->f_30.ip)[1] + oy;

		rec->v[5].z = z;
		rec->v[5].rhw = rhw;
		rec->v[5].u = ox + *(float*) image->f_30.ip;
		rec->v[5].v = fh + ((float*) image->f_30.ip)[1] + oy;

		d2_SetQuadVertexColor(rec, 200, 200, 200);

		d2_QueuedQuadCount++;
		d2_DrawDepthIndex++;
	}

	return (int) rec;
}

/* ADDRESS: GOLDTL 0x0047bdd0 */
int d2_DrawTintedSprite(int x, int y, D2_SPRITE* sprite, float scale, unsigned char r, unsigned char g, unsigned char b)
{
	D2_QUAD* q;
	int tile;
	int whole;
	int count;
	int i;
	int n;
	int off;

	count = sprite->count;
	if (count == 1 && sprite->count2 == 1) {
		q = (D2_QUAD*) d2_QueueScaledQuad(x, y, (char*) sprite, scale);
		if (q) {
			d2_SetQuadVertexColor(q, r, g, b);
			return (int) q;
		}
	}
	else {
		whole = sprite->size;
		if (whole >= *(int*) ((char*) *sprite->lists + 4)) {
			tile = *(int*) ((char*) *sprite->lists + 4);
			n = ((float) sprite->tile / (float) tile + 0.99f);
			i = 0;
			if (count > 0) {
				do {
					q = d2_QueueTexturedQuad(
						(i % n) * tile + x,
						(i / n) * tile + y,
						tile,
						tile,
						*(int*) ((char*) sprite->lists[i] + 0x20),
						0
					);
					if (q) {
						d2_SetQuadVertexColor(q, r, g, b);
					}
					i++;
				} while (i < sprite->count);
				return (int) q;
			}
			goto ret_y;
		}
		else {
			n = ((float) sprite->tile / (float) whole + 0.99f);
			i = 0;
			if (sprite->count2 > 0) {
				off = 0;
				do {
					q = d2_QueueClippedTexturedQuad(
						((D2_SPRITE_CELL*) ((char*) sprite->cells + off))->u,
						((D2_SPRITE_CELL*) ((char*) sprite->cells + off))->v,
						sprite->size,
						sprite->size,
						((D2_SPRITE_CELL*) ((char*) sprite->cells + off))->tex,
						(i % n) * sprite->size + x,
						(i / n) * sprite->size + y
					);
					if (q) {
						d2_SetQuadVertexColor(q, r, g, b);
					}
					i++;
					off += 0xc;
				} while (i < sprite->count2);
			}
			else {
			ret_y:
				return y;
			}
		}
	}
	return (int) q;
}

/* ADDRESS: GOLDDETL 0x0046af70 */
RENDER_QUAD* d2_QueueTexturedQuad(int x, int y, int w, int h, int tex, Rect47bf* src)
{
	int cw;
	int ch;
	float fu;
	float fv;
	int rw;
	int rh;
	float u0;
	float v0;
	float u1;
	float v1;
	float depth;
	int i;
	int quadIndex;
	RENDER_QUAD* quad;

	fu = 0.0f;
	fv = 0.0f;
	cw = w;
	ch = h;
	if (src == 0) {
		rw = w;
		rh = h;
	}
	else {
		rw = src->right - src->left;
		rh = src->bottom - src->top;
	}
	quadIndex = d2_QueuedQuadCount;
	if (quadIndex >= 0x400) {
		d2_FlushQueuedQuads(0, 0, 0);
		quadIndex = d2_QueuedQuadCount;
		if (quadIndex >= 0x400) {
			return 0;
		}
	}
	if (x + w < d2_ClipLeft || x > d2_ClipRight || y + h < d2_ClipTop || y > d2_ClipBottom) {
		return 0;
	}
	if (x < d2_ClipLeft) {
		fu = (d2_ClipLeft - x);
		x = d2_ClipLeft;
		cw = (w - fu);
	}
	if (y < d2_ClipTop) {
		fv = (d2_ClipTop - y);
		y = d2_ClipTop;
		ch = (h - fv);
	}
	if (cw + x > d2_ClipRight) {
		cw = d2_ClipRight - x;
	}
	if (ch + y > d2_ClipBottom) {
		ch = d2_ClipBottom - y;
	}
	quad = &d2_QueuedQuads[quadIndex];
	if (d2_BuildQuadVertices(x, y, cw, ch, quad) == 0) {
		return 0;
	}
	quad->tex = tex;
	u0 = fu / w;
	v0 = fv / h;
	quad->v[0].u = u0;
	quad->v[0].v = v0;
	u1 = (float) cw / rw + u0;
	quad->v[1].u = u1;
	quad->v[1].v = v0;
	quad->v[2].u = u0;
	v1 = (float) ch / rh + v0;
	quad->v[2].v = v1;
	quad->v[3].u = u1;
	quad->v[3].v = v0;
	quad->v[4].u = u1;
	quad->v[4].v = v1;
	quad->v[5].u = u0;
	quad->v[5].v = v1;
	depth = d2_DrawDepthIndex * 0.001f;
	for (i = 0; i < 6; i++) {
		quad->v[i].z = 1.0f - depth;
		quad->v[i].rhw = depth + 0.01f;
	}
	d2_QueuedQuadCount = quadIndex + 1;
	d2_DrawDepthIndex++;
	d2_SetQuadVertexColor(quad, 200, 200, 200);
	return quad;
}

/* ADDRESS: GOLDTL 0x0047c1f0 */
/* ADDRESS: GOLDDETL 0x0046b1e0 */
RENDER_QUAD* d2_QueueClippedTexturedQuad(float u, float v, int w, int h, Tex_d2_BuildQuadVertices* tex, int x, int y)
{
	int cw;
	int ch;
	float du;
	float dv;
	int tw;
	int th;
	float z;
	float rhw;
	RENDER_QUAD* q;
	int i;

	du = 0.0f;
	dv = 0.0f;
	cw = w;
	ch = h;
	tw = tex->size;
	th = tex->size;
	if (d2_QueuedQuadCount >= 0x400) {
		return 0;
	}
	if (x + w < d2_ClipLeft || x > d2_ClipRight || y + h < d2_ClipTop || y > d2_ClipBottom) {
		return 0;
	}
	if (x < d2_ClipLeft) {
		du = (d2_ClipLeft - x);
		x = d2_ClipLeft;
		cw = (w - du);
	}
	if (y < d2_ClipTop) {
		dv = (d2_ClipTop - y);
		y = d2_ClipTop;
		ch = (h - dv);
	}
	if (x + cw > d2_ClipRight) {
		cw = d2_ClipRight - x;
	}
	if (ch + y > d2_ClipBottom) {
		ch = d2_ClipBottom - y;
	}
	q = &d2_QueuedQuads[d2_QueuedQuadCount];
	if (d2_BuildQuadVertices(x, y, cw, ch, (Vtx*) q) == 0) {
		return 0;
	}
	du = du / w;
	q->tex = tex->handle;
	dv = dv / h;
	q->v[0].u = du + u;
	q->v[0].v = dv + v;
	q->v[1].u = (float) cw / tw + du + u;
	q->v[1].v = q->v[0].v;
	q->v[2].u = q->v[0].u;
	q->v[2].v = (float) ch / th + dv + v;
	q->v[3].u = q->v[1].u;
	q->v[3].v = q->v[0].v;
	q->v[4].u = q->v[1].u;
	q->v[4].v = q->v[2].v;
	q->v[5].u = q->v[0].u;
	q->v[5].v = q->v[2].v;
	z = 1.0f - d2_DrawDepthIndex * 0.001f;
	rhw = d2_DrawDepthIndex * 0.001f + 0.01f;
	for (i = 0; i < 6; i++) {
		q->v[i].z = z;
		q->v[i].rhw = rhw;
	}
	d2_QueuedQuadCount++;
	d2_DrawDepthIndex++;
	d2_SetQuadVertexColor(q, 200, 200, 200);
	return q;
}

/* ADDRESS: GOLDDETL 0x0046b440 */
int d2_CreateQuadVertexBuffer(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	return ((D2_QUAD_VB_FN) ((int*) *(int*)
								 obj)[0x5c / 4])(obj, 0x2a000, 0x228, 0x144, 0, (int) &tp_d2_QuadVertexBuffer) >= 0;
}

/* ADDRESS: GOLDDETL 0x0046b470 */
int d2_ReleaseQuadVertexBuffer(void)
{
	return (*(f) ((int*) *(int*) tp_d2_QuadVertexBuffer)[2])(*(void**) &tp_d2_QuadVertexBuffer) == 0;
}

/* ADDRESS: GOLDDETL 0x0046b490 */
int d2_InitQuadVertexBuffer(void)
{
	d2_CreateQuadVertexBuffer();
	return 1;
}

/* ADDRESS: GOLDTL 0x0047c4b0 */
/* ADDRESS: GOLDDETL 0x0046b4a0 */
int d2_DestroyQuadVertexBuffer(void)
{
	return d2_ReleaseQuadVertexBuffer();
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0047c4c0 */
int d2_CompareRenderQuadTex(const void* a, const void* b)
{
	return *(int*) ((char*) b + 0xa8) - *(int*) ((char*) a + 0xa8);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0047c4e0 */
/* ADDRESS: GOLDDETL 0x0046b4b0 */
void d2_BindQuadVertexBuffer(void)
{
	if (d2_QuadVertexBufferBound == 0) {
		((Stream47c4e0Fn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
							   ->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, tp_d2_QuadVertexBuffer, 0x1c);
		((Shader47c4e0Fn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x130 / 4])(
			(d3_Direct3DDevice8),
			0x144
		);
		d2_QuadVertexBufferBound = 1;
	}
}

/* ADDRESS: GOLDTL 0x0047c520 */
/* ADDRESS: GOLDDETL 0x0046b4f0 */
void d2_ResetQuadDeviceState(void)
{
	if (d2_QuadVertexBufferBound != 0) {
		((D2_SET_STREAM_SOURCE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
										->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, 0, 0);
		((D2_SET_TEXTURE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(
			(d3_Direct3DDevice8),
			0,
			0
		);
		d2_QuadVertexBufferBound = 0;
	}
}

/* ADDRESS: GOLDTL 0x0047c560 */
/* ADDRESS: GOLDDETL 0x0046b530 */
int d2_FlushQueuedQuads(int idx, void* sndArg, char* src)
{
	Snd* snd = (Snd*) sndArg;
	int out;
	int count;
	int i;
	int id;
	RENDER_QUAD* rec;
	BankData* data;
	RENDER_QUAD* p;
	Sample s;

	if ((((Device*) tp_d2_QuadVertexBuffer))
			->vtbl->Lock(((Device*) tp_d2_QuadVertexBuffer), 0, d2_QueuedQuadCount * 0x18 - idx * 0x18, &out, 0x2000) <
		0) {
		return 0;
	}
	data = (BankData*) out;
	rec = &d2_QueuedQuads[idx];
	for (i = idx; i < d2_QueuedQuadCount; i++) {
		*data = *(BankData*) rec;
		rec++;
		data++;
	}
	(((Device*) tp_d2_QuadVertexBuffer))->vtbl->Unlock(((Device*) tp_d2_QuadVertexBuffer));
	d2_BindQuadVertexBuffer();
	((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState(((Device*) d3_Direct3DDevice8), 7, 0);
	((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState(((Device*) d3_Direct3DDevice8), 0x88, 0);
	((void (*)(int, int, int, int, int)) d3_SetRenderMaterialState)(0xff, 0, 0, 1, 1);
	if (d2_QueuedQuadCount != 0) {
		if (snd != 0) {
			s.f0 = 0;
			s.f4 = 0;
			s.f14 = 0x3f800000;
			s.f8 = *(int*) (src + 0x54);
			s.fc = *(int*) (src + 0x58);
			s.f10 = 0;
			if (snd->vtbl->Draw(snd, *(int*) (src + 0x24), &s) < 0) {
				goto done;
			}
			((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState(((Device*) d3_Direct3DDevice8), 7, 0);
		}
		else {
			if (((Device*) d3_Direct3DDevice8)->vtbl->Begin(((Device*) d3_Direct3DDevice8)) < 0) {
				goto done;
			}
		}
		rec = &d2_QueuedQuads[idx];
		for (i = idx; i < d2_QueuedQuadCount; i += count, rec += count) {
			id = rec->tex;
			p = rec;
			count = 0;
			do {
				if (i + count >= d2_QueuedQuadCount) {
					break;
				}
				p++;
				count++;
			} while (id == p->tex);
			((Device*) d3_Direct3DDevice8)->vtbl->SelectBank(((Device*) d3_Direct3DDevice8), 0, id);
			((Device*) d3_Direct3DDevice8)->vtbl->SelectSample(((Device*) d3_Direct3DDevice8), 4, i * 6, count * 2);
		}
		if (snd != 0) {
			snd->vtbl->Release(snd);
			((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState(((Device*) d3_Direct3DDevice8), 7, 1);
		}
		else {
			((Device*) d3_Direct3DDevice8)->vtbl->End(((Device*) d3_Direct3DDevice8));
		}
	}
done:
	d2_QueuedQuadCount = idx;
	((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState(((Device*) d3_Direct3DDevice8), 7, 1);
	((Device*) d3_Direct3DDevice8)->vtbl->SetRenderState(((Device*) d3_Direct3DDevice8), 0x88, 1);
	d2_ResetQuadDeviceState();
	return 1;
}

/* ADDRESS: GOLDTL 0x0047c7b0 */
/* ADDRESS: GOLDDETL 0x0046b780 */
void d2_DrawSurfaceQuad(int x, int y, int w, int h, Tex_d2_DrawSurfaceQuad* tex, float alpha)
{
	TexDesc_d2_DrawSurfaceQuad desc;
	Quad q;
	float t;
	int i;
	void* ptr;
	VBVtbl* vt;

	(tex)->vtbl->GetLevelDesc(tex, 0, &desc);
	if (d2_BuildQuadVertices(x, y, w, h, &q) == 0) {
		return;
	}
	d2_SetQuadAlpha(&q, (int) (alpha * 255.0f));
	t = d2_DrawDepthIndex * 0.001f;
	for (i = 0; i < 6; i++) {
		q.vs.v[i].z = 1.0f - t;
		q.vs.v[i].w = t + 0.01f;
	}
	vt = ((VB*) tp_d2_QuadVertexBuffer)->vtbl;
	q.vs.v[0].u = 0.0f;
	q.vs.v[0].v = 0.0f;
	q.vs.v[1].u = (float) w / desc.width;
	q.vs.v[1].v = 0.0f;
	q.vs.v[2].u = 0.0f;
	q.vs.v[2].v = (float) h / desc.height;
	q.vs.v[3].u = (float) w / desc.width;
	q.vs.v[3].v = 0.0f;
	q.vs.v[4].u = (float) w / desc.width;
	q.vs.v[4].v = (float) h / desc.height;
	q.vs.v[5].u = 0.0f;
	q.vs.v[5].v = (float) h / desc.height;
	if (vt->Lock(((VB*) tp_d2_QuadVertexBuffer), 0, 0x18, &ptr, 0x2000) < 0) {
		return;
	}
	*(Verts*) ptr = q.vs;
	((VB*) tp_d2_QuadVertexBuffer)->vtbl->Unlock(((VB*) tp_d2_QuadVertexBuffer));
	d2_BindQuadVertexBuffer();
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x88, 0);
	((void (*)(int, int, int, int, int)) d3_SetRenderMaterialState)(0xfe, 0, 0, 1, 1);
	if (((D3D_SCENE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x88 / 4])((d3_Direct3DDevice8)) >=
		0) {
		((D3D_TEXTURE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(
			(d3_Direct3DDevice8),
			0,
			(int) tex
		);
		((D3D_DRAW_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
							->vtbl)[0x118 / 4])((d3_Direct3DDevice8), 4, 0, 2);
		((D3D_SCENE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x8c / 4])((d3_Direct3DDevice8));
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x88, 1);
	d2_DrawDepthIndex++;
}

/* ADDRESS: GOLDTL 0x0047c9c0 */
/* ADDRESS: GOLDDETL 0x0046b990 */
void d2_DrawTexturedQuad(int a1, int a2, int a3, int a4, int tex, float alpha)
{
	Quad quad;
	float t;
	int i;

	if (d2_BuildQuadVertices(a1, a2, a3, a4, &quad) == 0) {
		return;
	}
	d2_SetQuadAlpha(&quad, (int) (alpha * 255.0f));
	t = d2_DrawDepthIndex * 0.001f;
	for (i = 0; i < 6; i++) {
		quad.vs.v[i].z = 1.0f - t;
		quad.vs.v[i].w = t + 0.01f;
	}
	{
		void* ptr;

		if (((VB*) tp_d2_QuadVertexBuffer)->vtbl->Lock(((VB*) tp_d2_QuadVertexBuffer), 0, 0x18, &ptr, 0x2000) < 0) {
			return;
		}
		*(Verts*) ptr = quad.vs;
	}
	((VB*) tp_d2_QuadVertexBuffer)->vtbl->Unlock(((VB*) tp_d2_QuadVertexBuffer));
	d2_BindQuadVertexBuffer();
	((void (*)(int, int, int, int, int)) d3_SetRenderMaterialState)(0xfe, 0, 0, 1, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x88, 0);
	if (((Scene47c9c0Fn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x88 / 4])((d3_Direct3DDevice8)) >=
		0) {
		((Texture47c9c0Fn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(
			(d3_Direct3DDevice8),
			0,
			tex
		);
		((Draw47c9c0Fn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
							 ->vtbl)[0x118 / 4])((d3_Direct3DDevice8), 4, 0, 2);
		((Scene47c9c0Fn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x8c / 4])((d3_Direct3DDevice8));
	}
	d2_DrawDepthIndex++;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x88, 1);
}

/* ADDRESS: GOLDDETL 0x0046bb30 */
int d2_DrawSprite(void* x, int y, int unused, void* sprite)
{
	return ((int (*)(void*, int, void*, float, int, int, int))
				d2_DrawTintedSprite)(x, y, sprite, 1.0f, 0xc8, 0xc8, 0xc8) != 0;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047c6e0 */
/* ADDRESS: GOLDDE 0x0047c6f0 */
int d2_DrawSpriteFromSet(int a, int b, int c, char* shape, unsigned char frame)
{
	char buf[0x80];

	if (shape == 0) {
		return 0;
	}
	if ((unsigned short) frame > *(unsigned short*) (shape + 0x2a)) {
		sprintf(buf, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", shape + 0xa);
		return 0;
	}
	d2_BlitShape(a, b, c, shape + *(int*) (shape + 0x45 + (unsigned int) frame * 4));
	return 1;
}

#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define d2_DrawTintedSprite                                                                                            \
	((int (*)(int, int, int, float, unsigned char, unsigned char, unsigned char)) d2_DrawTintedSprite)
#endif
/* ADDRESS: GOLDTL 0x0047cba0 */
/* ADDRESS: GOLDDETL 0x0046bb70 */
int d2_DrawSpriteFromSet(int x, int y, int unused, D2_SPRITE_SET* set, int idx)
{
	if (set == 0) {
		return 0;
	}
	return d2_DrawTintedSprite(x, y, set->items[idx], 1.0f, 0xc8, 0xc8, 0xc8) != 0;
}
#if !defined(REBREW_GOLD)
#undef d2_DrawTintedSprite
#endif

/* ADDRESS: GOLDTL 0x0047cbf0 */
/* ADDRESS: GOLDDETL 0x0046bbc0 */
int d2_DrawDimmedSpriteFrame(int x, int y, int unusedSurface, D2_SPRITE_FRAME_SET* set, int idx)
{
	if (set == 0) {
		return 0;
	}
	return d2_DrawTintedSprite(x, y, set->items[idx], 1.0f, 0x80, 0x80, 0x80) != 0;
}

/* ADDRESS: GOLDTL 0x0047cc40 */
/* ADDRESS: GOLDDETL 0x0046bc10 */
int d2_DrawBankSpriteScaled(int x, int y, int unused, D2_SPRITE_BANK* bank, int idx, float scale)
{
	if (bank == 0) {
		return 0;
	}
	return d2_DrawTintedSprite(x, y, bank->items[idx], scale, 0xc8, 0xc8, 0xc8);
}

/* ADDRESS: GOLDTL 0x0047cc80 */
/* ADDRESS: GOLDDETL 0x0046bc50 */
int d2_DrawScaledSpriteQuad(int x, int y, int surf, void* shapeBank, int idx, float scale, int tint)
{
	int result;

	result = d2_DrawBankSpriteScaled(x, y, surf, shapeBank, idx, scale);
	if (tint != 0) {
		d2_SetQuadVertexColor(result, 0xff, 0xff, 0xff);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x0047ccd0 */
/* ADDRESS: GOLDDETL 0x0046bca0 */
int d2_DrawHighlightSprite(int x, int y, int unusedSurf, D2_HIGHLIGHT_SPRITE_SET* s, int idx)
{
	if (s == 0) {
		return 0;
	}
	return d2_DrawTintedSprite(x, y, s->items[idx], 1.0f, 0xff, 0xff, 0xff) != 0;
}

/* ADDRESS: GOLDTL 0x0047cd20 */
/* ADDRESS: GOLDDETL 0x0046bcf0 */
int d2_DrawBankSpriteColored(int x, int y, int surface, D2_SPRITE_BANK_SET* bank, int idx)
{
	if (bank == 0) {
		return 0;
	}
	return d2_DrawTintedSprite(
			   x,
			   y,
			   bank->items[idx],
			   1.0f,
			   d2_ActiveTextColorRgb.r,
			   d2_ActiveTextColorRgb.g,
			   d2_ActiveTextColorRgb.b
		   ) != 0;
}

/* ADDRESS: GOLDTL 0x0047cd70 */
/* ADDRESS: GOLDDETL 0x0046bd40 */
void d2_DrawAnimationSlot(int i, int tex)
{
	short x;
	short y;

	if (((Anim*) d2_AnimationSlots)[i].seq) {
		x = ((Anim*) d2_AnimationSlots)[i].x;
		y = ((Anim*) d2_AnimationSlots)[i].y;
		if (((Anim*) d2_AnimationSlots)[i].looping) {
			d2_DrawDimmedSpriteFrame(
				x + 6,
				y + 6,
				tex,
				((Anim*) d2_AnimationSlots)[i].seq,
				((Anim*) d2_AnimationSlots)[i].w6
			);
		}
		d2_DrawSpriteFromSet(x, y, tex, ((Anim*) d2_AnimationSlots)[i].seq, ((Anim*) d2_AnimationSlots)[i].w6);
	}
}

/* ADDRESS: GOLDTL 0x0047cdf0 */
/* ADDRESS: GOLDDETL 0x0046bdc0 */
void d2_ResetDrawState(void)
{
	d2_DrawDepthIndex = 0;
	d2_ResetQuadDeviceState();
}

/* The one-bit assignment preserves the other bits in style byte 2. */
/* ADDRESS: GOLDTL 0x0047ce00 */
/* ADDRESS: GOLDDETL 0x0046bdd0 */
int d3_LoadTextureWithDefaultTint(char* name, unsigned char force_full_resolution)
{
	Tint tint;
	int texture;

	*(int*) &tint = 0;
	tint.level = 0x7f;
	tint.force_full_resolution = force_full_resolution;
	texture = d3_LoadOrReuseTexture(name, tint, 0, 0);
	if (texture != 0) {
		d3_LoadTextureSurface(texture);
	}
	return texture;
}

/* ADDRESS: GOLDDETL 0x0046be20 */
void d3_SafeReleaseSceneResource(int resource)
{
	if (resource == 0) {
		return;
	}
	d3_ReleaseTexture(resource);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0047ce70 */
int d2_ReleaseQuadVertexBufferThunk(void)
{
	return d2_ReleaseQuadVertexBuffer();
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0047ce80 */
/* ADDRESS: GOLDDETL 0x0046be40 */
void d2_RebuildQuadVertexBuffer(void)
{
	d2_CreateQuadVertexBuffer();
}

#endif
