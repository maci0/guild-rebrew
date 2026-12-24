#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <windows.h>

/* SIZE 0x20 */
typedef struct DD_PIXEL_FORMAT {
	unsigned int size;
	unsigned int flags;
	unsigned int four_cc;
	unsigned int bit_count;
	unsigned int red_mask;
	unsigned int green_mask;
	unsigned int blue_mask;
	unsigned int alpha_mask;
} DD_PIXEL_FORMAT;

/* DDSURFACEDESC2, SIZE 0x7c */
typedef struct DD_SURFACE_DESC {
	unsigned int size;
	unsigned int flags;
	unsigned int height;
	unsigned int width;
	unsigned int pitch;
	unsigned int back_buffer_count;
	char pad18[0x50];
	unsigned int caps;
	char pad6c[0x10];
} DD_SURFACE_DESC;

typedef struct DD_CAPS {
	unsigned int caps;
	unsigned int more[3];
} DD_CAPS;

typedef int(__stdcall* DD_CREATE_CLIPPER)(void*, unsigned int, void**, void*);
typedef int(__stdcall* DD_CREATE_SURFACE)(void*, DD_SURFACE_DESC*, void**, void*);
typedef int(__stdcall* DD_ENUM_DISPLAY_MODES)(void*, unsigned int, void*, int, int(__stdcall*)(int, int));
typedef int(__stdcall* DD_SET_COOPERATIVE_LEVEL)(void*, HWND, unsigned int);
typedef int(__stdcall* DD_SET_DISPLAY_MODE)(void*, unsigned int, unsigned int, int, unsigned int, unsigned int);
typedef int(__stdcall* DD_GET_ATTACHED_SURFACE)(void*, DD_CAPS*, void**);
typedef int(__stdcall* DD_GET_PIXEL_FORMAT)(void*, DD_PIXEL_FORMAT*);
typedef int(__stdcall* DD_SET_CLIPPER)(void*, void*);
typedef int(__stdcall* DD_SET_HWND)(void*, unsigned int, HWND);

#define DD_METHOD(type, object, offset) ((type) (*(void***) (object))[(offset) / 4])
#define DD_SOURCE "D:\\develop\\Units\\dd_vesa\\Dd_vesa.c"

extern int d3_ScreenHeight;
extern int d3_ScreenWidth;
extern int DialogArgument1; /* bits per pixel */
extern unsigned int g_1463568;
extern unsigned int g_1463588;
extern unsigned int g_14661a0;
extern unsigned int g_14635ac; /* 0 DIB section, 1 and 2 windowed, 3 and 4 full screen */
extern unsigned int g_14635a4;
extern void* g_14635a0;
extern void* g_1463590;
extern void* g_1463584;
extern int g_1464fac;
extern int g_1464fc0;
extern int dd_SoftwareBufferSize;
extern void* g_631208;
extern void* g_631210;
extern unsigned char g_631220;
extern unsigned char dd_WaitForVsync;
extern unsigned char g_631222;
extern unsigned char g_631223;
extern unsigned char g_1464fc4;
extern unsigned char dd_BlueShift;
extern unsigned char g_1463581;
extern unsigned char dd_GreenShift;
extern unsigned char g_14650e4;
extern unsigned char dd_RedShift;
extern HWND dd_Window;
extern void* dd_WindowClipper;
extern HBITMAP dd_DibSection;
extern unsigned char dd_GlyphIndexTable[256];
extern unsigned int dd_RedMask;
extern unsigned int dd_GreenMask;
extern unsigned int dd_BlueMask;
extern unsigned char dd_RedBits;
extern unsigned char dd_GreenBits;
extern unsigned char dd_BlueBits;
extern unsigned int dd_HalfMaskPair;
extern unsigned int dd_HalfMaskHigh;

void dd_SetSoftwareClipRect(int left, int top, int right, int bottom);
void d3_ClearSoftwareViewport(void* clip, unsigned int red, unsigned int green, unsigned int blue);

/* Reads the MMX bit of CPUID function 1. Returns 0 on a processor without CPUID. */
__inline static unsigned char dd_HasMmx(void)
{
#ifdef NOASM
	return 1;
#else
	/* clang-format off */
	__asm {
		pushfd
		pop ecx              ; ecx = flags
		mov eax, ecx
		xor eax, 0x200000    ; flip the ID bit
		push eax
		popfd
		pushfd
		pop eax
		xor eax, ecx
		test eax, 0x200000   ; the bit changes only when the processor has CPUID
		mov eax, 0
		je short NoCpuid
		inc eax              ; function 1: feature flags
		cpuid
		test edx, 0x800000   ; bit 23: MMX
		setne al
	NoCpuid:
	}
	/* clang-format on */
#endif
}

/* Creates the drawing surfaces for one display mode. Returns 0 on failure. */
/* ADDRESS: GOLD 0x0041d2e0 */
/* ADDRESS: GOLDDE 0x0041d2e0 */
char dd_InitDisplayMode(
	unsigned int width,
	unsigned int height,
	int bits_per_pixel,
	int mode,
	int window,
	int unused,
	unsigned char triple_buffer
)
{
	DD_SURFACE_DESC desc;
	BITMAPINFO bitmap;
	DD_PIXEL_FORMAT format;
	DD_CAPS caps;
	HDC dc;
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	unsigned int mask;
	unsigned char red_bits;
	unsigned char green_bits;
	unsigned char blue_bits;
	int rounded_bits;
	int i;

	(void) unused;
	if (dd_DD == 0) {
		return 0;
	}
	g_14635ac = mode;
	g_1463590 = 0;
	g_1464fc0 = 0;
	g_1463584 = 0;
	g_14635a0 = 0;
	d3_ScreenWidth = width;
	d3_ScreenHeight = height;
	dd_RedShift = dd_GreenShift = dd_BlueShift = 0;
	DialogArgument1 = bits_per_pixel;
	dd_Window = (HWND) window;
	rounded_bits = bits_per_pixel;
	while (rounded_bits & 7) {
		rounded_bits++;
	}
	g_631222 = 0;
	g_631223 = 0;
	g_1463568 = rounded_bits / 8;
	g_1464fac = g_1463568 * width;
	dd_SoftwareBufferSize = g_1464fac * height;
	g_631220 = dd_HasMmx();
	dd_HasMode800x600 = 0;
	dd_HasMode1024x768 = 0;
	dd_HasMode1152x864 = 0;
	if (g_631220 == 0) {
		return 0;
	}
	dd_BuildGlyphIndexTable(dd_GlyphIndexTable);
	dd_WaitForVsync = 0;
	if (g_14635ac == 4 || g_14635ac == 2) {
		g_1463584 = m_alloc(dd_SoftwareBufferSize, "dd:membuff");
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (g_1463584);
			int fill_len_ = (int) (dd_SoftwareBufferSize);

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
			mov edi, g_1463584   ; edi = destination
			mov ebx, dd_SoftwareBufferSize   ; ebx = byte count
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
	switch (g_14635ac) {
	case 3:
	case 4:
		d3d_LastResult =
			DD_METHOD(DD_ENUM_DISPLAY_MODES, dd_DD, 0x20)(dd_DD, 2, 0, bits_per_pixel, dd_EnumVideoModesCallback);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				DD_SOURCE,
				0x503,
				"dd_DD->lpVtbl->EnumDisplayModes(dd_DD, DDEDM_STANDARDVGAMODES, NULL, (LPVOID)bpp, "
				"dd_EnumVideoModesCallback)"
			);
		}
		d3d_LastResult = DD_METHOD(DD_SET_COOPERATIVE_LEVEL, dd_DD, 0x50)(dd_DD, dd_Window, 0x813);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				DD_SOURCE,
				0x504,
				"dd_DD->lpVtbl->SetCooperativeLevel(dd_DD, dd_Window, DDSCL_ALLOWREBOOT | DDSCL_EXCLUSIVE | "
				"DDSCL_FULLSCREEN | DDSCL_FPUSETUP)"
			);
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		d3d_LastResult = DD_METHOD(DD_SET_DISPLAY_MODE, dd_DD, 0x54)(dd_DD, width, height, bits_per_pixel, 0, 1);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				DD_SOURCE,
				0x50b,
				"dd_DD->lpVtbl->SetDisplayMode(dd_DD, xres, yres, bpp, 0, DDSDM_STANDARDVGAMODE)"
			);
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		{
			int fill_size = sizeof(desc);
			DD_SURFACE_DESC* fill_to = &desc;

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
		desc.size = sizeof(desc);
		desc.flags = 0x21;
		desc.caps = 0x2218;
		if (triple_buffer) {
			desc.back_buffer_count = 2;
			d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &g_631210, 0);
			if (d3d_LastResult != 0) {
				desc.back_buffer_count = 1;
				d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &g_631210, 0);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						DD_SOURCE,
						0x51c,
						"dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, &dd_FrontBuffer, NULL)"
					);
					if (d3d_LastResult != 0) {
						dd_ReleaseDisplayResources();
						return 0;
					}
				}
			}
			else {
				dd_WaitForVsync = 1;
			}
		}
		else {
			desc.back_buffer_count = 1;
			d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &g_631210, 0);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					DD_SOURCE,
					0x529,
					"dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, &dd_FrontBuffer, NULL)"
				);
				if (d3d_LastResult != 0) {
					dd_ReleaseDisplayResources();
					return 0;
				}
			}
		}
		dd_SetSurfaceStringTag(g_631210, "dd_FrontBuffer", 0);
		caps.caps = 4;
		d3d_LastResult = DD_METHOD(DD_GET_ATTACHED_SURFACE, g_631210, 0x30)(g_631210, &caps, &g_631208);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				DD_SOURCE,
				0x533,
				"dd_FrontBuffer->lpVtbl->GetAttachedSurface(dd_FrontBuffer, &ddscaps, &dd_BackBuffer)"
			);
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		if (!dd_RestoreAllSurfacesIfActive()) {
			dd_ReleaseDisplayResources();
			ReportMessage("Could not restore dd_FrontBuffer!");
			return 0;
		}
		dd_SetSurfaceStringTag(g_631208, "dd_BackBuffer", 0);
		break;
	case 1:
	case 2:
		d3d_LastResult = DD_METHOD(DD_ENUM_DISPLAY_MODES, dd_DD, 0x20)(dd_DD, 2, 0, 0, dd_EnumVideoModesCallback);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				DD_SOURCE,
				0x544,
				"dd_DD->lpVtbl->EnumDisplayModes(dd_DD, DDEDM_STANDARDVGAMODES, NULL, NULL, "
				"dd_EnumVideoModesCallback)"
			);
		}
		d3d_LastResult = DD_METHOD(DD_SET_COOPERATIVE_LEVEL, dd_DD, 0x50)(dd_DD, dd_Window, 0x80c);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				DD_SOURCE,
				0x545,
				"dd_DD->lpVtbl->SetCooperativeLevel(dd_DD, dd_Window, DDSCL_NORMAL | DDSCL_NOWINDOWCHANGES | "
				"DDSCL_FPUSETUP)"
			);
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		{
			int fill_size = sizeof(desc);
			DD_SURFACE_DESC* fill_to = &desc;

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
				jle short FillTail3  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail3:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		desc.size = sizeof(desc);
		desc.flags = 1;
		desc.caps = 0x200;
		d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &g_631210, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(DD_SOURCE, 0x550, "dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, &dd_FrontBuffer, NULL)");
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		dd_SetSurfaceStringTag(g_631210, "dd_FrontBuffer", 0);
		d3d_LastResult = DD_METHOD(DD_CREATE_CLIPPER, dd_DD, 0x10)(dd_DD, 0, &dd_WindowClipper, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(DD_SOURCE, 0x557, "dd_DD->lpVtbl->CreateClipper(dd_DD, 0, &lpClipper, NULL)");
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		d3d_LastResult = DD_METHOD(DD_SET_HWND, dd_WindowClipper, 0x20)(dd_WindowClipper, 0, dd_Window);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(DD_SOURCE, 0x55d, "lpClipper->lpVtbl->SetHWnd(lpClipper, 0, dd_Window)");
		}
		d3d_LastResult = DD_METHOD(DD_SET_CLIPPER, g_631210, 0x70)(g_631210, dd_WindowClipper);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(DD_SOURCE, 0x55e, "dd_FrontBuffer->lpVtbl->SetClipper(dd_FrontBuffer, lpClipper)");
		}
		{
			int fill_size = sizeof(desc);
			DD_SURFACE_DESC* fill_to = &desc;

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
				jle short FillTail4  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail4:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		desc.size = sizeof(desc);
		desc.width = width;
		desc.caps = 0x2040;
		desc.height = height;
		desc.flags = 7;
		d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &g_631208, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(DD_SOURCE, 0x570, "dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, &dd_BackBuffer, NULL)");
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		if (!dd_RestoreAllSurfacesIfActive()) {
			dd_ReleaseDisplayResources();
			ReportMessage("Could not restore dd_FrontBuffer(window)!");
			return 0;
		}
		dd_SetSurfaceStringTag(g_631208, "dd_BackBuffer", 0);
		break;
	case 0:
		dc = GetDC(dd_Window);
		bitmap.bmiHeader.biSize = sizeof(bitmap.bmiHeader);
		bitmap.bmiHeader.biWidth = width;
		bitmap.bmiHeader.biHeight = height;
		bitmap.bmiHeader.biPlanes = 1;
		bitmap.bmiHeader.biBitCount = (WORD) bits_per_pixel;
		bitmap.bmiHeader.biCompression = 0;
		bitmap.bmiHeader.biXPelsPerMeter = 0;
		bitmap.bmiHeader.biYPelsPerMeter = 0;
		bitmap.bmiHeader.biClrUsed = 0;
		bitmap.bmiHeader.biClrImportant = 0;
		dd_DibSection = CreateDIBSection(dc, &bitmap, 0, &g_1463584, 0, 0);
		if (dd_DibSection == 0) {
			return 0;
		}
		ReleaseDC(dd_Window, dc);
		{
			int fill_size = bits_per_pixel / 8 * width * height;

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (g_1463584);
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
				mov edi, g_1463584   ; edi = destination
				mov ebx, fill_size   ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short FillTail5  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail5:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		if (bitmap.bmiHeader.biHeight > 0) {
			g_14635a0 = (char*) g_1463584 + (height - 1) * g_1464fac;
		}
		else {
			g_14635a0 = 0;
		}
		switch (bits_per_pixel) {
		case 24:
		case 32:
			dd_RedShift = 16;
			dd_GreenShift = 8;
			dd_BlueShift = 0;
			g_14650e4 = 8;
			g_1463581 = 8;
			g_1464fc4 = 8;
			dd_BlueBits = 8;
			dd_GreenBits = 8;
			dd_RedBits = 8;
			dd_RedMask = 0xff0000;
			dd_GreenMask = 0xff00;
			dd_BlueMask = 0xff;
			break;
		case 16:
			dd_RedShift = 10;
			dd_GreenShift = 5;
			dd_BlueShift = 0;
			g_14650e4 = 3;
			g_1463581 = 3;
			g_1464fc4 = 3;
			dd_BlueBits = 5;
			dd_GreenBits = 5;
			dd_RedBits = 5;
			dd_RedMask = 0x7c00;
			dd_GreenMask = 0x3e0;
			dd_BlueMask = 0x1f;
			break;
		}
		break;
	default:
		break;
	}
	if (bits_per_pixel > 8 && g_14635ac != 0) {
		{
			int fill_size = sizeof(format);
			DD_PIXEL_FORMAT* fill_to = &format;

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
				jle short FillTail6  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail6:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		format.size = sizeof(format);
		d3d_LastResult = DD_METHOD(DD_GET_PIXEL_FORMAT, g_631210, 0x54)(g_631208, &format);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(DD_SOURCE, 0x5b7, "dd_FrontBuffer->lpVtbl->GetPixelFormat(dd_BackBuffer, &ddpf)");
		}
		dd_RedMask = red = format.red_mask;
		dd_GreenMask = green = format.green_mask;
		dd_BlueMask = blue = format.blue_mask;
		for (i = 0; i < bits_per_pixel; i++) {
			if ((red & 1) != 1) {
				red >>= 1;
				dd_RedShift++;
			}
			if ((green & 1) != 1) {
				green >>= 1;
				dd_GreenShift++;
			}
			if ((blue & 1) != 1) {
				blue >>= 1;
				dd_BlueShift++;
			}
		}
		red_bits = 0;
		green_bits = 0;
		blue_bits = 0;
		for (i = 0; i < bits_per_pixel; i++) {
			if ((red & 1) == 1) {
				red >>= 1;
				red_bits++;
			}
			if ((green & 1) == 1) {
				green >>= 1;
				green_bits++;
			}
			if ((blue & 1) == 1) {
				blue >>= 1;
				blue_bits++;
			}
		}
		dd_RedBits = red_bits;
		dd_GreenBits = green_bits;
		dd_BlueBits = blue_bits;
		g_14650e4 = 8 - red_bits;
		g_1463581 = 8 - green_bits;
		g_1464fc4 = 8 - blue_bits;
	}
	g_1463588 = 0;
	g_14661a0 = 0;
	g_14635a4 = (8 - g_14650e4) * 100 + (8 - g_1463581) * 10 + (8 - g_1464fc4);
	mask = (((1 << (7 - g_1464fc4)) - 1) << dd_BlueShift) + (((1 << (7 - g_1463581)) - 1) << dd_GreenShift) +
		   (((1 << (7 - g_14650e4)) - 1) << dd_RedShift);
	dd_HalfMaskPair = (mask << 16) | mask;
	dd_HalfMaskHigh = mask | 0xffff0000;
	d3_ClearSoftwareViewport(0, 0, 0, 0);
	dd_SetSoftwareClipRect(0, 0, width - 1, height - 1);
	return 1;
}
