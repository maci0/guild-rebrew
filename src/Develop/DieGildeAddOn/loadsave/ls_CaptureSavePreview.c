#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

typedef struct {
	char pad0[0x10];
	int pitch;
	char pad1[8];
	unsigned short* bits;
} LockedSurface;

/* DDSURFACEDESC2. SIZE 0x7c */
typedef struct {
	unsigned int size;
	unsigned int flags;
	unsigned int height;
	unsigned int width;
	unsigned int pitch;
	unsigned int pad0[4];
	unsigned short* surface;
	unsigned int pad1[11];
	unsigned int bit_count;
	unsigned int red_mask;
	unsigned int green_mask;
	unsigned int blue_mask;
	unsigned int pad2[6];
} SurfaceDesc;

/* Channel masks of the current display mode. */
extern unsigned int dd_RedMask;
extern unsigned int dd_GreenMask;
extern unsigned int dd_BlueMask;

int d2_LockSurface(LockedSurface*);
void d2_UnlockSurface(LockedSurface*);
void d3_ScaleSurface(void* destination, void* source);
#else
/* SIZE 0x5c */
typedef struct {
	int pad0;
	int w;
	int h;
	int pad1[7];
	int fmt;
	int pad2[12];
} TexDesc;

/* SIZE 0x10 */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} Rect;

typedef struct {
	char pad0[0x10];
	int pitch;
	char pad1[8];
	unsigned short* bits;
	char pad2[4];
	void* surf;
} Tex;

#include "Develop/DieGildeAddOn/game/game_data.h"

Tex* d2_CreateSurface(TexDesc*, int);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
long __stdcall D3DXLoadSurfaceFromSurface(void*, void*, Rect*, void*, void*, Rect*, int, unsigned int);
void d2_LockSurface(Tex*);
void d2_UnlockSurface(Tex*);
void d2_ReleaseSurface(Tex*);
#endif

/* Fills the 160x120 preview from the screen. The original client samples 320x240 first. */
/* ADDRESS: GOLD 0x005d72b0 */
/* ADDRESS: GOLDDE 0x005d7160 */
/* ADDRESS: GOLDTL 0x005e3d20 */
/* ADDRESS: GOLDDETL 0x005c5270 */
void ls_CaptureSavePreview(void)
{
#if defined(REBREW_GOLD)
	SurfaceDesc dst;
	SurfaceDesc src;
	float step;
	float x;
	float y;
	unsigned short* pixels;
	int i;
	int row;
	int column;
	int offset;

	i = 0;
	y = 0.0f;
	step = d2_ViewportWidth * (1.0f / 320.0f);
	if (d2_LockSurface((LockedSurface*) d2_ScreenSurface) != 0) {
		pixels = m_alloc(320 * 240 * sizeof(unsigned short), "!f3:ScreenShot");
		for (row = 0; row < 240; row++) {
			x = 0.0f;
			offset = ((LockedSurface*) d2_ScreenSurface)->pitch * (int) y;
			for (column = 0; column < 320; column++) {
				pixels[i++] = ((LockedSurface*) d2_ScreenSurface)->bits[offset + (int) x];
				x += step;
			}
			y += step;
		}
		d2_UnlockSurface((LockedSurface*) d2_ScreenSurface);
		{
			int fill_size = sizeof(src);
			SurfaceDesc* fill_to = &src;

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
		src.size = sizeof(src);
		src.width = 320;
		src.height = 240;
		src.pitch = 320 * sizeof(unsigned short);
		src.surface = pixels;
		src.red_mask = dd_RedMask;
		src.green_mask = dd_GreenMask;
		src.blue_mask = dd_BlueMask;
		src.bit_count = 16;
		{
			int fill_size = sizeof(dst);
			SurfaceDesc* fill_to = &dst;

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
		dst.size = sizeof(dst);
		dst.width = 160;
		dst.height = 120;
		dst.pitch = 160 * sizeof(unsigned short);
		dst.surface = ls_SavePreviewPixels;
		dst.bit_count = 16;
		d3_ScaleSurface(&dst, &src);
		m_FreeTracked(pixels);
	}
#else
	Rect src;
	Rect dst;
	TexDesc d;
	Tex* small;
	Tex* big;
	int x;
	int y;
	int k;

	memset(&d, 0, sizeof(d));
	d.w = 0xa0;
	d.h = 0x78;
	d.fmt = 0x17;
	small = d2_CreateSurface(&d, 0);
	memset(&d, 0, sizeof(d));
	d.w = d2_ViewportWidth;
	d.h = d2_ScreenHeight;
	d.fmt = d3_RenderPixelFormat;
	big = d2_CreateSurface(&d, 0);
	src.left = 0;
	src.top = 0x40;
	src.right = d2_ViewportWidth - 0xa0;
	src.bottom = d2_ScreenHeight - 0x40;
	dst.left = 0;
	dst.right = 0xa0;
	dst.top = 0;
	dst.bottom = 0x78;
	d2_BlitSurfaceToSurface(0, 0, d2_ViewportWidth, d2_ScreenHeight, d2_ScreenSurface, 0, 0, big);
	D3DXLoadSurfaceFromSurface(small->surf, 0, &dst, big->surf, 0, &src, 4, 0xff000000);
	d2_LockSurface(small);
	k = 0;
	for (y = 0; y < 0x78; y++) {
		for (x = 0; x < 0xa0; x++) {
			ls_SavePreviewPixels[k++] = small->bits[small->pitch * y + x];
		}
	}
	d2_UnlockSurface(small);
	d2_ReleaseSurface(small);
	d2_ReleaseSurface(big);
#endif
}
