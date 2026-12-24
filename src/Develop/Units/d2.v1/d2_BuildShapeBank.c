/*
 * Builds a packed shape bank for one shape list: allocates the bank, splits
 * the shapes over as few surfaces as possible, draws every shape into its
 * surface and registers the resulting bank in the texture list.
 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/Units/d2.v1/d2_surface_record.h"

#include <math.h>
#include <stdio.h>
#include <string.h>
/* clang-format on */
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

/* Shape-bank/list prefixes used below; packed for native widths. */
#pragma pack(push, 1)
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
#pragma pack(pop)

extern int d2_DefaultShapeSurfaceFmt;
extern int d2_UseDxt5Textures;
extern int d2_MaxTextureSize;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_TextureSurfaceCount;
extern int d2_TextureMemoryBytes;

void* m_alloc(int, char*);
void m_FreeTracked(void*);
void ReportMessage(char*);
int d2_DrawShapeToArgbSurface(int, int, char*, char*);
int d2_BlitRgb24ShapeToSurface(int, int, char*, char*);
D2_SHAPE_ENTRY* d2_AllocShapeBuffer(int, int);
void d2_AppendShapeNode(char*, char*);
char* d2_CreateSurface(int*, int);
int d2_LockSurface(char*);
void d2_UnlockSurface(char*);
void d2_UpdateTextureBytes(char*);
void d2_ReleaseSurface(char*);
D2_SHAPE_ENTRY* d2_GetBankEntry(char*, int);
long __stdcall D3DXLoadSurfaceFromSurface(int, int, int*, int, int, int*, int, unsigned int);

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
			node = d2_AllocShapeBuffer(sheets, split);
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
					node = d2_AllocShapeBuffer(1, 1);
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
