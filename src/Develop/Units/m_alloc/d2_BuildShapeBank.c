/*
 * Builds a packed shape bank for one shape list: allocates the bank, splits
 * the shapes over as few surfaces as possible, draws every shape into its
 * surface and registers the resulting bank in the texture list.
 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/Units/d2.v1/d2_surface_record.h"

#include <stdio.h>
#include <string.h>
/* clang-format on */
typedef struct {
	int left, top, right, bottom;
} SHAPE_PACK_RECT;
typedef struct {
	int word[6];
} SHAPE_PACK_HDR;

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
void ReportClientMessage(char*);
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

/* ADDRESS: GOLDTL 0x0047acf0 */
/* ADDRESS: GOLDDETL 0x00469ce0 */
char* d2_BuildShapeBank(char* list)
{
	int hdr[0x17];
	int sizes[0x20];
	char path[0x108];
	char* bank;
	char* shape;
	D2_SHAPE_ENTRY* node;
	char* surf;
	char* base;
	char* uv;
	int count;
	int i;
	int j;
	int k;
	int n;
	int split;
	int sheets;
	int cols;
	int rows;
	int cells;
	int sz;
	int w;
	int h;
	int maxw;
	int minw;
	int maxh;
	int minh;
	int x;
	int y;
	int flag;
	int sourceCols;
	int firstShape;
	SHAPE_PACK_RECT srcRect, dstRect;
	D2_SHAPE_ENTRY* sn;
	int* p;

	flag = 0;
	bank = m_alloc(0x20, "plyshpbank");
	((D2_SHAPE_BANK*) bank)->count = 0;
	((D2_SHAPE_BANK*) bank)->kind = ((D2_SHAPE_LIST*) list)->kind;
	((D2_SHAPE_BANK*) bank)->width = ((D2_SHAPE_LIST*) list)->width;
	((D2_SHAPE_BANK*) bank)->height = ((D2_SHAPE_LIST*) list)->height;
	((D2_SHAPE_BANK*) bank)->f_14 = ((D2_SHAPE_LIST*) list)->f_42;
	((D2_SHAPE_BANK*) bank)->f_16 = ((D2_SHAPE_LIST*) list)->f_43;
	((D2_SHAPE_BANK*) bank)->shapes = (int) m_alloc(((D2_SHAPE_LIST*) list)->count << 2, "plyshpshapes");
	if (((D2_SHAPE_BANK*) bank)->kind == 2) {
		((D2_SHAPE_BANK*) bank)->use_dxt5 = 0;
	}
	else {
		((D2_SHAPE_BANK*) bank)->use_dxt5 = 1;
	}
	maxw = -1;
	if (((D2_SHAPE_LIST*) list)->count > 1 &&
		(((D2_SHAPE_LIST*) list)->width >= 0x80 || ((D2_SHAPE_LIST*) list)->height >= 0x80)) {
		minw = 0x800;
		maxw = -1;
		minh = 0x800;
		maxh = -1;
		for (i = 0; i < (int) ((D2_SHAPE_LIST*) list)->count; i++) {
			shape = d2_GetShapeListEntry(list, i);
			w = ((D2_SHAPE_DIMS*) shape)->f_6;
			if (w > maxw) {
				maxw = w;
			}
			else if (w < minw) {
				minw = w;
			}
			h = ((D2_SHAPE_DIMS*) shape)->f_a;
			if (h > maxh) {
				maxh = h;
			}
			else if (h < minh) {
				minh = h;
			}
		}
		if (2.0f < (float) maxw / (float) minw || 2.0f < (float) maxh / (float) minh) {
			flag = 1;
		}
	}
	if ((int) ((D2_SHAPE_BANK*) bank)->width <= d2_MaxTextureSize && ((D2_SHAPE_BANK*) bank)->width <= 0x200 && !flag) {
		for (i = 0; i < (int) ((D2_SHAPE_LIST*) list)->count; i++) {
			shape = d2_GetShapeListEntry(list, i);
			sz = d2_NextPowerOfTwo(
				((D2_SHAPE_DIMS*) shape)->f_6 < ((D2_SHAPE_DIMS*) shape)->f_a ? ((D2_SHAPE_DIMS*) shape)->f_6
																			  : ((D2_SHAPE_DIMS*) shape)->f_a
			);
			if (sz >= d2_MaxTextureSize) {
				sz = d2_MaxTextureSize;
			}
			if (sz <= 0x3f) {
				sz = 0x40;
			}
			cols = ((float) ((D2_SHAPE_DIMS*) shape)->f_6 / (float) sz + 0.5f);
			rows = ((float) ((D2_SHAPE_DIMS*) shape)->f_a / (float) sz + 0.5f);
			cells = rows * cols;
			sourceCols = cols;
			for (k = 0; k < cells; k++) {
				sizes[k] = sz;
			}
			split = cells;
			sheets = cells;
			if (cells >= 4) {
				n = d2_MaxTextureSize;
				if (n > 0x200) {
					n = 0x200;
				}
				if (sz < n) {
					if (d2_ComputeShapeSheetSizes(cells, sz, sz, &sheets, sizes, 1)) {
						cells = sheets;
					}
				}
			}
			node = d2_AllocShapeBuffer(cells, split);
			node->f_2.u16 = ((D2_SHAPE_DIMS*) shape)->f_6;
			node->f_6.u16 = ((D2_SHAPE_DIMS*) shape)->f_a;
			node->f_0.u16 = 0;
			node->f_4.u16 = 0;
			*node->f_30.ip = 0;
			*(int*) (node->f_30.s32 + 4) = 0;
			node->f_34.u32 = sz;
			memset(hdr, 0, 0x17 * 4);
			hdr[1] = sz;
			if (sz <= (int) ((D2_SHAPE_DIMS*) shape)->f_6) {
				hdr[1] = ((D2_SHAPE_DIMS*) shape)->f_6;
			}
			hdr[2] = sz;
			if (sz <= (int) ((D2_SHAPE_DIMS*) shape)->f_a) {
				hdr[2] = ((D2_SHAPE_DIMS*) shape)->f_a;
			}
			hdr[0xa] = 0x15;
			base = d2_CreateSurface(hdr, 0x20);
			d2_LockSurface(base);
			d2_DrawShapeToArgbSurface(0, 0, shape, base);
			d2_UnlockSurface(base);
			j = 0;
			y = 0;
			if (sheets > 0) {
				do {
					memset(hdr, 0, 0x17 * 4);
					n = sizes[j];
					hdr[1] = n;
					hdr[2] = n;
					if (d2_UseDxt5Textures != 0) {
						hdr[0xa] = 0x35545844;
					}
					else {
						hdr[0xa] = d2_DefaultShapeSurfaceFmt;
					}
					surf = d2_CreateSurface(hdr, 0);
					srcRect.top = (j / sourceCols) * sz;
					srcRect.bottom = srcRect.top + sz;
					srcRect.left = (j % sourceCols) * sz;
					srcRect.right = srcRect.left + sz;
					if (split != sheets) {
						cols = n / sz;
						cells = cols * cols;
						if (cells > 0) {
							for (rows = 0; y < split && rows < cells; rows++, y++) {
								dstRect.top = (rows / cols) * sz;
								dstRect.bottom = dstRect.top + sz;
								dstRect.left = (rows % cols) * sz;
								dstRect.right = dstRect.left + sz;
								srcRect.top = (y / sourceCols) * sz;
								srcRect.bottom = srcRect.top + sz;
								srcRect.left = (y % sourceCols) * sz;
								srcRect.right = srcRect.left + sz;
								D3DXLoadSurfaceFromSurface(
									((D2_SURFACE_RECORD*) surf)->f_24.s32,
									0,
									(int*) &dstRect,
									((D2_SURFACE_RECORD*) base)->f_24.s32,
									0,
									(int*) &srcRect,
									-1,
									0xff000000
								);
								*(float*) ((char*) node->f_30.s32 + y * 0xc) =
									(float) dstRect.left / (float) ((D2_SURFACE_RECORD*) surf)->f_54;
								*(float*) ((char*) node->f_30.s32 + y * 0xc + 4) =
									(float) dstRect.top / (float) ((D2_SURFACE_RECORD*) surf)->f_58;
								*(int*) ((char*) node->f_30.s32 + y * 0xc + 8) = (int) surf;
							}
						}
					}
					else {
						D3DXLoadSurfaceFromSurface(
							((D2_SURFACE_RECORD*) surf)->f_24.s32,
							0,
							0,
							((D2_SURFACE_RECORD*) base)->f_24.s32,
							0,
							(int*) &srcRect,
							-1,
							0xff000000
						);
						*(int*) ((char*) node->f_30.s32 + j * 0xc) = 0;
						*(int*) ((char*) node->f_30.s32 + j * 0xc + 4) = 0;
						*(int*) ((char*) node->f_30.s32 + j * 0xc + 8) = (int) surf;
					}
					*(int*) (node->f_28.s32 + j * 4) = (int) surf;
					d2_UpdateTextureBytes(surf);
					d2_TextureMemoryBytes = d2_TextureMemoryBytes + ((D2_SURFACE_RECORD*) surf)->f_4c;
					d2_TextureSurfaceCount = d2_TextureSurfaceCount + 1;
					j++;
				} while (j < sheets);
			}
			d2_AppendShapeNode((char*) node, bank);
			n = 0;
			y = 0;
			while (n < node->f_2c) {
				if (*(int*) ((char*) node->f_30.s32 + y + 8) == 0) {
					break;
				}
				n++;
				y += 0xc;
			}
			d2_ReleaseSurface(base);
		}
	}
	else {
		if (!d2_ComputeShapeSheetSizes(
				((D2_SHAPE_LIST*) list)->count,
				((D2_SHAPE_BANK*) bank)->width,
				((D2_SHAPE_BANK*) bank)->height,
				&split,
				sizes,
				1
			)) {
			m_FreeTracked(bank);
			return 0;
		}
		x = 0;
		sheets = 0;
		if (split <= 0) {
			goto done;
		}
		do {
			firstShape = x;
			memset(hdr, 0, 0x17 * 4);
			sz = sizes[sheets];
			hdr[0xa] = d2_DefaultShapeSurfaceFmt;
			hdr[1] = sz;
			hdr[2] = sz;
			surf = d2_CreateSurface(hdr, 0);
			d2_TextureSurfaceCount = d2_TextureSurfaceCount + 1;
			if (surf == 0) {
				m_FreeTracked(bank);
				return 0;
			}
			if (d2_LockSurface(surf) != 0) {
				cols = sz / (int) ((D2_SHAPE_BANK*) bank)->width;
				rows = sz / (int) ((D2_SHAPE_BANK*) bank)->height;
				cells = rows * cols;
				j = 0;
				if (cells >= 1) {
					for (; j < cells && x < (int) ((D2_SHAPE_LIST*) list)->count; x++, j++) {
						y = (int) ((D2_SHAPE_BANK*) bank)->width * (j % cols);
						n = (int) ((D2_SHAPE_BANK*) bank)->height * (j / cols);
						shape = d2_GetShapeListEntry(list, x);
						if (d2_DefaultShapeSurfaceFmt == 0x15) {
							d2_DrawShapeToArgbSurface(y, n, shape, surf);
						}
						else if (d2_DefaultShapeSurfaceFmt == 0x19) {
							d2_BlitRgb24ShapeToSurface(y, n, shape, surf);
						}
						node = d2_AllocShapeBuffer(1, 1);
						node->f_0.u16 = ((D2_SHAPE_DIMS*) shape)->f_4;
						node->f_2.u16 = ((D2_SHAPE_DIMS*) shape)->f_6;
						node->f_4.u16 = ((D2_SHAPE_DIMS*) shape)->f_8;
						node->f_6.u16 = ((D2_SHAPE_DIMS*) shape)->f_a;
						*(SHAPE_PACK_HDR*) (((char*) node) + 9) = *(SHAPE_PACK_HDR*) (shape + 0xe);
						*(int*) (node->f_28.s32) = (int) surf;
						*(float*) (node->f_30.s32) = (float) y / (float) sz;
						*(float*) (node->f_30.s32 + 4) = (float) n / (float) sz;
						*(int*) (node->f_30.s32 + 8) = (int) surf;
						node->f_34.u32 = ((D2_SHAPE_DIMS*) shape)->f_6;
						d2_AppendShapeNode((char*) node, bank);
					}
				}
				d2_UnlockSurface(surf);
				sprintf(path, "d:\\develop\\d2_test\\textures\\surf%02i.bmp", d2_TextureSurfaceCount);
				if (d2_UseDxt5Textures != 0 && ((D2_SHAPE_BANK*) bank)->use_dxt5 != 0) {
					memset(hdr, 0, 0x17 * 4);
					hdr[1] = ((D2_SURFACE_RECORD*) surf)->f_4;
					hdr[2] = ((D2_SURFACE_RECORD*) surf)->f_8;
					hdr[0xa] = 0x35545844;
					base = d2_CreateSurface(hdr, 0);
					D3DXLoadSurfaceFromSurface(
						((D2_SURFACE_RECORD*) base)->f_24.u32,
						0,
						0,
						*(unsigned int*) (surf + 0x24),
						0,
						0,
						-1,
						0xff000000
					);
					k = firstShape;
					while (k < x) {
						sn = d2_GetBankEntry(bank, k);
						p = sn->f_28.s32;
						*p = (int) base;
						*(int*) ((char*) *p + 0x48) = *(int*) ((char*) *p + 0x48) + 1;
						k++;
					}
					d2_ReleaseSurface(surf);
					d2_UpdateTextureBytes(base);
					d2_TextureMemoryBytes = d2_TextureMemoryBytes + ((D2_SURFACE_RECORD*) base)->f_4c;
				}
				else {
					d2_TextureMemoryBytes = d2_TextureMemoryBytes + ((D2_SURFACE_RECORD*) surf)->f_4c;
				}
			}
			sheets++;
		} while (sheets < split);
	}
done:
	if (((D2_SHAPE_BANK*) bank)->count != ((D2_SHAPE_LIST*) list)->count) {
		ReportClientMessage("Invalid shapebank created...");
	}
	return bank;
}
