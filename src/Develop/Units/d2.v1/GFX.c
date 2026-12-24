/* Drawing surfaces and bitmaps. Attested file name: Units\d2.v1\GFX.C. */
/* clang-format off */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

typedef struct GFX_HANDLE GFX_HANDLE;

#ifdef REBREW_GOLD
typedef struct DDCOLORKEY {
	DWORD dwColorSpaceLowValue;
	DWORD dwColorSpaceHighValue;
} DDCOLORKEY;

typedef struct DDPIXELFORMAT {
	DWORD dwSize;
	DWORD dwFlags;
	DWORD dwFourCC;
	DWORD dwRGBBitCount;
	DWORD dwRBitMask;
	DWORD dwGBitMask;
	DWORD dwBBitMask;
	DWORD dwRGBAlphaBitMask;
} DDPIXELFORMAT;

typedef struct DDSURFACEDESC2 {
	DWORD dwSize;
	DWORD dwFlags;
	DWORD dwHeight;
	DWORD dwWidth;
	DWORD lPitch;
	DWORD dwBackBufferCount;
	DWORD dwMipMapCount;
	DWORD dwAlphaBitDepth;
	DWORD dwReserved;
	void* lpSurface;
	DDCOLORKEY ddckCKDestOverlay;
	DDCOLORKEY ddckCKDestBlt;
	DDCOLORKEY ddckCKSrcOverlay;
	DDCOLORKEY ddckCKSrcBlt;
	DDPIXELFORMAT ddpfPixelFormat;
	DWORD dwCaps;
	DWORD dwCaps2;
	DWORD dwCaps3;
	DWORD dwCaps4;
	DWORD dwTextureStage;
} DDSURFACEDESC2;
/* SIZE 0x7c */

typedef struct DDBLTFX {
	int dwSize;
	int dwDDFX;
	int dwROP;
	int dwDDROP;
	int dwRotationAngle;
	int dwZBufferOpCode;
	int dwZBufferLow;
	int dwZBufferHigh;
	int dwZBufferBaseDest;
	int dwZDestConstBitDepth;
	int dwZDestConst;
	int dwZSrcConstBitDepth;
	int dwZSrcConst;
	int dwAlphaEdgeBlendBitDepth;
	int dwAlphaEdgeBlend;
	int dwReserved;
	int dwAlphaDestConstBitDepth;
	int dwAlphaDestConst;
	int dwAlphaSrcConstBitDepth;
	int dwAlphaSrcConst;
	int dwFillColor;
	DDCOLORKEY ddckDestColorkey;
	DDCOLORKEY ddckSrcColorkey;
} DDBLTFX;
/* SIZE 0x64 */

/* IDirectDrawSurface4 view */
typedef struct GFX_HANDLE_VTBL {
	void* slots0[5];
	int(__stdcall* Blt)(
		GFX_HANDLE* self,
		RECT* dst_rect,
		GFX_HANDLE* src,
		RECT* src_rect,
		unsigned long flags,
		DDBLTFX* effects
	);
	void* slots6[16];
	long(__stdcall* GetSurfaceDesc)(GFX_HANDLE* self, DDSURFACEDESC2* desc);
	void* slots23[2];
	int(__stdcall* Lock)(GFX_HANDLE* self, void* rect, DDSURFACEDESC2* desc, unsigned long flags, void* event);
	void* slots26[3];
	long(__stdcall* SetColorKey)(GFX_HANDLE* self, DWORD flags, DDCOLORKEY* key);
} GFX_HANDLE_VTBL;

struct GFX_HANDLE {
	GFX_HANDLE_VTBL* vtbl;
};

/* IDirectDraw4 view */
typedef struct GFX_DDRAW GFX_DDRAW;
typedef struct GFX_DDRAW_VTBL {
	void* slots[6];
	long(__stdcall* CreateSurface)(GFX_DDRAW* self, DDSURFACEDESC2* desc, GFX_HANDLE** surface, void* outer);
} GFX_DDRAW_VTBL;
struct GFX_DDRAW {
	GFX_DDRAW_VTBL* vtbl;
};
#else
/* D3DSURFACE_DESC */
typedef struct GFX_LEVEL_DESC {
	int format;
	int type;
	int usage;
	int pool;
	int size;
	int multi_sample_type;
	int width;
	int height;
} GFX_LEVEL_DESC;
/* SIZE 0x20 */

/* D3DLOCKED_RECT */
typedef struct GFX_LOCKED_RECT {
	int pitch;
	char* bits;
} GFX_LOCKED_RECT;

/* IDirect3DSurface8 view */
typedef struct GFX_LEVEL GFX_LEVEL;
typedef struct GFX_LEVEL_VTBL {
	void* slots0[2];
	int(__stdcall* Release)(GFX_LEVEL* self);
	void* slots3[5];
	int(__stdcall* GetDesc)(GFX_LEVEL* self, GFX_LEVEL_DESC* desc);
	int(__stdcall* LockRect)(GFX_LEVEL* self, GFX_LOCKED_RECT* locked, void* rect, int flags);
	int(__stdcall* UnlockRect)(GFX_LEVEL* self);
} GFX_LEVEL_VTBL;
struct GFX_LEVEL {
	GFX_LEVEL_VTBL* vtbl;
};

/* IDirect3DTexture8 view */
typedef struct GFX_HANDLE_VTBL {
	void* slots0[2];
	int(__stdcall* Release)(GFX_HANDLE* self);
	void* slots3[11];
	int(__stdcall* GetLevelDesc)(GFX_HANDLE* self, int level, GFX_LEVEL_DESC* desc);
	int(__stdcall* GetSurfaceLevel)(GFX_HANDLE* self, int level, GFX_LEVEL** surface);
	int(__stdcall* LockRect)(GFX_HANDLE* self, int level, GFX_LOCKED_RECT* locked, void* rect, int flags);
	int(__stdcall* UnlockRect)(GFX_HANDLE* self, int level);
} GFX_HANDLE_VTBL;

struct GFX_HANDLE {
	GFX_HANDLE_VTBL* vtbl;
};
#endif

/* Pixels in memory, a DirectDraw surface (Gold) or a Direct3D 8 texture (T&L). Inferred names. */
typedef struct GFX_SURFACE {
	int flags; /* second argument of d2_CreateSurface */
	int width;
	int height;
	int pitch_bytes;
	int pitch; /* in pixels */
	unsigned char bpp;
	char pad15[7];
	char* bits;
	GFX_HANDLE* handle;
#ifndef REBREW_GOLD
	GFX_LEVEL* level; /* level 0 of the texture */
	int format;
#endif
	int clip_left;
	int clip_top;
	int clip_right;
	int clip_bottom;
	int locked;
	int borrowed; /* the handle belongs to the caller */
	int memory_only;
#ifndef REBREW_GOLD
	int unk48;
	int bytes;
	int valid;
	int texture_width;
	int texture_height;
#endif
} GFX_SURFACE;
/* SIZE 0x40 (Gold), 0x5c (T&L) */

GFX_SURFACE* d2_CreateSurface(GFX_SURFACE* src, int flags);
int d2_LockSurface(GFX_SURFACE* surface);
int d2_UnlockSurface(GFX_SURFACE* surface);
#ifdef REBREW_GOLD
extern int DialogArgument1;
extern int dd_DisplayMode;
extern int dd_SurfacePitchPixels;
extern GFX_HANDLE* g_631208;
extern GFX_DDRAW* g_631204;
int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
void gfx_UnpackPixelRgb(int color, unsigned char* red, unsigned char* green, unsigned char* blue);
char dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag);
void dd_ReleaseSurface(void* surface);
int d3_UnlockSurface(void* surface);

/* GOLD and GOLDDE have 10,836 bytes of .bss at 0x6ed9f8 to 0x6f044c that no code or data in either image refers to.
 * Inferred: that they belong to this file, the type, the name, and that they are one variable and not several. */
char d2_UnreferencedGfxBuffer[10836] = {0};
#else
extern int d3_RenderPixelFormat;
extern unsigned long d3_LastReleaseRefCount;
extern void* tp_d2_QuadVertexBuffer;
short d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
void d3_SetRenderMaterialState(int alpha, int flags, int color, int test, int cull);
long __stdcall D3DXCreateTexture(
	void* device,
	int width,
	int height,
	int levels,
	int usage,
	int format,
	int pool,
	GFX_HANDLE** texture
);
long __stdcall D3DXCreateRenderToSurface(int, int, int, int, int, int, int);

signed char d2_CreateSurfFlagBit1 = 1;
signed char d2_CreateSurfFlagBit5 = 1;
int d2_MaxBmpTextureSize = 256;

void* d2_RenderToSurface = 0;
#endif

typedef struct BmpInfo {
	int size;
	int width;
	int height;
	unsigned short planes;
	unsigned short bits;
	int compression;
	int image_size;
	int xppm;
	int yppm;
	int clr_used;
	int clr_important;
} BmpInfo;
/* SIZE 0x28 */

typedef struct Quad {
	unsigned char b;
	unsigned char g;
	unsigned char r;
	unsigned char a;
} Quad;
/* SIZE 4 */

/* ADDRESS: GOLDTL 0x00475320 */
int d2_SwapWordBytesExceptLast(unsigned char* buf, int n)
{
	int lim;
	int i;
	unsigned char t;

	lim = n * 2 - 2;
	for (i = 0; i < lim; i += 2) {
		t = buf[i];
		buf[i] = buf[i + 1];
		buf[i + 1] = t;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00475360 */
int d2_ReadBmpDimensions(const char* name)
{
	BmpInfo bi;
	FILE* f;

	f = fopen(name, "rb");
	if (f) {
		fseek(f, 14, SEEK_SET);
		fread(&bi, 1, 0x28, f);
		fclose(f);
		if (bi.planes == 1 && bi.bits == 8 && (bi.compression == 1 || bi.compression == 0)) {
			return (abs(bi.height) << 16) | bi.width;
		}
		return -2;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x004753f0 */
void d2_LoadBmpPalette(const char* name, unsigned char* pal)
{
	BmpInfo bi;
	Quad quads[0x100];
	FILE* f;
	int i;

	memset(pal, 0, 0x300);
	f = fopen(name, "rb");
	if (!f) {
		return;
	}
	fseek(f, 14, SEEK_SET);
	fread(&bi, 1, 0x28, f);
	if (bi.clr_used == 0) {
		bi.clr_used = 0x100;
	}
	fread(quads, 4, bi.clr_used, f);
	fclose(f);
	for (i = 0; i < bi.clr_used; i++) {
		pal[i * 4] = quads[i].r;
		pal[i * 4 + 1] = quads[i].g;
		pal[i * 4 + 2] = quads[i].b;
	}
}

/* ADDRESS: GOLDTL 0x004754b0 */
unsigned char d2_GetBMPData(const char* bitmapPath, void* pixelBuffer, unsigned char flipRows)
{
	BITMAPINFOHEADER bitmapHeader;
	unsigned char rlePair[2];
	FILE* bitmapFile;
	int rowIndex;
	int rowOffset;
	void* temporaryRow;
	int row;
	int halfHeight;
	int lastRow;

	bitmapFile = fopen(bitmapPath, "rb");
	if (bitmapFile) {
		fseek(bitmapFile, 0xe, 0);
		fread(&bitmapHeader, 1, 0x28, bitmapFile);
		if (!bitmapHeader.biClrUsed) {
			bitmapHeader.biClrUsed = 0x100;
		}
		fseek(bitmapFile, bitmapHeader.biClrUsed * 4 + 0x36, 0);
		if (bitmapHeader.biCompression == 1) {
			rowOffset = 0;
			rowIndex = 0;
			while (rowIndex < abs(bitmapHeader.biHeight)) {
				fread(rlePair, 1, 2, bitmapFile);
				if (!rlePair[0]) {
					switch (rlePair[1]) {
					case 0:
						rowOffset = 0;
						rowIndex++;
						break;
					case 1:
						rowIndex = bitmapHeader.biHeight;
						break;
					case 2:
						fread(rlePair, 1, 2, bitmapFile);
						rowOffset += rlePair[0];
						rowIndex += rlePair[1];
						break;
					default:
						if ((rlePair[1] & 1) == 1) {
							fread(
								(char*) pixelBuffer + bitmapHeader.biWidth * rowIndex + rowOffset,
								rlePair[1] + 1,
								1,
								bitmapFile
							);
						}
						else {
							fread(
								(char*) pixelBuffer + bitmapHeader.biWidth * rowIndex + rowOffset,
								rlePair[1],
								1,
								bitmapFile
							);
						}
						rowOffset += rlePair[1];
						break;
					}
				}
				else {
					memset((char*) pixelBuffer + bitmapHeader.biWidth * rowIndex + rowOffset, rlePair[1], rlePair[0]);
					rowOffset += rlePair[0];
				}
			}
		}
		else {
			fread(pixelBuffer, bitmapHeader.biHeight, bitmapHeader.biWidth, bitmapFile);
		}
		fclose(bitmapFile);
		if (flipRows && bitmapHeader.biHeight > 0) {
			temporaryRow = m_alloc(bitmapHeader.biWidth, "gfx:tGetBMPData");
			rowIndex = 0;
			halfHeight = bitmapHeader.biHeight / 2;
			if (rowIndex < halfHeight) {
				lastRow = bitmapHeader.biHeight - 1;
				for (; rowIndex < halfHeight; rowIndex++, lastRow--) {
					row = rowIndex;
					memcpy(temporaryRow, (char*) pixelBuffer + bitmapHeader.biWidth * row, bitmapHeader.biWidth);
					memcpy(
						(char*) pixelBuffer + bitmapHeader.biWidth * row,
						(char*) pixelBuffer + bitmapHeader.biWidth * lastRow,
						bitmapHeader.biWidth
					);
					memcpy((char*) pixelBuffer + bitmapHeader.biWidth * lastRow, temporaryRow, bitmapHeader.biWidth);
				}
			}
			m_FreeTracked(temporaryRow);
		}
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00475740 */
void* d2_LoadBitmap8(const char* bitmap_path)
{
	unsigned int packed_dimensions;
	void* pixel_buffer;

	packed_dimensions = d2_ReadBmpDimensions(bitmap_path);
	if (packed_dimensions == 0) {
		return 0;
	}
	pixel_buffer = m_alloc((packed_dimensions >> 16) * (packed_dimensions & 0xffff), "gfx:bitmap");
	d2_GetBMPData(bitmap_path, pixel_buffer, 1);
	return pixel_buffer;
}

/* ADDRESS: GOLD 0x00478920 */
/* ADDRESS: GOLDTL 0x00475780 */
/* ADDRESS: GOLDDETL 0x00467fd0 */
/* ADDRESS: GOLDDE 0x00478930 */
int d2_CompareRgb(char* left, char* right)
{
	if (left[0] == right[0] && left[1] == right[1] && left[2] == right[2]) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00478950 */
/* ADDRESS: GOLDTL 0x004757b0 */
/* ADDRESS: GOLDDE 0x00478960 */
void d2_WritePixelRgb(char* pixel, char r, char g, char b)
{
	pixel[0] = r;
	pixel[1] = g;
	pixel[2] = b;
}

/* ADDRESS: GOLDTL 0x004757d0 */
int d2_GetBmpBitDepth(const char* name)
{
	BITMAPINFOHEADER hdr;
	FILE* f;

	f = fopen(name, "rb");
	if (f != 0) {
		fseek(f, 14, 0);
		fread(&hdr, 1, 40, f);
		fclose(f);
		return hdr.biBitCount;
	}
	return -1;
}

/* ADDRESS: GOLD 0x00478970 */
/* ADDRESS: GOLDTL 0x00475830 */
/* ADDRESS: GOLDDETL 0x00468000 */
/* ADDRESS: GOLDDE 0x00478980 */
int d2_ReadBmp24Dimensions(const char* name)
{
	BITMAPINFOHEADER bi;
	FILE* f;

	f = fopen(name, "rb");
	if (f) {
		fseek(f, 14, SEEK_SET);
		fread(&bi, 1, 0x28, f);
		fclose(f);
		if (bi.biPlanes == 1 && bi.biBitCount == 0x18 && bi.biCompression == 0) {
			return (bi.biHeight << 16) | bi.biWidth;
		}
		return -2;
	}
	return -1;
}

/* ADDRESS: GOLD 0x004789f0 */
/* ADDRESS: GOLDTL 0x004758b0 */
/* ADDRESS: GOLDDE 0x00478a00 */
int d2_ReadBmp24Pixels(char* name, unsigned char* rgb_pixels)
{
	BITMAPINFOHEADER bitmap_info;
	unsigned char* third_channel_cursor;
	unsigned char saved_blue_channel;
	FILE* bitmap_stream;
	int row_or_remaining_pixels;
	int signed_height_or_pixel_count;
	int row_bytes;
	int bottom_up;

	bitmap_stream = fopen(name, "rb");
	if (bitmap_stream != 0) {
		fseek(bitmap_stream, 0xe, 0);
		fread(&bitmap_info, 1, 0x28, bitmap_stream);
		fseek(bitmap_stream, bitmap_info.biClrUsed * 4 + 0x36, 0);
		if (bitmap_info.biCompression != 0 || bitmap_info.biPlanes != 1 || bitmap_info.biBitCount != 0x18) {
			fclose(bitmap_stream);
			goto fail_1;
		}
		signed_height_or_pixel_count = bitmap_info.biHeight;
		bottom_up = signed_height_or_pixel_count >= 0;
		bitmap_info.biHeight = abs(signed_height_or_pixel_count);
		row_bytes = bitmap_info.biWidth * 3;
		for (row_or_remaining_pixels = 0; row_or_remaining_pixels < bitmap_info.biHeight; row_or_remaining_pixels++) {
			if (!bottom_up) {
				fread(
					rgb_pixels + row_or_remaining_pixels * bitmap_info.biWidth * 3,
					1,
					bitmap_info.biWidth * 3,
					bitmap_stream
				);
			}
			else {
				fread(
					rgb_pixels + (bitmap_info.biHeight - row_or_remaining_pixels - 1) * bitmap_info.biWidth * 3,
					1,
					bitmap_info.biWidth * 3,
					bitmap_stream
				);
			}
			if (row_bytes & 3) {
				fseek(bitmap_stream, 4 - (row_bytes & 3), 1);
			}
		}
		fclose(bitmap_stream);
		signed_height_or_pixel_count = bitmap_info.biWidth * bitmap_info.biHeight;
		if (signed_height_or_pixel_count > 0) {
			third_channel_cursor = rgb_pixels + 2;
			row_or_remaining_pixels = signed_height_or_pixel_count;
			do {
				saved_blue_channel = third_channel_cursor[-2];
				third_channel_cursor[-2] = third_channel_cursor[0];
				third_channel_cursor[0] = saved_blue_channel;
				third_channel_cursor += 3;
			} while (--row_or_remaining_pixels);
		}
		goto fail_1;
	}
	return 0;
fail_1:
	return 1;
}

#ifndef REBREW_GOLD
/* ADDRESS: GOLDTL 0x00475a00 */
/* ADDRESS: GOLDDETL 0x00468080 */
int d2_LoadBmpToSurface(const char* name, GFX_SURFACE* s)
{
	FILE* f;
	unsigned char t;
	int x;
	int y;
	int i;
	int align;
	int rev;
	unsigned char* d;
	unsigned char* p;
	unsigned char* buf;
	RGB_COLOR* q;
	BITMAPINFOHEADER bi;

	f = fopen(name, "rb");
	if (f != 0) {
		fseek(f, 0xe, SEEK_SET);
		fread(&bi, 1, 0x28, f);
		fseek(f, bi.biClrUsed * 4 + 0x36, SEEK_SET);
		if (bi.biCompression == 0 && bi.biPlanes == 1 && bi.biBitCount == 0x18) {
			rev = bi.biHeight >= 0;
			bi.biHeight = abs(bi.biHeight);
			buf = (unsigned char*) m_alloc(abs(bi.biHeight) * bi.biWidth * 3, "tmp");
			align = bi.biWidth * 3;
			i = 0;
			if (bi.biHeight > 0) {
				do {
					if (!rev) {
						fread(buf + i * (bi.biWidth * 3), 1, bi.biWidth * 3, f);
					}
					else {
						fread(buf + (bi.biHeight - i - 1) * (bi.biWidth * 3), 1, bi.biWidth * 3, f);
					}
					if (align & 3) {
						fseek(f, 4 - (align & 3), SEEK_CUR);
					}
				} while (++i < bi.biHeight);
			}
			fclose(f);
			i = 0;
			if (bi.biWidth * bi.biHeight > 0) {
				p = buf + 2;
				do {
					t = p[-2];
					p[-2] = p[0];
					p[0] = t;
					i++;
					p += 3;
				} while (i < bi.biWidth * bi.biHeight);
			}
			if (s->format == 0x15 || s->format == 0x16) {
				for (y = 0; y < bi.biHeight; y++) {
					for (x = 0; x < bi.biWidth; x++) {
						q = (RGB_COLOR*) buf + y * bi.biWidth + x;
						p = buf + (y * bi.biWidth + x) * 3;
						d = (unsigned char*) ((unsigned int*) s->bits + s->pitch * y + x);
						if (q->b + p[1] + p[0] == 0) {
							d[3] = 0;
						}
						else {
							d[3] = 0xff;
						}
						d[2] = q->r;
						d[1] = q->g;
						d[0] = q->b;
					}
				}
			}
			m_FreeTracked(buf);
			return 1;
		}
		fclose(f);
		return 1;
	}
	return 0;
}
#endif

/* ADDRESS: GOLD 0x00478b40 */
/* ADDRESS: GOLDDE 0x00478b50 */
/* ADDRESS: GOLDTL 0x00475c10 */
/* ADDRESS: GOLDDETL 0x00468290 */
GFX_SURFACE* d2_LoadBmp24Surface(char* name)
{
	GFX_SURFACE d;
	int r;
	int w;
	int h;
	GFX_SURFACE* t;

	memset(&d, 0, sizeof(d));
	r = d2_ReadBmp24Dimensions(name);
	if (r < 0) {
		return 0;
	}
	w = r & 0xffff;
	h = r >> 16;
	if (h < 0) {
		h = abs(h);
	}
	d.width = w;
	d.height = h;
	d.bpp = 0x18;
#ifdef REBREW_GOLD
	t = d2_CreateSurface(&d, 0);
#else
	if (w <= d2_MaxBmpTextureSize && h <= d2_MaxBmpTextureSize) {
		t = d2_CreateSurface(&d, 2);
	}
	else {
		t = d2_CreateSurface(&d, 0x22);
	}
#endif
	if (!t) {
		return 0;
	}
#ifdef REBREW_GOLD
	d2_ReadBmp24Pixels(name, (unsigned char*) t->bits);
#else
	d2_LockSurface(t);
	d2_LoadBmpToSurface(name, t);
	d2_UnlockSurface(t);
#endif
	return t;
}

/* Writes a top-down 24-bit BMP from w*h RGB pixels (rows of at most 1024). */
/* ADDRESS: GOLDTL 0x00475cb0 */
int d2_SaveBMP24(const char* name, int w, int h, unsigned char* pixels)
{
	FILE* fp;
	int y;
	BITMAPFILEHEADER bfh;
	BITMAPINFO bmi;
	RGB_COLOR row[0x400];
	int i;
	unsigned char t;
	unsigned char u;

	bfh.bfType = 0x4d42;
	bfh.bfSize = w * h * 3 + 0x3a;
	bfh.bfReserved2 = 0;
	bfh.bfReserved1 = 0;
	bfh.bfOffBits = 0x3a;
	bmi.bmiColors[0].rgbRed = 0;
	bmi.bmiColors[0].rgbGreen = 0;
	bmi.bmiColors[0].rgbBlue = 0;
	bmi.bmiHeader.biSize = 0x28;
	bmi.bmiHeader.biWidth = w;
	bmi.bmiHeader.biHeight = -h;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biBitCount = 0x18;
	bmi.bmiHeader.biCompression = 0;
	bmi.bmiHeader.biSizeImage = 0;
	bmi.bmiHeader.biYPelsPerMeter = 1;
	bmi.bmiHeader.biXPelsPerMeter = 1;
	bmi.bmiHeader.biClrUsed = 0;
	bmi.bmiHeader.biClrImportant = 0;
	fp = fopen(name, "wb");
	if (fp != 0) {
		fwrite(&bfh, 0xe, 1, fp);
		fwrite(&bmi, 0x2c, 1, fp);
		for (y = 0; y < h; y++) {
			memcpy(row, pixels + y * w * 3, w * 3);
			for (i = 0; i < w; i++) {
				t = row[i].r;
				u = row[i].g;
				row[i].r = row[i].b;
				row[i].g = u;
				row[i].b = t;
			}
			fwrite(row, w * 3, 1, fp);
		}
		fclose(fp);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00475e20 */
int d2_WriteBmpFile(char* path, int width, int height, unsigned char* pixels, unsigned char* palette)
{
	BITMAPFILEHEADER header;
	BITMAPINFOHEADER info;
	unsigned char colors[1024];
	FILE* fp;
	int i;

	header.bfType = 0x4d42;
	header.bfSize = height * width + 0x436;
	header.bfReserved2 = 0;
	header.bfReserved1 = 0;
	header.bfOffBits = 0x436;
	for (i = 0; i < 255; i++) {
		colors[i * 4] = palette[i * 3 + 2];
		colors[i * 4 + 1] = palette[i * 3 + 1];
		colors[i * 4 + 2] = palette[i * 3];
		colors[i * 4 + 3] = 0;
	}
	info.biWidth = width;
	info.biSize = sizeof(info);
	info.biHeight = -height;
	info.biPlanes = 1;
	info.biBitCount = 8;
	info.biCompression = 0;
	info.biSizeImage = 0;
	info.biYPelsPerMeter = 1;
	info.biXPelsPerMeter = 1;
	info.biClrUsed = 0;
	info.biClrImportant = 0;
	fp = fopen(path, "wb");
	if (fp != 0) {
		fwrite(&header, 14, 1, fp);
		fwrite(&info, 0x428, 1, fp);
		fwrite(pixels, width * height, 1, fp);
		fclose(fp);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00475f40 */
void d2_FillSurfaceConst(int dst_x, int dst_y, int w, int h, int src, int src_x, int src_y, GFX_SURFACE* img)
{
	int y;
	int x;

	for (y = 0; y < h; y++) {
		for (x = 0; x < w; x++) {
			((short*) img->bits)[img->pitch * y + x] = 0xff;
		}
	}
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00478bc0 */
/* ADDRESS: GOLDDE 0x00478bd0 */
void d2_CopyRgb24ToSurface16(
	int unused1,
	int unused2,
	unsigned int width,
	unsigned int height,
	const unsigned char* pixels,
	int unused6,
	int unused7,
	GFX_SURFACE* surface
)
{
	unsigned int x;
	unsigned int y;
	unsigned int color;

	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			color = d2_PackColorForPixelFormat(
				pixels[y * width * 3 + x * 3],
				pixels[y * width * 3 + x * 3 + 1],
				pixels[y * width * 3 + x * 3 + 2]
			);
			((unsigned short*) surface->bits)[y * surface->pitch + x] = color;
		}
	}
}

/* ADDRESS: GOLD 0x00478c40 */
/* ADDRESS: GOLDDE 0x00478c50 */
void d2_CopySurface16ToRgb24(
	int unused1,
	int unused2,
	unsigned int width,
	unsigned int height,
	const unsigned short* surface,
	int unused6,
	int unused7,
	unsigned char* pixels
)
{
	unsigned int x;
	unsigned int y;

	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			gfx_UnpackPixelRgb(
				surface[y * dd_SurfacePitchPixels + x],
				&pixels[y * width * 3 + x * 3],
				&pixels[y * width * 3 + x * 3 + 1],
				&pixels[y * width * 3 + x * 3 + 2]
			);
		}
	}
}

typedef struct CreateSurfaceLocals {
	GFX_HANDLE* dd_DDSOne;
	DDCOLORKEY ddck;
	DDSURFACEDESC2 ddsd;
	DDSURFACEDESC2 ddsd2;
} CreateSurfaceLocals;

/* ADDRESS: GOLD 0x00478cb0 */
/* ADDRESS: GOLDDE 0x00478cc0 */
GFX_SURFACE* d2_CreateSurface(GFX_SURFACE* pSrc, int flags)
{
	CreateSurfaceLocals loc;
	GFX_SURFACE* s;
	DWORD memory;

	loc.ddck.dwColorSpaceLowValue = 0;
	loc.ddck.dwColorSpaceHighValue = 0;

	s = (GFX_SURFACE*) m_alloc(0x40, "gfx:gfx_CreateSurface:s");
	if (s == 0) {
		return 0;
	}

	*s = *pSrc;

	if ((flags & 4) != 0) {
		s->borrowed = 1;
	}
	if ((flags & 1) != 0) {
		s->bpp = (unsigned char) DialogArgument1;
	}

	if (s->handle == 0 && s->borrowed == 0 && (flags & 2) == 0) {
		s->bits = m_alloc(s->height * (s->pitch_bytes = (s->bpp >> 3) * s->width), "gfx:gfx_CreateSurface:s->data");
	}

	if (s->borrowed != 0 && s->handle != 0) {
		loc.ddsd2.dwSize = 0x7c;
		s->handle->vtbl->GetSurfaceDesc(s->handle, &loc.ddsd2);
		s->height = (int) loc.ddsd2.dwHeight;
		s->width = (int) loc.ddsd2.dwWidth;
		s->bpp = (unsigned char) loc.ddsd2.ddpfPixelFormat.dwRGBBitCount;
		s->pitch_bytes = (int) loc.ddsd2.lPitch;
		s->bits = 0;
	}

	if ((flags & 2) != 0 && s->borrowed == 0) {
		memset(&loc.ddsd, 0, sizeof(loc.ddsd));
		loc.ddsd.dwSize = 0x7c;

		if ((flags & 1) != 0) {
			g_631208->vtbl->GetSurfaceDesc(g_631208, &loc.ddsd);
			loc.ddsd.dwFlags = 0x1007;
			if (flags & 8) {
				loc.ddsd.dwCaps = 0x840;
			}
			else {
				loc.ddsd.dwCaps = 0x40;
			}
			loc.ddsd.dwHeight = (DWORD) s->height;
			loc.ddsd.dwWidth = (DWORD) s->width;
		}
		else {
			loc.ddsd.dwFlags = 0x1007;
			if (flags & 8) {
				memory = 0x800;
			}
			else {
				memory = 0;
			}
			loc.ddsd.dwCaps = memory | 0x40;
			loc.ddsd.dwHeight = (DWORD) s->height;
			loc.ddsd.dwWidth = (DWORD) s->width;
			loc.ddsd.ddpfPixelFormat.dwSize = 0x20;
			switch (s->bpp) {
			case 8:
				loc.ddsd.ddpfPixelFormat.dwFlags = 0x60;
				break;
			case 15:
				loc.ddsd.ddpfPixelFormat.dwFlags = 0x40;
				loc.ddsd.ddpfPixelFormat.dwRBitMask = 0x7c00;
				loc.ddsd.ddpfPixelFormat.dwGBitMask = 0x3e0;
				loc.ddsd.ddpfPixelFormat.dwBBitMask = 0x1f;
				loc.ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = 0;
				break;
			case 16:
				loc.ddsd.ddpfPixelFormat.dwFlags = 0x40;
				loc.ddsd.ddpfPixelFormat.dwRBitMask = 0xf800;
				loc.ddsd.ddpfPixelFormat.dwGBitMask = 0x7e0;
				loc.ddsd.ddpfPixelFormat.dwBBitMask = 0x1f;
				loc.ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = 0;
				break;
			}
			loc.ddsd.ddpfPixelFormat.dwRGBBitCount = (DWORD) s->bpp;
		}

		d3d_LastResult = (int) g_631204->vtbl->CreateSurface(g_631204, &loc.ddsd, &loc.dd_DDSOne, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d2.v1\\GFX.C",
				0x43f,
				"dd_DD->lpVtbl->CreateSurface( dd_DD, &ddsd, &dd_DDSOne, NULL )"
			);
		}

		dd_SetSurfaceStringTag(loc.dd_DDSOne, "gfx_CreateSurface", 0);
		s->handle = loc.dd_DDSOne;

		loc.dd_DDSOne->vtbl->SetColorKey(loc.dd_DDSOne, 8, &loc.ddck);

		if (loc.dd_DDSOne == 0) {
			m_FreeTracked(s);
			return 0;
		}

		loc.ddsd2.dwSize = 0x7c;
		s->handle->vtbl->GetSurfaceDesc(s->handle, &loc.ddsd2);
		s->height = (int) loc.ddsd2.dwHeight;
		s->width = (int) loc.ddsd2.dwWidth;
		s->bpp = (unsigned char) loc.ddsd2.ddpfPixelFormat.dwRGBBitCount;
		s->pitch_bytes = (int) loc.ddsd2.lPitch;
	}

	s->clip_left = 0;
	s->pitch = s->pitch_bytes / (s->bpp >> 3);
	s->clip_right = pSrc->width;
	s->clip_top = 0;
	s->clip_bottom = pSrc->height;
	return s;
}
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00478fb0 */
/* ADDRESS: GOLDDE 0x00478fc0 */
int d2_ReleaseSurface(GFX_SURFACE* surface)
{
	if (surface == 0) {
		return 0;
	}
	if (surface->locked != 0) {
		d2_UnlockSurface(surface);
	}
	if (surface->borrowed == 0) {
		if (surface->bits != 0) {
			m_FreeTracked(surface->bits);
			surface->bits = 0;
		}
		if (surface->handle != 0) {
			dd_ReleaseSurface(surface->handle);
		}
	}
	m_FreeTracked(surface);
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00475f80 */
/* ADDRESS: GOLDDETL 0x00468330 */
int d2_ReleaseSurface(GFX_SURFACE* surface)
{
	if (surface == 0) {
		return 0;
	}
	if (surface->locked != 0) {
		d2_UnlockSurface(surface);
	}
	if (surface->borrowed == 0) {
		if (surface->level != 0) {
			surface->level->vtbl->Release(surface->level);
		}
		if (surface->handle != 0) {
			surface->handle->vtbl->Release(surface->handle);
		}
	}
	m_FreeTracked(surface);
	return 1;
}
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00479010 */
/* ADDRESS: GOLDDE 0x00479020 */
int d2_LockSurface(GFX_SURFACE* s)
{
	DDSURFACEDESC2 ddsd;
	GFX_HANDLE* surf;
	int mode;

	if (s == 0) {
		return 0;
	}
	if (s->locked == 0) {
		surf = s->handle;
		if (surf != 0) {
			memset(&ddsd, 0, sizeof(ddsd));
			mode = dd_DisplayMode;
			ddsd.dwSize = 0x7c;
			if (mode == 3) {
				d3d_LastResult = surf->vtbl->Lock(surf, 0, &ddsd, 1, 0);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\d2.v1\\GFX.C",
						0x49a,
						"s->DDSurface->lpVtbl->Lock( s->DDSurface, NULL, &ddsd, DDLOCK_WAIT, NULL )"
					);
				}
			}
			else {
				d3d_LastResult = surf->vtbl->Lock(surf, 0, &ddsd, 0x801, 0);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\d2.v1\\GFX.C",
						0x49c,
						"s->DDSurface->lpVtbl->Lock( s->DDSurface, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK, NULL )"
					);
				}
			}
			s->bits = ddsd.lpSurface;
		}
		s->locked = 1;
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00475fd0 */
/* ADDRESS: GOLDDETL 0x00468380 */
int d2_LockSurface(GFX_SURFACE* surface)
{
	GFX_LOCKED_RECT lockedRect;

	if (surface == 0 || surface->valid == 0) {
		return 0;
	}
	if (surface->locked != 0) {
		return 1;
	}
	if (surface->handle != 0) {
		surface->handle->vtbl->LockRect(surface->handle, 0, &lockedRect, 0, 0);
		surface->bits = lockedRect.bits;
		surface->pitch_bytes = lockedRect.pitch;
		surface->pitch = lockedRect.pitch / (surface->bpp >> 3);
	}
	else if (surface->level != 0) {
		if (surface->level->vtbl->LockRect(surface->level, &lockedRect, 0, 0) < 0) {
			return 0;
		}
		surface->bits = lockedRect.bits;
		surface->pitch_bytes = lockedRect.pitch;
		surface->pitch = lockedRect.pitch / (surface->bpp >> 3);
	}
	surface->locked = 1;
	return 1;
}
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x004790d0 */
/* ADDRESS: GOLDDE 0x004790e0 */
int d2_UnlockSurface(GFX_SURFACE* surface)
{
	if (surface->locked == 0) {
		return 0;
	}
	if (surface->handle != 0) {
		d3_UnlockSurface(surface->handle);
		surface->bits = 0;
	}
	surface->locked = 0;
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00476060 */
/* ADDRESS: GOLDDETL 0x00468410 */
int d2_UnlockSurface(GFX_SURFACE* surface)
{
	if (surface->locked == 0) {
		return 0;
	}
	if (surface->handle != 0) {
		surface->handle->vtbl->UnlockRect(surface->handle, 0);
		surface->bits = 0;
		surface->pitch_bytes = 0;
		surface->pitch = 0;
	}
	else if (surface->level != 0) {
		surface->level->vtbl->UnlockRect(surface->level);
		surface->bits = 0;
		surface->pitch_bytes = 0;
		surface->pitch = 0;
	}
	surface->locked = 0;
	return 1;
}
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00479110 */
/* ADDRESS: GOLDDE 0x00479120 */
int d2_QuerySurfaceDesc(GFX_SURFACE* surface, DDSURFACEDESC2* desc)
{
	GFX_HANDLE* handle;
	int result;

	if (surface->handle == 0) {
		return 0;
	}
	desc->dwSize = 0x7c;
	handle = surface->handle;
	result = handle->vtbl->GetSurfaceDesc(handle, desc);
	return result == 0;
}
#else
/* ADDRESS: GOLDTL 0x004760c0 */
/* ADDRESS: GOLDDETL 0x00468470 */
int d2_GetSurfaceDesc(GFX_SURFACE* surface, GFX_LEVEL_DESC* desc)
{
	GFX_HANDLE* com;

	com = surface->handle;
	if (com == 0) {
		return 0;
	}
	return com->vtbl->GetLevelDesc(com, 0, desc) == 0;
}

/* ADDRESS: GOLDTL 0x004760e0 */
/* ADDRESS: GOLDDETL 0x00468490 */
int d2_UpdateTextureBytes(GFX_SURFACE* tex)
{
	GFX_LEVEL_DESC desc;

	if (d2_GetSurfaceDesc(tex, &desc) != 0) {
		tex->bytes = desc.size + 0x5c;
		return 1;
	}
	return 0;
}

/* SIZE 0x1c */
typedef struct BlitVert {
	float x;
	float y;
	float z;
	float w;
	int color;
	float u;
	float v;
} BlitVert;

/* SIZE 0xa8 */
typedef struct BlitVerts {
	BlitVert v[6];
} BlitVerts;

/* SIZE 0xac */
typedef struct BlitQuad {
	BlitVerts vs;
	void* texture;
} BlitQuad;

/* IDirect3DVertexBuffer8 view. */
typedef struct BlitVB BlitVB;
typedef struct BlitVBVtbl {
	char pad0[0x2c];
	long(__stdcall* Lock)(BlitVB*, unsigned int, unsigned int, void**, unsigned long);
	long(__stdcall* Unlock)(BlitVB*);
} BlitVBVtbl;
struct BlitVB {
	BlitVBVtbl* vtbl;
};

/* ID3DXRenderToSurface view. */
typedef struct BlitRTS BlitRTS;
typedef struct BlitRTSVtbl {
	char pad0[0x14];
	long(__stdcall* BeginScene)(BlitRTS*, void*, const float*);
	long(__stdcall* EndScene)(BlitRTS*);
} BlitRTSVtbl;
struct BlitRTS {
	BlitRTSVtbl* vtbl;
};

/* IDirect3DDevice8 view. */
typedef struct BlitDevice BlitDevice;
typedef struct BlitDeviceVtbl {
	char pad0[0x70];
	long(__stdcall* CopyRects)(BlitDevice*, void*, const int*, unsigned int, void*, const int*);
	char pad74[0x90 - 0x74];
	long(__stdcall* Clear)(BlitDevice*, unsigned long, const int*, unsigned long, unsigned long, float, unsigned long);
	char pad94[0xc8 - 0x94];
	long(__stdcall* SetRenderState)(BlitDevice*, int, unsigned long);
	char padcc[0xf4 - 0xcc];
	long(__stdcall* SetTexture)(BlitDevice*, unsigned long, void*);
	char padf8[0x118 - 0xf8];
	long(__stdcall* DrawPrimitive)(BlitDevice*, int, unsigned int, unsigned int);
	char pad11c[0x130 - 0x11c];
	long(__stdcall* SetVertexShader)(BlitDevice*, unsigned long);
	char pad134[0x14c - 0x134];
	long(__stdcall* SetStreamSource)(BlitDevice*, unsigned int, BlitVB*, unsigned int);
} BlitDeviceVtbl;
struct BlitDevice {
	BlitDeviceVtbl* vtbl;
};

#define BLIT_DEVICE ((BlitDevice*) d3_Direct3DDevice8)
#define BLIT_VB ((BlitVB*) tp_d2_QuadVertexBuffer)
#define BLIT_RTS ((BlitRTS*) d2_RenderToSurface)

int d2_BuildQuadVertices(int x, int y, int w, int h, BlitQuad* out);

/* ADDRESS: GOLDTL 0x00476120 */
/* ADDRESS: GOLDDETL 0x004684d0 */
int d2_BlitSurfaceCore(
	int src_x,
	int src_y,
	int width,
	int height,
	GFX_SURFACE* src,
	int dst_x,
	int dst_y,
	GFX_SURFACE* dst
)
{
	GFX_LEVEL* src_surface;
	GFX_LEVEL* dst_surface;
	int area[6];
	int point[2];
	BlitQuad quad;

	if ((dst->flags & 0x10) != 0 && d2_RenderToSurface != 0) {
		if (d2_BuildQuadVertices(src_x, src_y, width, height, &quad) == 0) {
			return 0;
		}
		quad.texture = src->handle;
		/* The native frame keeps the locked vertex pointer in src_surface's slot. */
		if (BLIT_VB->vtbl->Lock(BLIT_VB, 0, 0x18, (void**) &src_surface, 0x2000) < 0) {
			return 0;
		}
		*(BlitVerts*) src_surface = quad.vs;
		BLIT_VB->vtbl->Unlock(BLIT_VB);
		BLIT_DEVICE->vtbl->SetStreamSource(BLIT_DEVICE, 0, BLIT_VB, 0x1c);
		BLIT_DEVICE->vtbl->SetVertexShader(BLIT_DEVICE, 0x144);
		d3_SetRenderMaterialState(0xfe, 0, 0, 1, 1);
		BLIT_DEVICE->vtbl->SetRenderState(BLIT_DEVICE, 7, 0);
		/* D3DVIEWPORT8 */
		area[0] = 0;
		area[1] = 0;
		area[2] = dst->texture_width;
		area[3] = dst->texture_height;
		((float*) area)[5] = 1.0f;
		((float*) area)[4] = 0.0f;
		if (BLIT_RTS->vtbl->BeginScene(BLIT_RTS, dst->level, (float*) area) >= 0) {
			BLIT_DEVICE->vtbl->SetRenderState(BLIT_DEVICE, 7, 0);
			BLIT_DEVICE->vtbl->Clear(BLIT_DEVICE, 0, 0, 1, 0xff, 1.0f, 0);
			BLIT_DEVICE->vtbl->SetTexture(BLIT_DEVICE, 0, src->handle);
			BLIT_DEVICE->vtbl->DrawPrimitive(BLIT_DEVICE, 4, 0, 2);
			BLIT_RTS->vtbl->EndScene(BLIT_RTS);
		}
		BLIT_DEVICE->vtbl->SetRenderState(BLIT_DEVICE, 7, 1);
		return 1;
	}

	point[0] = dst_x;
	point[1] = dst_y;
	area[0] = src_x;
	area[1] = src_y;
	area[3] = src_y + height;
	area[2] = src_x + width;
	if (dst->handle != 0 && dst->level == 0) {
		if (dst->handle->vtbl->GetSurfaceLevel(dst->handle, 0, &dst_surface) != 0) {
			return 0;
		}
		dst->level = dst_surface;
	}
	else {
		dst_surface = dst->level;
	}
	if (src->handle != 0 && src->level == 0) {
		if (src->handle->vtbl->GetSurfaceLevel(src->handle, 0, &src_surface) != 0) {
			return 0;
		}
		src->level = src_surface;
	}
	else {
		src_surface = src->level;
	}
	BLIT_DEVICE->vtbl->CopyRects(BLIT_DEVICE, src_surface, area, 1, dst_surface, point);
	return 1;
}
#endif

/* ADDRESS: GOLD 0x00479140 */
/* ADDRESS: GOLDTL 0x004763e0 */
/* ADDRESS: GOLDDETL 0x00468790 */
/* ADDRESS: GOLDDE 0x00479150 */
int d2_BlitSurface(int x, int y, int w, int h, GFX_SURFACE* src, int sx, int sy, GFX_SURFACE* dst, int flags)
{
#if defined(REBREW_GOLD)
	RECT destination;
	RECT source;
	unsigned long blit_flags;
#else
	unsigned char shift = 3;
#endif
	int dstLocked;
	int srcLocked;
	int sbase;
	int dbase;

	if (sy < dst->clip_top) {
		y += dst->clip_top - sy;
		h -= dst->clip_top - sy;
		sy = dst->clip_top;
	}
	if (sx < dst->clip_left) {
		x += dst->clip_left - sx;
		w -= dst->clip_left - sx;
		sx = dst->clip_left;
	}
	if (y < src->clip_top) {
		h -= src->clip_top - y;
		y = src->clip_top;
	}
	if (x < src->clip_left) {
		w -= src->clip_left - x;
		x = src->clip_left;
	}
	if (sy + h > dst->clip_bottom) {
		h = dst->clip_bottom - sy;
	}
	if (y + h > src->clip_bottom) {
		h = src->clip_bottom - y;
	}
	if (sx + w > dst->clip_right) {
		w = dst->clip_right - sx;
	}
	if (x + w > src->clip_right) {
		w = src->clip_right - x;
	}
	if (h <= 0 || w <= 0) {
		return 0;
	}
#if defined(REBREW_GOLD)
	sbase = src->pitch_bytes * y + (src->bpp >> 3) * x;
	dbase = dst->pitch_bytes * sy + (dst->bpp >> 3) * sx;
	dstLocked = dst->locked;
	if ((srcLocked = src->locked, dst->handle != 0) && src->handle != 0 && dst->memory_only == 0 &&
		src->memory_only == 0) {
		if (dstLocked) {
			d2_UnlockSurface(dst);
		}
		if (src->locked) {
			d2_UnlockSurface(src);
		}

		source.top = y;
		source.bottom = y + h;
		source.left = x;
		source.right = x + w;
		destination.right = sx + w;
		destination.bottom = sy + h;
		destination.left = sx;
		destination.top = sy;
		blit_flags = 0x1000000UL;
		if (flags & 1) {
			blit_flags = 0x1008000UL;
		}
		if (dst->handle->vtbl->Blt(dst->handle, &destination, src->handle, &source, blit_flags, 0) != 0) {
			return 0;
		}
		if (d3d_LastResult != (int) 0x80004001) {
			goto restore_locks;
		}
		dst->memory_only = 1;
		src->memory_only = 1;
		d2_LockSurface(dst);
		d2_LockSurface(src);
		for (y = 0; y < h; y++) {
			memcpy(
				dst->bits + dst->pitch_bytes * y + dbase,
				src->bits + src->pitch_bytes * y + sbase,
				(src->bpp >> 3) * w
			);
		}
		goto restore_locks;
	}
	d2_LockSurface(dst);
	d2_LockSurface(src);
	for (y = 0; y < h; y++) {
		memcpy(dst->bits + dst->pitch_bytes * y + dbase, src->bits + src->pitch_bytes * y + sbase, (src->bpp >> 3) * w);
	}
restore_locks:
	if (dstLocked) {
		d2_LockSurface(dst);
	}
	else {
		d2_UnlockSurface(dst);
	}
	if (srcLocked) {
		d2_LockSurface(src);
	}
	else {
		d2_UnlockSurface(src);
	}
#else
	dstLocked = dst->locked;
	srcLocked = src->locked;
	sbase = src->pitch_bytes * y + (src->bpp >> 3) * x;
	dbase = dst->pitch_bytes * sy + (dst->bpp >> 3) * sx;
	if (((dst->handle != 0 && src->handle != 0) || (dst->level != 0 && src->level != 0)) && dst->memory_only == 0 &&
		src->memory_only == 0) {
		if (d2_BlitSurfaceCore(x, y, w, h, src, sx, sy, dst) == 0) {
			return 0;
		}
	}
	else if (d2_LockSurface(dst) != 0 && d2_LockSurface(src) != 0) {
		sbase = src->pitch_bytes * y + (src->bpp >> 3) * x;
		dbase = dst->pitch_bytes * sy + (dst->bpp >> shift) * sx;
		for (y = 0; y < h; y++) {
			memcpy(
				dst->bits + dst->pitch_bytes * y + dbase,
				src->pitch_bytes * y + sbase + src->bits,
				(src->bpp >> 3) * w
			);
		}
	}
	if (dstLocked) {
		d2_LockSurface(dst);
	}
	else {
		d2_UnlockSurface(dst);
	}
	if (srcLocked) {
		d2_LockSurface(src);
	}
	else {
		d2_UnlockSurface(src);
	}
#endif
	return 1;
}

/* ADDRESS: GOLDTL 0x00476620 */
/* ADDRESS: GOLDDETL 0x004689d0 */
/* ADDRESS: GOLDDE 0x00479480 */
void d2_BlitSurfaceToSurface(
	int src_x,
	int src_y,
	int width,
	int height,
	GFX_SURFACE* src,
	int dst_x,
	int dst_y,
	GFX_SURFACE* dst
)
{
	d2_BlitSurface(src_x, src_y, width, height, src, dst_x, dst_y, dst, 0);
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x004794b0 */
/* ADDRESS: GOLDDE 0x004794c0 */
int d2_BlitSurfaceClipped(int x, int y, int w, int h, GFX_SURFACE* s, int sx, int sy, GFX_HANDLE* dds)
{
	RECT dst;
	RECT src;
	int locked;

	if (y < 0) {
		h = h + y;
		y = 0;
	}
	if (x < 0) {
		w = w + x;
		x = 0;
	}
	if (sx < 0) {
		x = x - sx;
		w = w + sx;
		sx = 0;
	}
	if (sy < 0) {
		y = y - sy;
		h = h + sy;
		sy = 0;
	}
	if (y + h > s->clip_bottom) {
		h = s->clip_bottom - y;
	}
	if (x + w > s->clip_right) {
		w = s->clip_right - x;
	}
	if (h != 0 && w != 0) {
		locked = s->locked;
		if (s->handle != 0 && s->memory_only == 0) {
			if (locked != 0) {
				d2_UnlockSurface(s);
			}
			src.left = x;
			src.top = y;
			src.bottom = y + h;
			src.right = x + w;
			dst.left = sx;
			dst.right = w + sx;
			dst.top = sy;
			dst.bottom = h + sy;
			if (dds->vtbl->Blt(dds, &dst, s->handle, &src, 0x1000000, 0) != 0) {
				return 0;
			}
		}
		if (locked != 0) {
			d2_LockSurface(s);
			return 1;
		}
		d2_UnlockSurface(s);
		return 1;
	}
	return 0;
}
#endif

#ifdef REBREW_GOLD
typedef GFX_HANDLE GFX_BLIT_SOURCE;
typedef GFX_SURFACE GFX_BLIT_TARGET;
#else
typedef GFX_SURFACE GFX_BLIT_SOURCE;
typedef GFX_HANDLE GFX_BLIT_TARGET;
#endif

/* ADDRESS: GOLD 0x00479600 */
/* ADDRESS: GOLDDE 0x00479610 */
int d2_BlitSurfaceToTexture(int x, int y, int w, int h, GFX_BLIT_SOURCE* t, int sx, int sy, GFX_BLIT_TARGET* target)
{
#if defined(REBREW_GOLD)
	RECT source;
	RECT destination;
	GFX_HANDLE* surface;
#else
	GFX_SURFACE d;
	GFX_LEVEL* level;
	int locked;
	GFX_SURFACE* img;
#endif

	if (y < 0) {
		h += y;
		y = 0;
	}
	if (x < 0) {
		w += x;
		x = 0;
	}
	if (sx < 0) {
		x -= sx;
		w += sx;
		sx = 0;
	}
	if (sy < 0) {
		y -= sy;
		h += sy;
		sy = 0;
	}
#if defined(REBREW_GOLD)
	if (h == 0 || w == 0) {
		return 0;
	}
	if (t != 0) {
		source.left = x;
		source.top = y;
		source.bottom = y + h;
		source.right = x + w;
		destination.left = sx;
		destination.top = sy;
		destination.bottom = sy + h;
		destination.right = sx + w;
		surface = target->handle;
		surface->vtbl->Blt(surface, &destination, t, &source, 0x1000000UL, 0);
	}
#else
	if (y + h > t->clip_bottom) {
		h = t->clip_bottom - y;
	}
	if (x + w > t->clip_right) {
		w = t->clip_right - x;
	}
	if (h == 0 || w == 0) {
		return 0;
	}
	locked = t->locked;
	if (t->handle != 0 && t->memory_only == 0) {
		if (t->level == 0) {
			if (t->handle->vtbl->GetSurfaceLevel(t->handle, 0, &level) != 0) {
				return 0;
			}
			t->level = level;
		}
		else {
			level = t->level;
		}
		memset(&d, 0, sizeof(d));
		d.borrowed = 1;
		d.handle = target;
		img = d2_CreateSurface(&d, 4);
		if (d2_BlitSurfaceCore(x, y, w, h, t, sx, sy, img) == 0) {
			return 0;
		}
		d2_ReleaseSurface(img);
	}
	if (locked != 0) {
		d2_LockSurface(t);
	}
	else {
		d2_UnlockSurface(t);
	}
#endif
	return 1;
}

#ifndef REBREW_GOLD
/* ADDRESS: GOLDDETL 0x00468a10 */
int d2_BlitBufferToSurface(int x, int y, int w, int h, GFX_HANDLE* src, int sx, int sy, GFX_SURFACE* t)
{
	GFX_SURFACE d;
	GFX_LEVEL* level;
	GFX_SURFACE* img;

	if (y < 0) {
		h += y;
		y = 0;
	}
	if (x < 0) {
		w += x;
		x = 0;
	}
	if (sx < 0) {
		x -= sx;
		w += sx;
		sx = 0;
	}
	if (sy < 0) {
		y -= sy;
		h += sy;
		sy = 0;
	}
	if (h == 0 || w == 0 || src == 0 || t == 0 || t->handle == 0) {
		return 0;
	}
	if (t->level == 0) {
		if (t->handle->vtbl->GetSurfaceLevel(t->handle, 0, &level) != 0) {
			return 0;
		}
		t->level = level;
	}
	else {
		level = t->level;
	}
	memset(&d, 0, sizeof(d));
	d.borrowed = 1;
	d.handle = src;
	img = d2_CreateSurface(&d, 4);
	if (level == 0 || img == 0) {
		return 0;
	}
	if (d2_BlitSurfaceCore(x, y, w, h, img, sx, sy, t) == 0) {
		return 0;
	}
	d2_ReleaseSurface(img);
	return 1;
}
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x004796b0 */
/* ADDRESS: GOLDDE 0x004796c0 */
int d2_ClearSurface(GFX_SURFACE* surface)
{
	DDBLTFX effects;
	int saved;
	GFX_HANDLE* object;
	if (surface == 0) {
		return 0;
	}
	saved = surface->locked;
	if (surface->handle == 0) {
		if (saved != 0) {
			d2_LockSurface(surface);
		}
		memset(surface->bits, 0, surface->pitch_bytes * surface->height);
	}
	else {
		if (saved != 0) {
			d2_UnlockSurface(surface);
		}
		memset(&effects, 0, sizeof(effects));
		effects.dwFillColor = 0;
		effects.dwSize = 0x64;
		object = surface->handle;
		object->vtbl->Blt(object, 0, 0, 0, 0x1000400, &effects);
	}
	if (saved != 0) {
		d2_LockSurface(surface);
	}
	else {
		d2_UnlockSurface(surface);
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00476970 */
/* ADDRESS: GOLDDETL 0x00468b90 */
int d2_ClearSurface(GFX_SURFACE* tex)
{
	int was_locked;

	if (!tex) {
		return 0;
	}
	was_locked = tex->locked;
	if (!was_locked) {
		d2_LockSurface(tex);
	}
	if (tex->bits) {
		if (tex->bpp == 0x10) {
			memset(tex->bits, 0, tex->texture_width * tex->height * 2);
		}
		else if (tex->bpp == 0x18) {
			memset(tex->bits, 0, tex->texture_width * tex->height * 3);
		}
		else if (tex->bpp == 0x20) {
			memset(tex->bits, 0, tex->texture_width * tex->height * 4);
		}
		if (was_locked) {
			d2_LockSurface(tex);
		}
		else {
			d2_UnlockSurface(tex);
		}
	}
	return 1;
}
#endif

/* ADDRESS: GOLD 0x00479770 */
/* ADDRESS: GOLDDE 0x00479780 */
/* ADDRESS: GOLDTL 0x00476a00 */
GFX_SURFACE* d2_CloneSurface(GFX_SURFACE* req)
{
	GFX_SURFACE copy;
	GFX_SURFACE* r;

	copy = *req;
	copy.handle = 0;
	copy.bits = 0;
	r = d2_CreateSurface(&copy, req->flags);
	d2_BlitSurfaceToSurface(0, 0, r->width, r->height, req, 0, 0, r);
	return r;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x004797c0 */
/* ADDRESS: GOLDDE 0x004797d0 */
int d2_ClearSurfaceClippedRect(int x, int y, int width, int height, GFX_SURFACE* surface)
{
	DDBLTFX fx;
	RECT rc;
	int handle;

	if (surface == 0) {
		return 0;
	}

	handle = surface->locked;
	if (handle != 0) {
		d2_UnlockSurface(surface);
	}

	if (surface->handle == 0) {
		memset(surface->bits, 0, surface->pitch_bytes * surface->height);
	}
	else {
		if (x < surface->clip_left) {
			x = surface->clip_left;
		}
		rc.left = x;
		rc.top = y;
		rc.right = rc.left + width;
		rc.bottom = y + height;
		if (rc.right > surface->width - 1) {
			rc.right = surface->width;
		}
		if (rc.bottom > surface->height - 1) {
			rc.bottom = surface->height;
		}
		if (rc.left < surface->width && y < surface->height) {
			memset(&fx, 0, sizeof(fx));
			fx.dwFillColor = 0;
			fx.dwSize = sizeof(fx);
			surface->handle->vtbl->Blt(surface->handle, &rc, 0, 0, 0x1000400, &fx);
		}
	}

	if (handle != 0) {
		d2_LockSurface(surface);
		return 1;
	}
	d2_UnlockSurface(surface);
	return 1;
}
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x004798e0 */
/* ADDRESS: GOLDDE 0x004798f0 */
void d2_ReadSurfacePixel(int x, int y, GFX_SURFACE* s, unsigned char* dst)
{
	int n;
	unsigned char c0, c1, c2;

	n = s->bpp >> 3;
	switch (s->bpp) {
	case 15:
	case 16:
		gfx_UnpackPixelRgb(((unsigned short*) s->bits)[s->pitch * y + x], &c0, &c1, &c2);
		break;
	case 24:
		c0 = s->bits[(s->pitch * y + x) * n];
		c1 = s->bits[(s->pitch * y + x) * n + 1];
		c2 = s->bits[(s->pitch * y + x) * n + 2];
		break;
	case 32:
		c0 = s->bits[(s->pitch * y + x) * 4];
		c1 = s->bits[(s->pitch * y + x) * 4 + 4];
		c2 = s->bits[(s->pitch * y + x) * 4 + 8];
		break;
	}
	dst[0] = c0;
	dst[1] = c1;
	dst[2] = c2;
}
#else
/* ADDRESS: GOLDTL 0x00476a50 */
/* ADDRESS: GOLDDETL 0x00468c20 */
void d2_ReadSurfacePixel(int x, int y, GFX_SURFACE* s, unsigned char* dst)
{
	char* b;
	int off;
	int n;
	unsigned char c0, c1, c2;

	n = s->bpp >> 3;
	switch (s->bpp) {
	case 15:
	case 16:
		/* Dead in the native code: 15/16 and unknown depths share the
		 * exit that stores c0..c2 unset. */
		off = s->pitch * y + x;
		break;
	case 24:
		c0 = s->bits[(s->pitch * y + x) * n];
		c1 = s->bits[(s->pitch * y + x) * n + 1];
		c2 = s->bits[(s->pitch * y + x) * n + 2];
		break;
	case 32:
		off = s->pitch * y + x;
		b = s->bits + off * 4;
		c0 = b[2];
		c1 = b[1];
		c2 = b[0];
		break;
	}
	dst[0] = c0;
	dst[1] = c1;
	dst[2] = c2;
}
#endif

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x004799d0 */
/* ADDRESS: GOLDDE 0x004799e0 */
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, GFX_SURFACE* s)
{
	int c;
	unsigned char n;

	if (s == 0 || x < s->clip_left || x >= s->clip_right || y < s->clip_top || y >= s->clip_bottom) {
		return 0;
	}
	n = s->bpp >> 3;
	c = d2_PackColorForPixelFormat(r, g, b);
	switch (s->bpp) {
	case 8:
		s->bits[s->pitch * y + x] = (r + g + b) / 3;
		break;
	case 15:
	case 16:
		((short*) s->bits)[s->pitch * y + x] = c;
		break;
	case 24:
		s->bits[s->pitch * y + x * n] = r;
		s->bits[s->pitch * y + x * n + 1] = g;
		s->bits[s->pitch * y + x * n + 2] = b;
		break;
	case 32:
		((int*) s->bits)[s->pitch * y + x] = c;
		break;
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00476b10 */
/* ADDRESS: GOLDDETL 0x00468ce0 */
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, GFX_SURFACE* s)
{
	short c;
	char* p;

	if (s == 0 || x < s->clip_left || x >= s->clip_right || y < s->clip_top || y >= s->clip_bottom) {
		return 0;
	}
	c = d2_PackColorForPixelFormat(r, g, b);
	switch (s->bpp) {
	case 8:
		s->bits[s->pitch * y + x] = (r + g + b) / 3;
		break;
	case 15:
	case 16:
		((short*) s->bits)[s->pitch * y + x] = c;
		break;
	case 24:
		p = s->bits + (s->pitch * y + x) * 3;
		p[0] = r;
		p[1] = g;
		p[2] = b;
		break;
	case 32:
		p = s->bits + (s->pitch * y + x) * 4;
		p[3] = 0xff;
		p[2] = r;
		p[1] = g;
		p[0] = b;
		break;
	}
	return 1;
}
#endif

/* ADDRESS: GOLD 0x00479b50 */
/* ADDRESS: GOLDTL 0x00476c70 */
/* ADDRESS: GOLDDE 0x00479b60 */
int d2_WritePixel16(int x, int y, short value, GFX_SURFACE* surface)
{
	((short*) surface->bits)[x + y * surface->pitch] = value;
	return 1;
}

/* ADDRESS: GOLD 0x00479b80 */
/* ADDRESS: GOLDTL 0x00476ca0 */
/* ADDRESS: GOLDDE 0x00479b90 */
int d2_SetPixel16(int x, int y, short value, GFX_SURFACE* img)
{
	if (x >= 0 && x < img->width && y >= 0 && y < img->height && x >= img->clip_left && x < img->clip_right &&
		y >= img->clip_top && y < img->clip_bottom) {
		((short*) img->bits)[img->pitch * y + x] = value;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00476d00 */
void d2_DrawVerticalLine(int x, int y, int height, unsigned char r, unsigned char g, unsigned char b, GFX_SURFACE* surf)
{
	int i;

	for (i = 0; i < height; i++) {
		d2_WriteSurfacePixel(x, i + y, r, g, b, surf);
	}
}

/* ADDRESS: GOLDTL 0x00476d50 */
void d2_DrawSurfaceLine(
	int x0,
	int y0,
	int x1,
	int y1,
	unsigned char r,
	unsigned char g,
	unsigned char b,
	GFX_SURFACE* s
)
{
	int n, dx, dy, step[2], d, inc1, inc2;

	if (y0 == y1) {
		if (x1 < x0) {
			x0 -= x1;
			if (x0 > 0) {
				do {
					d2_WriteSurfacePixel(x1++, y0, r, g, b, s);
				} while (--x0);
			}
			return;
		}
		x1 -= x0;
		if (x1 > 0) {
			do {
				d2_WriteSurfacePixel(x0++, y0, r, g, b, s);
			} while (--x1);
		}
		return;
	}
	if (x0 == x1) {
		if (y1 < y0) {
			y0 -= y1;
			if (y0 > 0) {
				do {
					d2_WriteSurfacePixel(x1, y1++, r, g, b, s);
				} while (--y0);
			}
			return;
		}
		if (y1 - y0 > 0) {
			n = y1 - y0;
			do {
				d2_WriteSurfacePixel(x1, y0++, r, g, b, s);
			} while (--n);
		}
		return;
	}
	if (x0 < x1) {
		step[1] = 1;
		dx = x1 - x0;
	}
	else {
		step[1] = -1;
		dx = x0 - x1;
	}
	if (y0 < y1) {
		step[0] = 1;
		dy = y1 - y0;
	}
	else {
		step[0] = -1;
		dy = y0 - y1;
	}
	d2_WriteSurfacePixel(x0, y0, r, g, b, s);
	if (dx > dy) {
		inc1 = 2 * (dy - dx);
		inc2 = 2 * dy;
		d = inc2 - dx;
		do {
			x0 += step[1];
			if (d >= 0) {
				y0 += step[0];
				d += inc1;
			}
			else {
				d += inc2;
			}
			d2_WriteSurfacePixel(x0, y0, r, g, b, s);
		} while (x0 != x1);
		return;
	}
	inc1 = 2 * (dx - dy);
	inc2 = 2 * dx;
	d = inc2 - dy;
	do {
		y0 += step[0];
		if (d >= 0) {
			x0 += step[1];
			d += inc1;
		}
		else {
			d += inc2;
		}
		d2_WriteSurfacePixel(x0, y0, r, g, b, s);
	} while (y0 != y1);
}

/* ADDRESS: GOLD 0x00479be0 */
/* ADDRESS: GOLDTL 0x00476f90 */
/* ADDRESS: GOLDDE 0x00479bf0 */
void d2_DrawSurfaceRect(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, GFX_SURFACE* s)
{
	int i;

	if (b >= 1 && h >= 1) {
		for (i = 0; i < h; i++) {
			d2_WriteSurfacePixel(x, y + i, r, g, b, s);
			d2_WriteSurfacePixel(x + w - 1, y + i, r, g, b, s);
		}
		for (i = 0; i < w; i++) {
			d2_WriteSurfacePixel(x + i, y, r, g, b, s);
			d2_WriteSurfacePixel(x + i, y + h - 1, r, g, b, s);
		}
	}
}

/* ADDRESS: GOLD 0x00479cc0 */
/* ADDRESS: GOLDDE 0x00479cd0 */
/* ADDRESS: GOLDTL 0x00477070 */
/* ADDRESS: GOLDDETL 0x00468e40 */
void d2_SetSurfaceClipRect(int x, int y, int w, int h, GFX_SURFACE* surf)
{
	if (surf != 0) {
		surf->clip_left = x;
		surf->clip_top = y;
		surf->clip_right = x + w;
		surf->clip_bottom = y + h;
	}
}

#ifndef REBREW_GOLD

/* Reads the size and pixel format of the wrapped texture back into the
 * surface record. A separate inline function: with `tex` a parameter and the
 * descriptor local to it, the compiler treats the two as not overlapping, as
 * the native code order needs. */
__inline static void d2_ReadTextureDesc(GFX_SURFACE* tex)
{
	GFX_LEVEL_DESC desc;

	tex->level->vtbl->GetDesc(tex->level, &desc);
	tex->height = desc.height;
	tex->width = desc.width;
	if (desc.format == 0x16) {
		tex->bpp = 0x20;
	}
	else if (desc.format == 0x17) {
		tex->bpp = 0x10;
	}
	tex->bits = 0;
	tex->valid = 0;
}

/* Copies the source descriptor, derives the surface format, rounds the size up to the power of two the device needs and
 * allocates the texture. */
/* ADDRESS: GOLDTL 0x004770a0 */
/* ADDRESS: GOLDDETL 0x00468e70 */
GFX_SURFACE* d2_CreateSurface(GFX_SURFACE* src, int flags)
{
	GFX_SURFACE* tex;
	int width;
	int height;
	int format;
	int rh;
	int rw;
	int n;

	tex = m_alloc(0x5c, "gfx:gfx_CreateSurface:s");
	if (tex == 0) {
		return 0;
	}
	memcpy(tex, src, 0x5c);
	tex->valid = 1;
	tex->flags = flags;
	if (flags & 4) {
		tex->borrowed = 1;
	}
	format = tex->format;
	if (flags & 1) {
		format = d3_RenderPixelFormat;
		tex->bpp = 0;
	}
	else {
		if (tex->bpp == 0x10) {
			format = 0x17;
		}
		else if (tex->bpp == 0x18 || tex->bpp == 0x20) {
			format = 0x15;
			tex->bpp = 0x20;
		}
	}
	if (tex->bpp == 0) {
		if (format != 0x17 && format != 0x19) {
			tex->bpp = 0x20;
		}
		else {
			tex->bpp = 0x10;
		}
	}
	width = tex->width;
	height = tex->height;
	rw = width;
	rh = height;
	if (d2_CreateSurfFlagBit1 != 0) {
		n = 0;
		do {
			if (rw <= 0) {
				break;
			}
			rw >>= 1;
			n++;
		} while (n < 0x18);
		rw = (1U << (n - 1));
		if (rw < width) {
			rw = ((unsigned int) rw * 2U);
		}
		n = 0;
		do {
			if (rh <= 0) {
				break;
			}
			rh >>= 1;
			n++;
		} while (n < 0x18);
		rh = (1U << (n - 1));
		if (rh < height) {
			rh = ((unsigned int) rh * 2U);
		}
	}
	if (d2_CreateSurfFlagBit5 != 0 || (flags & 0x10) != 0) {
		int side;
		side = rw;
		if (rw <= rh) {
			side = rh;
		}
		rh = side;
		rw = side;
	}
	if (tex->borrowed != 0) {
		if (tex->level != 0) {
			d2_ReadTextureDesc(tex);
		}
		if (tex->borrowed != 0) {
			goto done;
		}
	}
	{
		GFX_HANDLE* target;
		GFX_LEVEL_DESC desc;
		target = 0;
		if (flags & 0x10) {
			D3DXCreateTexture(d3_Direct3DDevice8, rw, rh, 1, 1, format, 0, &target);
		}
		else if (flags & 0x20) {
			(*(void(__stdcall**)(void*, int, int, int, GFX_LEVEL**))(*(int*) d3_Direct3DDevice8 + 0x6c))(
				d3_Direct3DDevice8,
				rw,
				rh,
				format,
				&tex->level
			);
			goto created;
		}
		else {
			D3DXCreateTexture(d3_Direct3DDevice8, rw, rh, 1, 0, format, 1, &target);
		}
	created:
		if (target != 0) {
			tex->handle = target;
			if (target->vtbl->GetSurfaceLevel(target, 0, &tex->level) != 0) {
				m_FreeTracked(tex);
				return 0;
			}
		}
		tex->format = format;
		tex->texture_width = rw;
		tex->texture_height = rh;
		d2_GetSurfaceDesc(tex, &desc);
		tex->bytes = desc.size + 0x5c;
	}
done:
	tex->pitch = 0;
	tex->clip_left = 0;
	tex->clip_right = src->width;
	tex->clip_top = 0;
	tex->clip_bottom = src->height;
	return tex;
}

/* ADDRESS: GOLDTL 0x004772e0 */
/* ADDRESS: GOLDDETL 0x004690b0 */
void d2_ClearSurfaceRect(int x, int y, int w, int h, GFX_SURFACE* s)
{
	int locked;
	int i;

	if (s == 0) {
		return;
	}
	locked = s->locked;
	if (d2_LockSurface(s) == 0) {
		return;
	}
	if (s->bpp == 0x10) {
		for (i = 0; i < h; i++) {
			memset(s->bits + ((y + i) * s->pitch + x) * 2, 0, w * 2);
		}
	}
	else if (s->bpp == 0x20) {
		for (i = 0; i < h; i++) {
			memset(s->bits + ((y + i) * s->pitch + x) * 4, 0, w * 4);
		}
	}
	else if (s->bpp == 0x18) {
		for (i = 0; i < h; i++) {
			memset(s->bits + ((y + i) * s->pitch + x) * 3, 0, w * 3);
		}
	}
	if (locked) {
		d2_LockSurface(s);
	}
	else {
		d2_UnlockSurface(s);
	}
}

/* ADDRESS: GOLDTL 0x00477410 */
void d2_FinalizeSurfaceClearNoop(void)
{
}

/* ADDRESS: GOLDTL 0x00477420 */
/* ADDRESS: GOLDDETL 0x004691e0 */
int d2_NextPowerOfTwo(int n)
{
	int i;
	int v;
	int r;

	v = n;
	for (i = 0; i < 24; i++) {
		if (v <= 0) {
			break;
		}
		v >>= 1;
	}
	r = 1 << i;
	if (r < n) {
		r += r;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00469210 */
int d2_CreateRenderToSurface(void)
{
	D3DXCreateRenderToSurface(
		*(int*) &d3_Direct3DDevice8,
		0x100,
		0x100,
		*&d3_RenderPixelFormat,
		0,
		0,
		(int) &d2_RenderToSurface
	);
	return 1;
}

typedef int(__stdcall* D2_COM_RELEASE_FN)(void*);

/* ADDRESS: GOLDDETL 0x00469240 */
void d2_ReleaseRenderToSurface(void)
{
	void* p;

	p = d2_RenderToSurface;
	if (p != 0) {
		*(int*) &d3_LastReleaseRefCount = ((D2_COM_RELEASE_FN) ((int*) *(int*) p)[2])(p);
		*(int*) &d2_RenderToSurface = 0;
	}
}

typedef void(__stdcall* D2_COM_LOST_FN)(int self);

/* ADDRESS: GOLDDETL 0x00469260 */
void d2_OnLostRenderToSurface(void)
{
	int self = (int) d2_RenderToSurface;
	if (self != 0) {
		((D2_COM_LOST_FN) * (void**) (*(int*) self + 0x1c))(self);
	}
}

typedef void(__stdcall* D2_COM_RESET_FN)(void*);

/* ADDRESS: GOLDDETL 0x00469270 */
void d2_ResetRenderToSurface(void)
{
	void* p;

	p = d2_RenderToSurface;
	if (p != 0) {
		(*(D2_COM_RESET_FN) ((int*) *(int*) p)[0x20 / 4])(p);
	}
}

/* ADDRESS: GOLDTL 0x004774c0 */
void d2_LeaveRenderSurfaceUnchanged(void)
{
}

/* ADDRESS: GOLDTL 0x004774d0 */
void d2_LeaveSpriteStateUnchanged(void)
{
}
#endif
