#include "Develop/Units/dd_vesa/dd_vesa.h"

#include "Units/d3/d3_storage.h"
#include "Units/units_storage.h"

#if defined(REBREW_GOLD)
int d3_ScreenHeight;
int d3_ScreenWidth;
#else
D8_VESA_GLOBALS d8_vesa_Globals;
#endif

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_d3_dialog.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/txt_text_ids.h"

#include <d3d.h>
#include <ddraw.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <windows.h>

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
typedef struct IDirectDraw4 IDirectDraw4;
typedef struct IDirect3D3 IDirect3D3;
typedef int(__stdcall* DD_ENUMDEVICES_CB)(void*, char*, char*, DD_CAPS_DESC*, DD_CAPS_DESC*, int);
typedef struct DD_VTABLE {
	int(__stdcall* QueryInterface)(void* self, const GUID* iid, void** out);
	unsigned long(__stdcall* AddRef)(void* self);
	unsigned long(__stdcall* Release)(void* self);
} DD_VTABLE;
typedef struct D3D_VTABLE {
	int(__stdcall* QueryInterface)(void* self, const GUID* iid, void** out);
	unsigned long(__stdcall* AddRef)(void* self);
	unsigned long(__stdcall* Release)(void* self);
	int(__stdcall* EnumDevices)(void* self, DD_ENUMDEVICES_CB cb, void* ctx);
} D3D_VTABLE;
typedef struct DD_DRIVER {
	GUID* guid;
	char gap[16];
	char description[256];
	char name[256];
} DD_DRIVER;
typedef char dd_driver_size_ok[(sizeof(DD_DRIVER) == 0x214) ? 1 : -1];
typedef struct {
	unsigned long d1;
	unsigned short d2;
	unsigned short d3;
	unsigned char d4[8];
} Guid;
typedef int(__stdcall* SurfLock)(void*, void*, unsigned int*, unsigned int, void*);
typedef int(__stdcall* SurfRestore)(void*);
typedef int(__stdcall* DD_PRESENT_BLT)(void*, RECT*, void*, RECT*, unsigned int, void*);
typedef int(__stdcall* DD_PRESENT_FLIP)(void*, void*, unsigned int);

extern char dd_SoftwareClipRect[];
extern int dd_DisplayMode;
extern int dd_FlipParity;
extern int dd_SoftwareBufferSize;
extern unsigned char dd_BlueLoss;
extern unsigned char dd_BlueShift;
extern unsigned char dd_GreenLoss;
extern unsigned char dd_GreenShift;
extern unsigned char dd_RedLoss;
extern unsigned char dd_RedShift;
extern unsigned char dd_WaitForVsync;
extern void* dd_FrontBuffer;
extern void* dd_LockedPixels;
extern void* dd_SoftwareBuffer;
extern void* dd_WindowClipper;
extern HWND dd_DriverCombo;
extern HWND dd_DeviceCombo;
extern unsigned int dd_PixelFormatCode;
extern HWND dd_Window;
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
extern unsigned int dd_BytesPerPixel;
extern unsigned int dd_SurfacePitchBytes;
extern unsigned int dd_ActiveBytesPerPixel;
extern unsigned int dd_SurfaceBitDepth;
extern void* dd_BackbufferBottomRow;
extern int dd_SoftwarePitchBytes;

#define D3DERR_WRONGTEXTUREFORMAT MAKE_DDHRESULT(2072)
#define D3DERR_UNSUPPORTEDCOLOROPERATION MAKE_DDHRESULT(2073)
#define D3DERR_UNSUPPORTEDCOLORARG MAKE_DDHRESULT(2074)
#define D3DERR_UNSUPPORTEDALPHAOPERATION MAKE_DDHRESULT(2075)
#define D3DERR_UNSUPPORTEDALPHAARG MAKE_DDHRESULT(2076)
#define D3DERR_TOOMANYOPERATIONS MAKE_DDHRESULT(2077)
#define D3DERR_CONFLICTINGTEXTUREFILTER MAKE_DDHRESULT(2078)
#define D3DERR_UNSUPPORTEDFACTORVALUE MAKE_DDHRESULT(2079)
#define D3DERR_CONFLICTINGRENDERSTATE MAKE_DDHRESULT(2081)
#define D3DERR_UNSUPPORTEDTEXTUREFILTER MAKE_DDHRESULT(2082)
#define D3DERR_CONFLICTINGTEXTUREPALETTE MAKE_DDHRESULT(2086)
#define D3DERR_DRIVERINTERNALERROR MAKE_DDHRESULT(2087)
#define D3DERR_NOTFOUND MAKE_DDHRESULT(2150)
#define D3DERR_MOREDATA MAKE_DDHRESULT(2151)
#define D3DERR_DEVICELOST MAKE_DDHRESULT(2152)
#define D3DERR_DEVICENOTRESET MAKE_DDHRESULT(2153)
#define D3DERR_NOTAVAILABLE MAKE_DDHRESULT(2154)
#define D3DERR_INVALIDDEVICE MAKE_DDHRESULT(2155)
#define D3DERR_INVALIDCALL MAKE_DDHRESULT(2156)
#define D3DERR_DRIVERINVALIDCALL MAKE_DDHRESULT(2157)
#define DD_METHOD(type, object, offset) ((type) (*(void***) (object))[(offset) / 4])
#define DD_SOURCE "D:\\develop\\Units\\dd_vesa\\Dd_vesa.c"

struct IDirectDraw4 {
	DD_VTABLE* lpVtbl;
};

struct IDirect3D3 {
	D3D_VTABLE* lpVtbl;
};

int io_ReadRegistryString(HKEY key, const char* name, char* out);
int __stdcall DirectDrawEnumerateExA(
	int(__stdcall* callback)(GUID*, char*, char*, void*, void*),
	void* context,
	unsigned int flags
);
int CALLBACK dd_EnumDriversCallback(GUID* guid, char* description, char* name, void* context, void* monitor);
void dd_ExtractDeviceCaps(DD_CAPS_DESC* desc, DD_DEVICE* device);
int dd_GetBitDepthFlag(int bits_per_pixel);
int __stdcall dd_EnumDevicesCallback(
	void* guid,
	char* description,
	char* name,
	DD_CAPS_DESC* hardware,
	DD_CAPS_DESC* emulation,
	int depth
);
char* d3_FormatGuid(Guid* guid, char* out);
char d3_ParseGuid(const char* s, Guid* g);
char dd_SelectDirectDrawDriver(int mode, int dialog_argument, HWND owner, int dialog_option);
void dd_SetSoftwareClipRect(int left, int top, int right, int bottom);
char dd_EnumerateDisplayModes(int mode, int bpp, HWND owner, int dialogOption);
void* d3_LockSurface(void* surface, unsigned int flags);
char dd_LockDrawingBufferWithWait(void);
char dd_FillSurfaceRect(void* surface, void* rect, unsigned int color);
void d3_ClearSoftwareViewport(void* clip, unsigned int red, unsigned int green, unsigned int blue);
void dd_GetPixelMaskShifts(
	unsigned int red,
	unsigned int green,
	unsigned int blue,
	unsigned char* redLoss,
	unsigned char* redShift,
	unsigned char* greenLoss,
	unsigned char* greenShift,
	unsigned char* blueLoss,
	unsigned char* blueShift
);

#ifndef DDERR_EXPIRED
#define DDERR_EXPIRED MAKE_DDHRESULT(691)
#endif

#ifndef DDERR_OVERLAPPINGRECTS
#define DDERR_OVERLAPPINGRECTS MAKE_DDHRESULT(270)
#endif

#ifndef DDERR_INVALIDSTREAM
#define DDERR_INVALIDSTREAM MAKE_DDHRESULT(521)
#endif

#pragma optimize("y", off)
#pragma optimize("", on)

#pragma optimize("y", off)
#pragma optimize("", on)
void d3_ScaleSurface8(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_DownsampleSurface32(unsigned int* destination, unsigned int* source);
void d3_ScatterSurface8(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source);
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source);
void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette);
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source);

#if defined(REBREW_GOLD)
/* 5x7 ASCII bitmap font table present in Gold/GoldDE initialized .data at 0x5f39c8..0x5f3c48 (0x280 B padded). */
unsigned char dd_BitmapFont5x7[91][7] = {
	{0x15, 0x0a, 0x15, 0x0a, 0x15, 0x0a, 0x15}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
	{0x0e, 0x11, 0x11, 0x11, 0x1f, 0x11, 0x11}, {0x1e, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x1e},
	{0x0e, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0e}, {0x1c, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1c},
	{0x1f, 0x10, 0x10, 0x1e, 0x10, 0x10, 0x1f}, {0x1f, 0x10, 0x10, 0x1e, 0x10, 0x10, 0x10},
	{0x0e, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0f}, {0x11, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x11},
	{0x0e, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0e}, {0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0c},
	{0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}, {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1f},
	{0x11, 0x1b, 0x15, 0x15, 0x11, 0x11, 0x11}, {0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11},
	{0x0e, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e}, {0x1e, 0x11, 0x11, 0x1e, 0x10, 0x10, 0x10},
	{0x0e, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0d}, {0x1e, 0x11, 0x11, 0x1e, 0x14, 0x12, 0x11},
	{0x0f, 0x10, 0x10, 0x0e, 0x01, 0x01, 0x1e}, {0x1f, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04},
	{0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e}, {0x11, 0x11, 0x11, 0x11, 0x11, 0x0a, 0x04},
	{0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0a}, {0x11, 0x11, 0x0a, 0x04, 0x0a, 0x11, 0x11},
	{0x11, 0x11, 0x11, 0x0a, 0x04, 0x04, 0x04}, {0x1f, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1f},
	{0x00, 0x00, 0x0e, 0x01, 0x0f, 0x11, 0x0f}, {0x10, 0x10, 0x16, 0x19, 0x11, 0x11, 0x1e},
	{0x00, 0x00, 0x0e, 0x10, 0x10, 0x11, 0x0e}, {0x01, 0x01, 0x0d, 0x13, 0x11, 0x11, 0x0f},
	{0x00, 0x00, 0x0e, 0x11, 0x1f, 0x10, 0x0e}, {0x06, 0x09, 0x08, 0x1c, 0x08, 0x08, 0x08},
	{0x00, 0x0f, 0x11, 0x11, 0x0f, 0x01, 0x0e}, {0x10, 0x10, 0x16, 0x19, 0x11, 0x11, 0x11},
	{0x04, 0x00, 0x0c, 0x04, 0x04, 0x04, 0x0e}, {0x02, 0x00, 0x06, 0x02, 0x02, 0x12, 0x0c},
	{0x10, 0x10, 0x12, 0x14, 0x18, 0x14, 0x12}, {0x0c, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0e},
	{0x00, 0x00, 0x1a, 0x15, 0x15, 0x11, 0x11}, {0x00, 0x00, 0x16, 0x19, 0x11, 0x11, 0x11},
	{0x00, 0x00, 0x0e, 0x11, 0x11, 0x11, 0x0e}, {0x00, 0x00, 0x1e, 0x11, 0x1e, 0x10, 0x10},
	{0x00, 0x00, 0x0d, 0x13, 0x0f, 0x01, 0x01}, {0x00, 0x00, 0x16, 0x19, 0x10, 0x10, 0x10},
	{0x00, 0x00, 0x0e, 0x10, 0x0e, 0x01, 0x1e}, {0x08, 0x08, 0x1c, 0x08, 0x08, 0x09, 0x06},
	{0x00, 0x00, 0x11, 0x11, 0x11, 0x13, 0x0d}, {0x00, 0x00, 0x11, 0x11, 0x11, 0x0a, 0x04},
	{0x00, 0x00, 0x11, 0x11, 0x15, 0x15, 0x0a}, {0x00, 0x00, 0x11, 0x0a, 0x04, 0x0a, 0x11},
	{0x00, 0x00, 0x11, 0x11, 0x0f, 0x01, 0x0e}, {0x00, 0x00, 0x1f, 0x02, 0x04, 0x08, 0x1f},
	{0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x00}, {0x00, 0x10, 0x08, 0x04, 0x02, 0x01, 0x00},
	{0x0c, 0x04, 0x08, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x0c},
	{0x00, 0x00, 0x00, 0x00, 0x0c, 0x04, 0x08}, {0x00, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00},
	{0x00, 0x04, 0x04, 0x1f, 0x04, 0x04, 0x00}, {0x00, 0x0c, 0x0c, 0x00, 0x0c, 0x0c, 0x00},
	{0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02}, {0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08},
	{0x0e, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0e}, {0x0e, 0x02, 0x02, 0x02, 0x02, 0x02, 0x0e},
	{0x0c, 0x12, 0x14, 0x08, 0x15, 0x12, 0x0d}, {0x02, 0x04, 0x08, 0x10, 0x08, 0x04, 0x02},
	{0x08, 0x04, 0x02, 0x01, 0x02, 0x04, 0x08}, {0x04, 0x04, 0x04, 0x04, 0x00, 0x00, 0x04},
	{0x0e, 0x11, 0x01, 0x02, 0x04, 0x00, 0x04}, {0x00, 0x0c, 0x0c, 0x00, 0x0c, 0x04, 0x08},
	{0x0a, 0x0a, 0x0a, 0x00, 0x00, 0x00, 0x00}, {0x0a, 0x0a, 0x1f, 0x0a, 0x1f, 0x0a, 0x0a},
	{0x04, 0x0f, 0x14, 0x0e, 0x05, 0x1e, 0x04}, {0x18, 0x19, 0x02, 0x04, 0x08, 0x13, 0x03},
	{0x00, 0x04, 0x15, 0x0e, 0x15, 0x04, 0x00}, {0x00, 0x00, 0x1f, 0x00, 0x1f, 0x00, 0x00},
	{0x0e, 0x15, 0x15, 0x16, 0x10, 0x11, 0x0e}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f},
	{0x0e, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0e}, {0x04, 0x0c, 0x04, 0x04, 0x04, 0x04, 0x0e},
	{0x0e, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1f}, {0x1f, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0e},
	{0x02, 0x06, 0x0a, 0x12, 0x1f, 0x02, 0x02}, {0x1f, 0x10, 0x1e, 0x01, 0x01, 0x11, 0x0e},
	{0x06, 0x08, 0x10, 0x1e, 0x11, 0x11, 0x0e}, {0x1f, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08},
	{0x0e, 0x11, 0x11, 0x0e, 0x11, 0x11, 0x0e}, {0x0e, 0x11, 0x11, 0x0f, 0x01, 0x02, 0x0c},
	{0x00, 0x0e, 0x15, 0x1f, 0x15, 0x0e, 0x00},
};
#endif

/* ADDRESS: GOLD 0x005f3c48 */
/* ADDRESS: GOLDDE 0x005f3c48 */
int dd_LastDriver = -1;

/* ADDRESS: GOLD 0x006311f8 */
HWND dd_DeviceCombo = 0;

/* ADDRESS: GOLD 0x006311fc */
HWND dd_DriverCombo = 0;

void* dd_DDBase = 0;

void* dd_DD = 0;

void* dd_BackBuffer = 0;

int dd_FlipParity = 0;

void* dd_FrontBuffer = 0;

void* dd_WindowClipper = 0;

int DialogArgument5 = 0;

int DialogArgument1 = 0;

unsigned char dd_CpuHasMmx = 0;

unsigned char dd_WaitForVsync = 0;

unsigned char dd_BackBufferCleared = 0;

unsigned char dd_BackBufferPresented = 0;

char DialogArgument4 = 0;

unsigned char dd_HasMode800x600 = 0;

unsigned char dd_HasMode1024x768 = 0;

unsigned char dd_HasMode1152x864 = 0;

unsigned int dd_BytesPerPixel;

/* ADDRESS: GOLD 0x0146356c */
int dd_ComResult;

unsigned char dd_RedBits;

HWND dd_Window;

unsigned char dd_GreenShift;

unsigned char dd_RedShift;

unsigned int dd_SurfacePitchBytes;

unsigned char dd_GreenBits;

unsigned char dd_GreenLoss;

void* dd_SoftwareBuffer;

int dd_SurfacePitch;

int dd_SoftwareBufferSize;

void* dd_LockedPixels;

unsigned int dd_BlueMask;

void* dd_BackbufferBottomRow;

unsigned int dd_PixelFormatCode;

unsigned int dd_HalfMaskHigh;

int dd_DisplayMode;

/* ADDRESS: GOLD 0x014635b0 */
int dd_DriverCount;

char dd_SoftwareClipRect[16];

/* ADDRESS: GOLD 0x014635e0 */
DD_DEVICE dd_Devices[8];

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x01465100 */
DD_DRIVER dd_Drivers[8];
#endif

unsigned int dd_ActiveBytesPerPixel;

unsigned int dd_RedMask;

/* ADDRESS: GOLD 0x01464fa8 */
int dd_DeviceCount;

int dd_SoftwarePitchBytes;

unsigned int dd_GreenMask;

unsigned int dd_SurfaceBitDepth;

unsigned int dd_HalfMaskPair;

unsigned char dd_BlueShift;

unsigned char dd_BlueBits;

int dd_SoftwareInitFlag;

unsigned char dd_BlueLoss;

unsigned char dd_GlyphIndexTable[256];

HBITMAP dd_DibSection;

unsigned char dd_RedLoss;

int dd_SurfacePitchPixels;

int d3d_LastResult;

/* ADDRESS: GOLD 0x00418ce0 */
/* ADDRESS: GOLDDE 0x00418ce0 */
void dd_BuildGlyphIndexTable(unsigned char* table)
{
	int bytes;

	if (!table) {
		return;
	}
	bytes = 256;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) table;
		int fill_len_ = bytes;

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then dwords,
	 * then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely used an inline
	 * asm fill macro, and no MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, table       ; edi = destination
		mov ebx, bytes       ; ebx = byte count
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
	table[0x20] = 0x01;
	table['A'] = 0x02;
	table['B'] = 0x03;
	table['C'] = 0x04;
	table['D'] = 0x05;
	table['E'] = 0x06;
	table['F'] = 0x07;
	table['G'] = 0x08;
	table['H'] = 0x09;
	table['I'] = 0x0a;
	table['J'] = 0x0b;
	table['K'] = 0x0c;
	table['L'] = 0x0d;
	table['M'] = 0x0e;
	table['N'] = 0x0f;
	table['O'] = 0x10;
	table['P'] = 0x11;
	table['Q'] = 0x12;
	table['R'] = 0x13;
	table['S'] = 0x14;
	table['T'] = 0x15;
	table['U'] = 0x16;
	table['V'] = 0x17;
	table['W'] = 0x18;
	table['X'] = 0x19;
	table['Y'] = 0x1a;
	table['Z'] = 0x1b;
	table['a'] = 0x1c;
	table['b'] = 0x1d;
	table['c'] = 0x1e;
	table['d'] = 0x1f;
	table['e'] = 0x20;
	table['f'] = 0x21;
	table['g'] = 0x22;
	table['h'] = 0x23;
	table['i'] = 0x24;
	table['j'] = 0x25;
	table['k'] = 0x26;
	table['l'] = 0x27;
	table['m'] = 0x28;
	table['n'] = 0x29;
	table['o'] = 0x2a;
	table['p'] = 0x2b;
	table['q'] = 0x2c;
	table['r'] = 0x2d;
	table['s'] = 0x2e;
	table['t'] = 0x2f;
	table['u'] = 0x30;
	table['v'] = 0x31;
	table['w'] = 0x32;
	table['x'] = 0x33;
	table['y'] = 0x34;
	table['z'] = 0x35;
	table['/'] = 0x36;
	table['\\'] = 0x37;
	table['\''] = 0x38;
	table['.'] = 0x39;
	table[','] = 0x3a;
	table['-'] = 0x3b;
	table['+'] = 0x3c;
	table[':'] = 0x3d;
	table['('] = 0x3e;
	table[')'] = 0x3f;
	table['['] = 0x40;
	table[']'] = 0x41;
	table['&'] = 0x42;
	table['<'] = 0x43;
	table['>'] = 0x44;
	table['!'] = 0x45;
	table['?'] = 0x46;
	table[';'] = 0x47;
	table['"'] = 0x48;
	table['#'] = 0x49;
	table['$'] = 0x4a;
	table['%'] = 0x4b;
	table['*'] = 0x4c;
	table['='] = 0x4d;
	table['@'] = 0x4e;
	table['_'] = 0x4f;
	table['0'] = 0x50;
	table['1'] = 0x51;
	table['2'] = 0x52;
	table['3'] = 0x53;
	table['4'] = 0x54;
	table['5'] = 0x55;
	table['6'] = 0x56;
	table['7'] = 0x57;
	table['8'] = 0x58;
	table['9'] = 0x59;
	table['~'] = 0x5a;
}

/* Builds the DirectDraw message of the last result; the text is not written anywhere. */
/* ADDRESS: GOLD 0x00418e90 */
/* ADDRESS: GOLDDE 0x00418e90 */
void d3d_LogResultError(char* file, int line, char* expression)
{
	char text[0x400];

	if (d3d_LastResult == DD_OK) {
		return;
	}
	switch (d3d_LastResult) {
	case DDERR_GENERIC:
		strcpy(text, "DDERR_GENERIC");
		strcat(text, ": ");
		strcat(text, "Generic failure.");
		break;
	case DDERR_UNSUPPORTED:
		strcpy(text, "DDERR_UNSUPPORTED");
		strcat(text, ": ");
		strcat(text, "Action not supported.");
		break;
	case DDERR_NOTINITIALIZED:
		strcpy(text, "DDERR_NOTINITIALIZED");
		strcat(text, ": ");
		strcat(
			text,
			"An attempt was made to invoke an interface member of a DirectDraw object created by CoCreateInstance() "
			"before it was initialized."
		);
		break;
	case DDERR_INVALIDPARAMS:
		strcpy(text, "DDERR_INVALIDPARAMS");
		strcat(text, ": ");
		strcat(text, "One or more of the parameters passed to the callback function are incorrect.");
		break;
	case DDERR_OUTOFMEMORY:
		strcpy(text, "DDERR_OUTOFMEMORY");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not have enough memory to perform the operation.");
		break;
	case DDERR_ALREADYINITIALIZED:
		strcpy(text, "DDERR_ALREADYINITIALIZED");
		strcat(text, ": ");
		strcat(text, "This object is already initialized.");
		break;
	case DDERR_CANNOTATTACHSURFACE:
		strcpy(text, "DDERR_CANNOTATTACHSURFACE");
		strcat(text, ": ");
		strcat(text, "This surface can not be attached to the requested surface.");
		break;
	case DDERR_CANNOTDETACHSURFACE:
		strcpy(text, "DDERR_CANNOTDETACHSURFACE");
		strcat(text, ": ");
		strcat(text, "This surface can not be detached from the requested surface.");
		break;
	case DDERR_CURRENTLYNOTAVAIL:
		strcpy(text, "DDERR_CURRENTLYNOTAVAIL");
		strcat(text, ": ");
		strcat(text, "Support is currently not available.");
		break;
	case DDERR_EXCEPTION:
		strcpy(text, "DDERR_EXCEPTION");
		strcat(text, ": ");
		strcat(text, "An exception was encountered while performing the requested operation.");
		break;
	case DDERR_HEIGHTALIGN:
		strcpy(text, "DDERR_HEIGHTALIGN");
		strcat(text, ": ");
		strcat(text, "Height of rectangle provided is not a multiple of reqd alignment.");
		break;
	case DDERR_INCOMPATIBLEPRIMARY:
		strcpy(text, "DDERR_INCOMPATIBLEPRIMARY");
		strcat(text, ": ");
		strcat(text, "Unable to match primary surface creation request with existing primary surface.");
		break;
	case DDERR_INVALIDCAPS:
		strcpy(text, "DDERR_INVALIDCAPS");
		strcat(text, ": ");
		strcat(text, "One or more of the caps bits passed to the callback are incorrect.");
		break;
	case DDERR_INVALIDCLIPLIST:
		strcpy(text, "DDERR_INVALIDCLIPLIST");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not support provided Cliplist.");
		break;
	case DDERR_INVALIDMODE:
		strcpy(text, "DDERR_INVALIDMODE");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not support the requested mode.");
		break;
	case DDERR_INVALIDOBJECT:
		strcpy(text, "DDERR_INVALIDOBJECT");
		strcat(text, ": ");
		strcat(text, "DirectDraw received a pointer that was an invalid DIRECTDRAW object.");
		break;
	case DDERR_INVALIDPIXELFORMAT:
		strcpy(text, "DDERR_INVALIDPIXELFORMAT");
		strcat(text, ": ");
		strcat(text, "Pixel format was invalid as specified.");
		break;
	case DDERR_INVALIDRECT:
		strcpy(text, "DDERR_INVALIDRECT");
		strcat(text, ": ");
		strcat(text, "Rectangle provided was invalid.");
		break;
	case DDERR_LOCKEDSURFACES:
		strcpy(text, "DDERR_LOCKEDSURFACES");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because one or more surfaces are locked.");
		break;
	case DDERR_NO3D:
		strcpy(text, "DDERR_NO3D");
		strcat(text, ": ");
		strcat(text, "There is no 3D present.");
		break;
	case DDERR_NOALPHAHW:
		strcpy(text, "DDERR_NOALPHAHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no alpha accleration hardware present or available."
		);
		break;
	case DDERR_NOCLIPLIST:
		strcpy(text, "DDERR_NOCLIPLIST");
		strcat(text, ": ");
		strcat(text, "No clip list available.");
		break;
	case DDERR_NOCOLORCONVHW:
		strcpy(text, "DDERR_NOCOLORCONVHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no color conversion hardware present or available."
		);
		break;
	case DDERR_NOCOOPERATIVELEVELSET:
		strcpy(text, "DDERR_NOCOOPERATIVELEVELSET");
		strcat(text, ": ");
		strcat(text, "Create function called without DirectDraw object method SetCooperativeLevel being called.");
		break;
	case DDERR_NOCOLORKEY:
		strcpy(text, "DDERR_NOCOLORKEY");
		strcat(text, ": ");
		strcat(text, "Surface doesn't currently have a color key");
		break;
	case DDERR_NOCOLORKEYHW:
		strcpy(text, "DDERR_NOCOLORKEYHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no hardware support of the dest color key.");
		break;
	case DDERR_NODIRECTDRAWSUPPORT:
		strcpy(text, "DDERR_NODIRECTDRAWSUPPORT");
		strcat(text, ": ");
		strcat(text, "No DirectDraw support possible with current display driver.");
		break;
	case DDERR_NOEXCLUSIVEMODE:
		strcpy(text, "DDERR_NOEXCLUSIVEMODE");
		strcat(text, ": ");
		strcat(
			text,
			"Operation requires the application to have exclusive mode but the application does not have exclusive "
			"mode."
		);
		break;
	case DDERR_NOFLIPHW:
		strcpy(text, "DDERR_NOFLIPHW");
		strcat(text, ": ");
		strcat(text, "Flipping visible surfaces is not supported.");
		break;
	case DDERR_NOGDI:
		strcpy(text, "DDERR_NOGDI");
		strcat(text, ": ");
		strcat(text, "There is no GDI present.");
		break;
	case DDERR_NOMIRRORHW:
		strcpy(text, "DDERR_NOMIRRORHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because no mirroring hardware is present or available.");
		break;
	case DDERR_NOTFOUND:
		strcpy(text, "DDERR_NOTFOUND");
		strcat(text, ": ");
		strcat(text, "Requested item was not found.");
		break;
	case DDERR_NOOVERLAYHW:
		strcpy(text, "DDERR_NOOVERLAYHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no overlay hardware present or available.");
		break;
	case DDERR_OVERLAPPINGRECTS:
		strcpy(text, "DDERR_OVERLAPPINGRECTS");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because the source and destination rectangles are on the same surface "
			"and overlap each other."
		);
		break;
	case DDERR_NORASTEROPHW:
		strcpy(text, "DDERR_NORASTEROPHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no appropriate raster op hardware present or "
			"available."
		);
		break;
	case DDERR_NOROTATIONHW:
		strcpy(text, "DDERR_NOROTATIONHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no rotation hardware present or available.");
		break;
	case DDERR_NOSTRETCHHW:
		strcpy(text, "DDERR_NOSTRETCHHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no hardware support for stretching.");
		break;
	case DDERR_NOT4BITCOLOR:
		strcpy(text, "DDERR_NOT4BITCOLOR");
		strcat(text, ": ");
		strcat(
			text,
			"DirectDrawSurface is not in 4 bit color palette and the requested operation requires 4 bit color palette."
		);
		break;
	case DDERR_NOT4BITCOLORINDEX:
		strcpy(text, "DDERR_NOT4BITCOLORINDEX");
		strcat(text, ": ");
		strcat(
			text,
			"DirectDrawSurface is not in 4 bit color index palette and the requested operation requires 4 bit color "
			"index palette."
		);
		break;
	case DDERR_NOT8BITCOLOR:
		strcpy(text, "DDERR_NOT8BITCOLOR");
		strcat(text, ": ");
		strcat(text, "DirectDraw Surface is not in 8 bit color mode and the requested operation requires 8 bit color.");
		break;
	case DDERR_NOTEXTUREHW:
		strcpy(text, "DDERR_NOTEXTUREHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no texture mapping hardware present or available."
		);
		break;
	case DDERR_NOVSYNCHW:
		strcpy(text, "DDERR_NOVSYNCHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no hardware support for vertical blank synchronized "
			"operations."
		);
		break;
	case DDERR_NOZBUFFERHW:
		strcpy(text, "DDERR_NOZBUFFERHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no hardware support for zbuffer blting.");
		break;
	case DDERR_NOZOVERLAYHW:
		strcpy(text, "DDERR_NOZOVERLAYHW");
		strcat(text, ": ");
		strcat(
			text,
			"Overlay surfaces could not be z layered based on their BltOrder because the hardware does not support z "
			"layering of overlays."
		);
		break;
	case DDERR_OUTOFCAPS:
		strcpy(text, "DDERR_OUTOFCAPS");
		strcat(text, ": ");
		strcat(text, "The hardware needed for the requested operation has already been allocated.");
		break;
	case DDERR_OUTOFVIDEOMEMORY:
		strcpy(text, "DDERR_OUTOFVIDEOMEMORY");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not have enough video memory to perform the operation.");
		break;
	case DDERR_OVERLAYCANTCLIP:
		strcpy(text, "DDERR_OVERLAYCANTCLIP");
		strcat(text, ": ");
		strcat(text, "Hardware does not support clipped overlays.");
		break;
	case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
		strcpy(text, "DDERR_OVERLAYCOLORKEYONLYONEACTIVE");
		strcat(text, ": ");
		strcat(text, "Can only have ony color key active at one time for overlays.");
		break;
	case DDERR_PALETTEBUSY:
		strcpy(text, "DDERR_PALETTEBUSY");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this palette is being refused because the palette is already locked by another thread."
		);
		break;
	case DDERR_COLORKEYNOTSET:
		strcpy(text, "DDERR_COLORKEYNOTSET");
		strcat(text, ": ");
		strcat(text, "No src color key specified for this operation.");
		break;
	case DDERR_SURFACEALREADYATTACHED:
		strcpy(text, "DDERR_SURFACEALREADYATTACHED");
		strcat(text, ": ");
		strcat(text, "This surface is already attached to the surface it is being attached to.");
		break;
	case DDERR_SURFACEALREADYDEPENDENT:
		strcpy(text, "DDERR_SURFACEALREADYDEPENDENT");
		strcat(text, ": ");
		strcat(text, "This surface is already a dependency of the surface it is being made a dependency of.");
		break;
	case DDERR_SURFACEBUSY:
		strcpy(text, "DDERR_SURFACEBUSY");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this surface is being refused because the surface is already locked by another thread."
		);
		break;
	case DDERR_CANTLOCKSURFACE:
		strcpy(text, "DDERR_CANTLOCKSURFACE");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this surface is being refused because no driver exists which can supply a pointer to the "
			"surface (No DCI-provider or optimized surface)."
		);
		break;
	case DDERR_SURFACEISOBSCURED:
		strcpy(text, "DDERR_SURFACEISOBSCURED");
		strcat(text, ": ");
		strcat(text, "Access to Surface refused because Surface is obscured.");
		break;
	case DDERR_SURFACELOST:
		strcpy(text, "DDERR_SURFACELOST");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this surface is being refused because the surface is gone. The DIRECTDRAWSURFACE object "
			"representing this surface should have Restore called on it."
		);
		break;
	case DDERR_SURFACENOTATTACHED:
		strcpy(text, "DDERR_SURFACENOTATTACHED");
		strcat(text, ": ");
		strcat(text, "The requested surface is not attached.");
		break;
	case DDERR_TOOBIGHEIGHT:
		strcpy(text, "DDERR_TOOBIGHEIGHT");
		strcat(text, ": ");
		strcat(text, "Height requested by DirectDraw is too large.");
		break;
	case DDERR_TOOBIGSIZE:
		strcpy(text, "DDERR_TOOBIGSIZE");
		strcat(text, ": ");
		strcat(text, "Size requested by DirectDraw is too large --  The individual height and width are OK.");
		break;
	case DDERR_TOOBIGWIDTH:
		strcpy(text, "DDERR_TOOBIGWIDTH");
		strcat(text, ": ");
		strcat(text, "Width requested by DirectDraw is too large.");
		break;
	case DDERR_UNSUPPORTEDFORMAT:
		strcpy(text, "DDERR_UNSUPPORTEDFORMAT");
		strcat(text, ": ");
		strcat(text, "FOURCC format requested is unsupported by DirectDraw.");
		break;
	case DDERR_UNSUPPORTEDMASK:
		strcpy(text, "DDERR_UNSUPPORTEDMASK");
		strcat(text, ": ");
		strcat(text, "Bitmask in the pixel format requested is unsupported by DirectDraw.");
		break;
	case DDERR_INVALIDSTREAM:
		strcpy(text, "DDERR_INVALIDSTREAM");
		strcat(text, ": ");
		strcat(text, "The specified stream contains invalid data.");
		break;
	case DDERR_VERTICALBLANKINPROGRESS:
		strcpy(text, "DDERR_VERTICALBLANKINPROGRESS");
		strcat(text, ": ");
		strcat(text, "Vertical blank is in progress.");
		break;
	case DDERR_WASSTILLDRAWING:
		strcpy(text, "DDERR_WASSTILLDRAWING");
		strcat(text, ": ");
		strcat(
			text,
			"Informs DirectDraw that the previous Blt which is transfering information to or from this Surface is "
			"incomplete."
		);
		break;
	case DDERR_XALIGN:
		strcpy(text, "DDERR_XALIGN");
		strcat(text, ": ");
		strcat(text, "Rectangle provided was not horizontally aligned on reqd. boundary.");
		break;
	case DDERR_INVALIDDIRECTDRAWGUID:
		strcpy(text, "DDERR_INVALIDDIRECTDRAWGUID");
		strcat(text, ": ");
		strcat(text, "The GUID passed to DirectDrawCreate is not a valid DirectDraw driver identifier.");
		break;
	case DDERR_DIRECTDRAWALREADYCREATED:
		strcpy(text, "DDERR_DIRECTDRAWALREADYCREATED");
		strcat(text, ": ");
		strcat(text, "A DirectDraw object representing this driver has already been created for this process.");
		break;
	case DDERR_NODIRECTDRAWHW:
		strcpy(text, "DDERR_NODIRECTDRAWHW");
		strcat(text, ": ");
		strcat(
			text,
			"A hardware only DirectDraw object creation was attempted but the driver did not support any hardware."
		);
		break;
	case DDERR_PRIMARYSURFACEALREADYEXISTS:
		strcpy(text, "DDERR_PRIMARYSURFACEALREADYEXISTS");
		strcat(text, ": ");
		strcat(text, "This process already has created a primary surface.");
		break;
	case DDERR_NOEMULATION:
		strcpy(text, "DDERR_NOEMULATION");
		strcat(text, ": ");
		strcat(text, "Software emulation not available.");
		break;
	case DDERR_REGIONTOOSMALL:
		strcpy(text, "DDERR_REGIONTOOSMALL");
		strcat(text, ": ");
		strcat(text, "Region passed to Clipper::GetClipList is too small.");
		break;
	case DDERR_CLIPPERISUSINGHWND:
		strcpy(text, "DDERR_CLIPPERISUSINGHWND");
		strcat(text, ": ");
		strcat(text, "An attempt was made to set a clip list for a clipper object that is already monitoring an hwnd.");
		break;
	case DDERR_NOCLIPPERATTACHED:
		strcpy(text, "DDERR_NOCLIPPERATTACHED");
		strcat(text, ": ");
		strcat(text, "No clipper object attached to surface object.");
		break;
	case DDERR_NOHWND:
		strcpy(text, "DDERR_NOHWND");
		strcat(text, ": ");
		strcat(
			text,
			"Clipper notification requires an HWND or no HWND has previously been set as the CooperativeLevel HWND."
		);
		break;
	case DDERR_HWNDSUBCLASSED:
		strcpy(text, "DDERR_HWNDSUBCLASSED");
		strcat(text, ": ");
		strcat(
			text,
			"HWND used by DirectDraw CooperativeLevel has been subclassed, this prevents DirectDraw from restoring "
			"state."
		);
		break;
	case DDERR_HWNDALREADYSET:
		strcpy(text, "DDERR_HWNDALREADYSET");
		strcat(text, ": ");
		strcat(
			text,
			"The CooperativeLevel HWND has already been set. It can not be reset while the process has surfaces or "
			"palettes created."
		);
		break;
	case DDERR_NOPALETTEATTACHED:
		strcpy(text, "DDERR_NOPALETTEATTACHED");
		strcat(text, ": ");
		strcat(text, "No palette object attached to this surface.");
		break;
	case DDERR_NOPALETTEHW:
		strcpy(text, "DDERR_NOPALETTEHW");
		strcat(text, ": ");
		strcat(text, "No hardware support for 16 or 256 color palettes.");
		break;
	case DDERR_BLTFASTCANTCLIP:
		strcpy(text, "DDERR_BLTFASTCANTCLIP");
		strcat(text, ": ");
		strcat(text, "Cannot BltFast if a clipper object is attached to the source surface.");
		break;
	case DDERR_NOBLTHW:
		strcpy(text, "DDERR_NOBLTHW");
		strcat(text, ": ");
		strcat(text, "No blter.");
		break;
	case DDERR_NODDROPSHW:
		strcpy(text, "DDERR_NODDROPSHW");
		strcat(text, ": ");
		strcat(text, "No DirectDraw ROP hardware.");
		break;
	case DDERR_OVERLAYNOTVISIBLE:
		strcpy(text, "DDERR_OVERLAYNOTVISIBLE");
		strcat(text, ": ");
		strcat(text, "Overlay is not visible (GetOverlayPosition).");
		break;
	case DDERR_NOOVERLAYDEST:
		strcpy(text, "DDERR_NOOVERLAYDEST");
		strcat(text, ": ");
		strcat(text, "Overlay has no destination (No UpdateOverlay).");
		break;
	case DDERR_INVALIDPOSITION:
		strcpy(text, "DDERR_INVALIDPOSITION");
		strcat(text, ": ");
		strcat(text, "Overlay has invalid position.");
		break;
	case DDERR_NOTAOVERLAYSURFACE:
		strcpy(text, "DDERR_NOTAOVERLAYSURFACE");
		strcat(text, ": ");
		strcat(text, "Overlay member called for a non-overlay surface.");
		break;
	case DDERR_EXCLUSIVEMODEALREADYSET:
		strcpy(text, "DDERR_EXCLUSIVEMODEALREADYSET");
		strcat(text, ": ");
		strcat(text, "An attempt was made to set the cooperative level when it was already set to exclusive.");
		break;
	case DDERR_NOTFLIPPABLE:
		strcpy(text, "DDERR_NOTFLIPPABLE");
		strcat(text, ": ");
		strcat(text, "An attempt has been made to flip a surface that is not flippable.");
		break;
	case DDERR_CANTDUPLICATE:
		strcpy(text, "DDERR_CANTDUPLICATE");
		strcat(text, ": ");
		strcat(text, "Can't duplicate primary & 3D surfaces, or surfaces that are implicitly created.");
		break;
	case DDERR_NOTLOCKED:
		strcpy(text, "DDERR_NOTLOCKED");
		strcat(text, ": ");
		strcat(
			text,
			"Surface was not locked.  An attempt to unlock a surface that was not locked at all, or by this process, "
			"has been attempted."
		);
		break;
	case DDERR_CANTCREATEDC:
		strcpy(text, "DDERR_CANTCREATEDC");
		strcat(text, ": ");
		strcat(
			text,
			"Windows can not create any more DCs, or a DC was requested for a palette-indexed surface with an unset "
			"palette."
		);
		break;
	case DDERR_NODC:
		strcpy(text, "DDERR_NODC");
		strcat(text, ": ");
		strcat(text, "No DC was ever created for this surface.");
		break;
	case DDERR_WRONGMODE:
		strcpy(text, "DDERR_WRONGMODE");
		strcat(text, ": ");
		strcat(text, "This surface can not be restored because it was created in a different mode.");
		break;
	case DDERR_IMPLICITLYCREATED:
		strcpy(text, "DDERR_IMPLICITLYCREATED");
		strcat(text, ": ");
		strcat(text, "This surface can not be restored because it is an implicitly created surface.");
		break;
	case DDERR_NOTPALETTIZED:
		strcpy(text, "DDERR_NOTPALETTIZED");
		strcat(text, ": ");
		strcat(text, "The surface being used is not a palette-based surface.");
		break;
	case DDERR_UNSUPPORTEDMODE:
		strcpy(text, "DDERR_UNSUPPORTEDMODE");
		strcat(text, ": ");
		strcat(text, "The display is currently in an unsupported mode.");
		break;
	case DDERR_NOMIPMAPHW:
		strcpy(text, "DDERR_NOMIPMAPHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no mip-map texture mapping hardware present or "
			"available."
		);
		break;
	case DDERR_INVALIDSURFACETYPE:
		strcpy(text, "DDERR_INVALIDSURFACETYPE");
		strcat(text, ": ");
		strcat(text, "The requested action could not be performed because the surface was of the wrong type.");
		break;
	case DDERR_NOOPTIMIZEHW:
		strcpy(text, "DDERR_NOOPTIMIZEHW");
		strcat(text, ": ");
		strcat(text, "Device does not support optimized surfaces, therefore no video memory optimized surfaces.");
		break;
	case DDERR_NOTLOADED:
		strcpy(text, "DDERR_NOTLOADED");
		strcat(text, ": ");
		strcat(text, "Surface is an optimized surface, but has not yet been allocated any memory.");
		break;
	case DDERR_NOFOCUSWINDOW:
		strcpy(text, "DDERR_NOFOCUSWINDOW");
		strcat(text, ": ");
		strcat(text, "Attempt was made to create or set a device window without first setting the focus window.");
		break;
	case DDERR_DCALREADYCREATED:
		strcpy(text, "DDERR_DCALREADYCREATED");
		strcat(text, ": ");
		strcat(text, "A DC has already been returned for this surface. Only one DC can be retrieved per surface.");
		break;
	case DDERR_NONONLOCALVIDMEM:
		strcpy(text, "DDERR_NONONLOCALVIDMEM");
		strcat(text, ": ");
		strcat(
			text,
			"An attempt was made to allocate non-local video memory from a device that does not support non-local "
			"video memory."
		);
		break;
	case DDERR_CANTPAGELOCK:
		strcpy(text, "DDERR_CANTPAGELOCK");
		strcat(text, ": ");
		strcat(text, "The attempt to page lock a surface failed.");
		break;
	case DDERR_CANTPAGEUNLOCK:
		strcpy(text, "DDERR_CANTPAGEUNLOCK");
		strcat(text, ": ");
		strcat(text, "The attempt to page unlock a surface failed.");
		break;
	case DDERR_NOTPAGELOCKED:
		strcpy(text, "DDERR_NOTPAGELOCKED");
		strcat(text, ": ");
		strcat(text, "An attempt was made to page unlock a surface with no outstanding page locks.");
		break;
	case DDERR_MOREDATA:
		strcpy(text, "DDERR_MOREDATA");
		strcat(text, ": ");
		strcat(text, "There is more data available than the specified buffer size could hold.");
		break;
	case DDERR_EXPIRED:
		strcpy(text, "DDERR_EXPIRED");
		strcat(text, ": ");
		strcat(text, "The data has expired and is therefore no longer valid.");
		break;
	case DDERR_VIDEONOTACTIVE:
		strcpy(text, "DDERR_VIDEONOTACTIVE");
		strcat(text, ": ");
		strcat(text, "The video port is not active.");
		break;
	case DDERR_DEVICEDOESNTOWNSURFACE:
		strcpy(text, "DDERR_DEVICEDOESNTOWNSURFACE");
		strcat(text, ": ");
		strcat(
			text,
			"Surfaces created by one direct draw device cannot be used directly by another direct draw device."
		);
		break;
	/* These codes have no text. The native compare tree has one case per code. */
	/* NOLINTBEGIN(bugprone-branch-clone) */
	case D3DERR_BADMAJORVERSION:
		return;
	case D3DERR_BADMINORVERSION:
		return;
	case D3DERR_INVALID_DEVICE:
		return;
	case D3DERR_INITFAILED:
		return;
	case D3DERR_DEVICEAGGREGATED:
		return;
	case D3DERR_EXECUTE_CREATE_FAILED:
		return;
	case D3DERR_EXECUTE_DESTROY_FAILED:
		return;
	case D3DERR_EXECUTE_LOCK_FAILED:
		return;
	case D3DERR_EXECUTE_UNLOCK_FAILED:
		return;
	case D3DERR_EXECUTE_LOCKED:
		return;
	case D3DERR_EXECUTE_NOT_LOCKED:
		return;
	case D3DERR_EXECUTE_FAILED:
		return;
	case D3DERR_EXECUTE_CLIPPED_FAILED:
		return;
	case D3DERR_TEXTURE_NO_SUPPORT:
		return;
	case D3DERR_TEXTURE_CREATE_FAILED:
		return;
	case D3DERR_TEXTURE_DESTROY_FAILED:
		return;
	case D3DERR_TEXTURE_LOCK_FAILED:
		return;
	case D3DERR_TEXTURE_UNLOCK_FAILED:
		return;
	case D3DERR_TEXTURE_LOAD_FAILED:
		return;
	case D3DERR_TEXTURE_SWAP_FAILED:
		return;
	case D3DERR_TEXTURE_LOCKED:
		return;
	case D3DERR_TEXTURE_NOT_LOCKED:
		return;
	case D3DERR_TEXTURE_GETSURF_FAILED:
		return;
	case D3DERR_MATRIX_CREATE_FAILED:
		return;
	case D3DERR_MATRIX_DESTROY_FAILED:
		return;
	case D3DERR_MATRIX_SETDATA_FAILED:
		return;
	case D3DERR_MATRIX_GETDATA_FAILED:
		return;
	case D3DERR_SETVIEWPORTDATA_FAILED:
		return;
	case D3DERR_INVALIDCURRENTVIEWPORT:
		return;
	case D3DERR_INVALIDPRIMITIVETYPE:
		return;
	case D3DERR_INVALIDVERTEXTYPE:
		return;
	case D3DERR_TEXTURE_BADSIZE:
		return;
	case D3DERR_INVALIDRAMPTEXTURE:
		return;
	case D3DERR_MATERIAL_CREATE_FAILED:
		return;
	case D3DERR_MATERIAL_DESTROY_FAILED:
		return;
	case D3DERR_MATERIAL_SETDATA_FAILED:
		return;
	case D3DERR_MATERIAL_GETDATA_FAILED:
		return;
	case D3DERR_INVALIDPALETTE:
		return;
	case D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY:
		return;
	case D3DERR_ZBUFF_NEEDS_VIDEOMEMORY:
		return;
	case D3DERR_SURFACENOTINVIDMEM:
		return;
	case D3DERR_LIGHT_SET_FAILED:
		return;
	case D3DERR_LIGHTHASVIEWPORT:
		return;
	case D3DERR_LIGHTNOTINTHISVIEWPORT:
		return;
	case D3DERR_SCENE_IN_SCENE:
		return;
	case D3DERR_SCENE_NOT_IN_SCENE:
		return;
	case D3DERR_SCENE_BEGIN_FAILED:
		return;
	case D3DERR_SCENE_END_FAILED:
		return;
	case D3DERR_INBEGIN:
		return;
	case D3DERR_NOTINBEGIN:
		return;
	case D3DERR_NOVIEWPORTS:
		return;
	case D3DERR_VIEWPORTDATANOTSET:
		return;
	case D3DERR_VIEWPORTHASNODEVICE:
		return;
	case D3DERR_NOCURRENTVIEWPORT:
		return;
	case D3DERR_WRONGTEXTUREFORMAT:
		return;
	case D3DERR_UNSUPPORTEDCOLOROPERATION:
		return;
	case D3DERR_UNSUPPORTEDCOLORARG:
		return;
	case D3DERR_UNSUPPORTEDALPHAOPERATION:
		return;
	case D3DERR_UNSUPPORTEDALPHAARG:
		return;
	case D3DERR_TOOMANYOPERATIONS:
		return;
	case D3DERR_CONFLICTINGTEXTUREFILTER:
		return;
	case D3DERR_UNSUPPORTEDFACTORVALUE:
		return;
	case D3DERR_CONFLICTINGRENDERSTATE:
		return;
	case D3DERR_UNSUPPORTEDTEXTUREFILTER:
		return;
	case D3DERR_CONFLICTINGTEXTUREPALETTE:
		return;
	case D3DERR_DRIVERINTERNALERROR:
		return;
	case D3DERR_NOTFOUND:
		return;
	case D3DERR_MOREDATA:
		return;
	case D3DERR_DEVICELOST:
		return;
	case D3DERR_DEVICENOTRESET:
		return;
	case D3DERR_NOTAVAILABLE:
		return;
	case D3DERR_INVALIDDEVICE:
		return;
	case D3DERR_INVALIDCALL:
		return;
	case D3DERR_DRIVERINVALIDCALL:
		return;
		/* NOLINTEND(bugprone-branch-clone) */
	}
}

/* ADDRESS: GOLD 0x0041bdd0 */
/* ADDRESS: GOLDDE 0x0041bdd0 */
unsigned char dd_RestoreAllSurfacesIfActive(void)
{
	void* o;

	if (dd_DisplayMode == 0 || *(int*) &dd_DD == 0) {
		return 1;
	}
	o = dd_DD;
	return ((int(__stdcall*)(void*))(*(void***) o)[0x64 / 4])(o) == 0;
}

/* Inferred name; the native diagnostic identifies Dd_vesa.c. */
/* ADDRESS: GOLD 0x0041be00 */
/* ADDRESS: GOLDDE 0x0041be00 */
void dd_ReleaseDisplayResources(void)
{
	int mode;
	void* object;

	mode = dd_DisplayMode;
	*(int*) &dd_LockedPixels = 0;
	dd_BackBufferCleared = 0;
	dd_BackBufferPresented = 0;
	if (mode == 4) {
		mode = 3;
		dd_DisplayMode = mode;
	}
	else if (mode == 2) {
		mode = 1;
		dd_DisplayMode = mode;
	}
	switch (mode) {
	case 3:
		object = dd_FrontBuffer;
		if (object != 0) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_FrontBuffer = 0;
		}
		object = dd_DD;
		if (object != 0) {
			d3d_LastResult =
				((int(__stdcall*)(void*, void*, int))(*(void***) object)[20])(object, *(void**) ((int) &dd_Window), 8);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
					0x1d9,
					"dd_DD->lpVtbl->SetCooperativeLevel(dd_DD, dd_Window, DDSCL_NORMAL)"
				);
			}
			object = dd_DD;
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_DD = 0;
		}
		object = dd_DDBase;
		if (object != 0) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_DDBase = 0;
		}
		if (dd_SoftwareBuffer != 0) {
			m_FreeTracked(dd_SoftwareBuffer);
			dd_SoftwareBuffer = 0;
		}
		return;
	case 1:
		object = dd_WindowClipper;
		if (object != 0) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_WindowClipper = 0;
		}
		object = dd_FrontBuffer;
		if (object != 0) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_FrontBuffer = 0;
		}
		object = dd_BackBuffer;
		if (object != 0) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_BackBuffer = 0;
		}
		object = dd_DD;
		if (object != 0) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_DD = 0;
		}
		object = dd_DDBase;
		if (object != 0) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
			dd_DDBase = 0;
		}
		if (dd_SoftwareBuffer != 0) {
			m_FreeTracked(dd_SoftwareBuffer);
			dd_SoftwareBuffer = 0;
		}
		return;
	case 0:
		DeleteObject(*(HGDIOBJ*) ((int) &dd_DibSection));
		return;
	}
}

/* Inferred callback name; native RET 0x14 and enumeration caller establish ABI. */
/* ADDRESS: GOLD 0x0041bf80 */
/* ADDRESS: GOLDDE 0x0041bf80 */
int CALLBACK dd_EnumDriversCallback(GUID* guid, char* description, char* name, void* context, void* monitor)
{
	strcpy(dd_Drivers[dd_DriverCount].description, description);
	strcpy(dd_Drivers[dd_DriverCount].name, name);
	if (guid == 0) {
		dd_Drivers[dd_DriverCount].guid = 0;
		{
			int n2;
			char* dst;
			n2 = 16;
			dst = dd_Drivers[dd_DriverCount].gap;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) dst;
				int fill_len_ = (int) n2;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov ebx, n2          ; ebx = byte count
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
	}
	else {
		{
			int n;
			char* dst;
			n = 16;
			dst = dd_Drivers[dd_DriverCount].gap;
#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) guid;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, guid        ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		dd_Drivers[dd_DriverCount].guid = (GUID*) dd_Drivers[dd_DriverCount].gap;
	}
	dd_DriverCount++;
	return dd_DriverCount != 8;
}

/* Inferred name; native capability masks and record offsets define the contract. */
/* ADDRESS: GOLD 0x0041c080 */
/* ADDRESS: GOLDDE 0x0041c080 */
void dd_ExtractDeviceCaps(DD_CAPS_DESC* desc, DD_DEVICE* device)
{
	int usable;
	unsigned int software;

	software = device->info.software;
	{
		int bytes = sizeof(DD_DEVICE_CAPS);
		char* dst = (char*) &device->info;

#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = bytes;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, bytes       ; ebx = byte count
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
	device->info.software = software;

	usable = (desc->flags & 0x300) && (desc->flags & 0x40) && (desc->tri.blend & 0x82);
	device->info.transform = (desc->flags & 1) && desc->clipping == 1;
	if (desc->flags & 0x40) {
		device->info.zBuffer = !(desc->tri.raster & 0x8000);
		if (device->info.zBuffer) {
			device->info.zmode = 1;
			device->info.wBuffer = (desc->tri.raster & 0x40000) != 0;
		}
		else {
			device->info.zmode = 0;
		}
		device->info.dither = (desc->tri.raster & 1) != 0;
		device->info.antialias = (desc->tri.raster & 0x800) != 0;
		device->info.alphaShade = (desc->tri.shade & 0x1000) || (desc->tri.shade & 0x4000);
		if (!device->info.alphaShade) {
			device->info.stipple = (desc->tri.shade & 0x2000) || (desc->tri.raster & 0x200);
		}
		device->info.stippleOnly = !device->info.alphaShade && device->info.stipple;
		device->info.vertexFog = (desc->tri.raster & 0x80) != 0;
	}
	if (usable) {
		device->info.perspective = (desc->tri.texture & 1) != 0;
		device->info.linear = (desc->tri.filter & 2) != 0;
		device->info.mipfilter = 1;
		if (device->info.linear) {
			if (desc->tri.filter & 0x20) {
				device->info.mipfilter = 3;
			}
			else if (desc->tri.filter & 8) {
				device->info.mipfilter = 2;
			}
		}
		else {
			if (desc->tri.filter & 0x10) {
				device->info.mipfilter = 3;
			}
			else if (desc->tri.filter & 4) {
				device->info.mipfilter = 2;
			}
		}
		device->info.subpixel = (desc->tri.raster & 0x20) != 0;
		device->info.multitexture = desc->simultaneousTextures >= 2 && (desc->textureOps & 8) && !device->info.software;
		device->info.minTextureWidth = desc->minTextureWidth;
		device->info.minTextureHeight = desc->minTextureHeight;
		device->info.maxTextureWidth = desc->maxTextureWidth;
		if (device->info.maxTextureWidth == 0) {
			device->info.maxTextureWidth = 0x400;
		}
		device->info.maxTextureHeight = desc->maxTextureHeight;
		if (device->info.maxTextureHeight == 0) {
			device->info.maxTextureHeight = 0x400;
		}
		if ((desc->tri.destBlend & 0x20) && (desc->tri.srcBlend & 0x10)) {
			device->info.trans_destblend = 6;
			device->info.trans_srcblend = 5;
		}
		else {
			if (desc->tri.destBlend & 0x20) {
				device->info.trans_destblend = 6;
			}
			else if ((desc->tri.destBlend & 2) && (desc->tri.srcBlend & 2)) {
				device->info.trans_destblend = 2;
			}
			else if (desc->tri.destBlend & 4) {
				device->info.trans_destblend = 3;
			}
			else if (desc->tri.destBlend & 0x100) {
				device->info.trans_destblend = 9;
			}
			else {
				device->info.trans_destblend = 1;
				device->info.alphaShade = 0;
			}
			device->info.trans_srcblend = 2;
		}
		if ((desc->tri.destBlend & 2) && (desc->tri.srcBlend & 2)) {
			device->info.glow_destblend = 2;
			device->info.glow_srcblend = 2;
		}
		else {
			device->info.glow_destblend = device->info.trans_destblend;
			device->info.glow_srcblend = device->info.trans_srcblend;
		}
	}
}

/* ADDRESS: GOLD 0x0041c420 */
/* ADDRESS: GOLDDE 0x0041c420 */
int dd_GetBitDepthFlag(int bits_per_pixel)
{
	if (bits_per_pixel == 8) {
		return 0x800;
	}
	else if (bits_per_pixel == 0x10) {
		return 0x400;
	}
	else if (bits_per_pixel == 0x18) {
		return 0x200;
	}
	return bits_per_pixel == 0x20 ? 0x100 : 0;
}

/* ADDRESS: GOLD 0x0041c460 */
/* ADDRESS: GOLDDE 0x0041c460 */
int __stdcall dd_EnumDevicesCallback(
	void* guid,
	char* description,
	char* name,
	DD_CAPS_DESC* hardware,
	DD_CAPS_DESC* emulation,
	int depth
)
{
	if (hardware->colorModel) {
		int n;
		if (!(hardware->renderDepths & dd_GetBitDepthFlag(depth))) {
			return 1;
		}
		if (hardware->colorModel == 1) {
			return 1;
		}
		if (!(hardware->flags & 0x40)) {
			return 1;
		}
		{
			char* dst;
			n = sizeof(GUID);
			dst = (char*) &dd_Devices[dd_DeviceCount].guid;
#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) guid;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, guid        ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		strcpy(dd_Devices[dd_DeviceCount].description, description);
		strcpy(dd_Devices[dd_DeviceCount].name, name);
		{
			char* dst;
			n = sizeof(DD_CAPS_DESC);
			dst = (char*) &dd_Devices[dd_DeviceCount].desc;
#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) hardware;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, hardware        ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		dd_Devices[dd_DeviceCount].info.software = 0;
		dd_ExtractDeviceCaps(&dd_Devices[dd_DeviceCount].desc, &dd_Devices[dd_DeviceCount]);
		dd_DeviceCount++;
	}
	else {
		int n;

		if (!(emulation->renderDepths & dd_GetBitDepthFlag(depth))) {
			return 1;
		}
		if (emulation->colorModel == 1) {
			return 1;
		}
		if (!(emulation->flags & 0x40)) {
			return 1;
		}
		{
			char* dst;
			n = sizeof(GUID);
			dst = (char*) &dd_Devices[dd_DeviceCount].guid;
#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) guid;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, guid        ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L3         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L3:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		strcpy(dd_Devices[dd_DeviceCount].description, description);
		strcpy(dd_Devices[dd_DeviceCount].name, name);
		{
			char* dst;
			n = sizeof(DD_CAPS_DESC);
			dst = (char*) &dd_Devices[dd_DeviceCount].desc;
#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) emulation;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, emulation        ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L4         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L4:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		dd_Devices[dd_DeviceCount].info.software = 1;
		dd_ExtractDeviceCaps(&dd_Devices[dd_DeviceCount].desc, &dd_Devices[dd_DeviceCount]);
		dd_DeviceCount++;
	}
	return dd_DeviceCount != 8;
}

/* ADDRESS: GOLD 0x0041c6f0 */
/* ADDRESS: GOLDDE 0x0041c6f0 */
char* d3_FormatGuid(Guid* guid, char* out)
{
	char* r;

	r = 0;
	if (guid != 0 && out != 0) {
		sprintf(
			out,
			"%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x",
			guid->d1,
			guid->d2,
			guid->d3,
			guid->d4[0],
			guid->d4[1],
			guid->d4[2],
			guid->d4[3],
			guid->d4[4],
			guid->d4[5],
			guid->d4[6],
			guid->d4[7]
		);
		r = out;
	}
	return r;
}

/* ADDRESS: GOLD 0x0041c760 */
/* ADDRESS: GOLDDE 0x0041c760 */
char d3_ParseGuid(const char* s, Guid* g)
{
	int d1;
	int d2;
	int d3;
	int b[8];
	char r;

	r = 0;
	if (s != 0 && *s != 0 && g != 0) {
		sscanf(
			s,
			"%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x",
			&d1,
			&d2,
			&d3,
			&b[0],
			&b[1],
			&b[2],
			&b[3],
			&b[4],
			&b[5],
			&b[6],
			&b[7]
		);
		g->d1 = d1;
		g->d2 = d2;
		g->d3 = d3;
		g->d4[0] = b[0];
		g->d4[1] = b[1];
		g->d4[2] = b[2];
		g->d4[3] = b[3];
		g->d4[4] = b[4];
		g->d4[5] = b[5];
		g->d4[6] = b[6];
		g->d4[7] = b[7];
		r = 1;
	}
	return r;
}

/* ADDRESS: GOLD 0x0041c830 */
/* ADDRESS: GOLDDE 0x0041c830 */
BOOL CALLBACK dd_SelectDeviceDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	int saved;
	int i;
	char text[512];
	char guidtext[256];

	saved = 0;
	switch (msg) {
	case WM_COMMAND:
		switch (wParam & 0xffff) {
		case 0x66: {
			int sel;
			GUID* driver;
			IDirectDraw4* ddraw4;
			IDirectDraw* ddraw1;

			sel = (int) SendMessageA(dd_DriverCombo, CB_GETCURSEL, 0, 0);
			if (sel == dd_LastDriver) {
				return 1;
			}
			dd_LastDriver = sel;
			driver = (GUID*) SendMessageA(dd_DriverCombo, CB_GETITEMDATA, (WPARAM) sel, 0);
			SendMessageA(dd_DeviceCombo, CB_RESETCONTENT, 0, 0);
			dd_DeviceCount = 0;
			if (DirectDrawCreate(driver, &ddraw1, 0) == 0) {
				IDirect3D3* d3d3;

				d3d_LastResult = ddraw1->lpVtbl->QueryInterface(ddraw1, &IID_IDirectDraw4, (void**) &ddraw4);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
						939,
						"ddraw1->lpVtbl->QueryInterface(ddraw1, &IID_IDirectDraw4, &ddraw4)"
					);
				}
				if (d3d_LastResult == 0) {
					d3d_LastResult = ddraw4->lpVtbl->QueryInterface(ddraw4, &IID_IDirect3D3, (void**) &d3d3);
					if (d3d_LastResult != 0) {
						d3d_LogResultError(
							"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
							944,
							"ddraw4->lpVtbl->QueryInterface(ddraw4, &IID_IDirect3D3, &d3d3)"
						);
					}
					if (d3d_LastResult == 0) {
						d3d_LastResult =
							d3d3->lpVtbl->EnumDevices(d3d3, dd_EnumDevicesCallback, (void*) DialogArgument1);
						if (d3d_LastResult != 0) {
							d3d_LogResultError(
								"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
								947,
								"d3d3->lpVtbl->EnumDevices(d3d3, d3d_EnumDeviceCallback, (void *)dd_BitPlanes)"
							);
						}
						dd_ComResult = d3d3->lpVtbl->Release(d3d3);
						d3d3 = 0;
					}
					dd_ComResult = ddraw4->lpVtbl->Release(ddraw4);
					ddraw4 = 0;
				}
				dd_ComResult = ddraw1->lpVtbl->Release(ddraw1);
				ddraw1 = 0;
			}
			for (i = 0; i < dd_DeviceCount; i++) {
				int added;

				strcpy(text, dd_Devices[i].description);
				strcat(text, " (");
				strcat(text, dd_Devices[i].name);
				strcat(text, ")");
				added = (int) SendMessageA(dd_DeviceCombo, CB_ADDSTRING, 0, (LPARAM) text);
				SendMessageA(dd_DeviceCombo, CB_SETITEMDATA, (WPARAM) added, (LPARAM) &dd_Devices[i].guid);
				if (!dd_Devices[i].info.software) {
					saved = added;
				}
			}
			SendMessageA(dd_DeviceCombo, CB_SETCURSEL, (WPARAM) saved, 0);
			return 1;
		}
		case 1:
			PostMessageA(hwnd, WM_CLOSE, 0, 0);
			return 1;
		default:
			break;
		}
		break;
	case WM_INITDIALOG:
		dd_DriverCombo = GetDlgItem(hwnd, 0x66);
		dd_DeviceCombo = GetDlgItem(hwnd, 0x67);
		SetWindowTextA(hwnd, txt_TextTable.txt_TextEntries[TXT_DIALOG_CAPTION]);
		SetDlgItemTextA(hwnd, 0x68, txt_TextTable.txt_TextEntries[14464]);
		SetDlgItemTextA(hwnd, 0x69, txt_TextTable.txt_TextEntries[14465]);
		if (DialogArgument4 != 0) {
			IDirect3D3* d3d;

			SetWindowLongA(hwnd, GWL_STYLE, GetWindowLongA(hwnd, GWL_STYLE) & 0xff3fffff);
			EnableWindow(dd_DriverCombo, 0);
			while (ShowCursor(1) < 1) {
			}
			SendMessageA(dd_DeviceCombo, CB_RESETCONTENT, 0, 0);
			d3d = (IDirect3D3*) DialogArgument5;
			dd_DeviceCount = 0;
			d3d_LastResult = d3d->lpVtbl->EnumDevices(d3d, dd_EnumDevicesCallback, (void*) DialogArgument1);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
					889,
					"dd_D3D3->lpVtbl->EnumDevices(dd_D3D3, d3d_EnumDeviceCallback, (void *)dd_BitPlanes)"
				);
			}
			for (i = 0; i < dd_DeviceCount; i++) {
				int added;

				strcpy(text, dd_Devices[i].description);
				strcat(text, " (");
				strcat(text, dd_Devices[i].name);
				strcat(text, ")");
				added = (int) SendMessageA(dd_DeviceCombo, CB_ADDSTRING, 0, (LPARAM) text);
				SendMessageA(dd_DeviceCombo, CB_SETITEMDATA, (WPARAM) added, (LPARAM) &dd_Devices[i].guid);
				if (!dd_Devices[i].info.software) {
					saved = added;
				}
			}
			SendMessageA(dd_DeviceCombo, CB_SETCURSEL, (WPARAM) saved, 0);
			BringWindowToTop(hwnd);
			return 1;
		}
		else {
			for (i = 0; i < dd_DriverCount; i++) {
				int added;

				strcpy(text, dd_Drivers[i].description);
				strcat(text, " (");
				strcat(text, dd_Drivers[i].name);
				strcat(text, ")");
				added = (int) SendMessageA(dd_DriverCombo, CB_ADDSTRING, 0, (LPARAM) text);
				SendMessageA(dd_DriverCombo, CB_SETITEMDATA, (WPARAM) added, (LPARAM) dd_Drivers[i].guid);
			}
			SendMessageA(dd_DriverCombo, CB_SETCURSEL, (WPARAM) saved, 0);
			SendMessageA(hwnd, WM_COMMAND, 0x66, (LPARAM) dd_DriverCombo);
			BringWindowToTop(hwnd);
			return 1;
		}
	case WM_CLOSE: {
		int key;
		char* value;
		int data;

		key = io_OpenRegistryKey("dd_vesa", 2);
		if (key != 0) {
			if (DialogArgument4 == 0) {
				data = (int) SendMessageA(dd_DriverCombo, CB_GETCURSEL, 0, 0);
				data = (int) SendMessageA(dd_DriverCombo, CB_GETITEMDATA, (WPARAM) data, 0);
				if (data != 0) {
					value = d3_FormatGuid((Guid*) data, guidtext);
					if (value != 0) {
						io_WriteRegistryString(key, (int) "dd_Guid", value);
					}
				}
				else {
					io_WriteRegistryString(key, (int) "dd_Guid", "00000000-0000-0000-0000000000000000");
				}
			}
		write_device:
			data = (int) SendMessageA(dd_DeviceCombo, CB_GETCURSEL, 0, 0);
			data = (int) SendMessageA(dd_DeviceCombo, CB_GETITEMDATA, (WPARAM) data, 0);
			if (data != 0) {
				value = d3_FormatGuid((Guid*) data, guidtext);
				if (value != 0) {
					io_WriteRegistryString(key, (int) "d3d_Guid", value);
				}
			}
			else {
				io_WriteRegistryString(key, (int) "d3d_Guid", "00000000-0000-0000-0000000000000000");
			}
		close_key:
			io_CloseRegistryKey(key);
		}
		while (ShowCursor(0) > 0) {
		}
		EndDialog(hwnd, 0);
		return 1;
	}
	default:
		break;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0041cf60 */
/* ADDRESS: GOLDDE 0x0041cf60 */
void dd_ShowDeviceSelectionDialog(int a, int unused, HWND owner, char flag, int context)
{
	HINSTANCE library;

	library = LoadLibraryA("d3_resource.dll");
	DialogArgument4 = flag;
	DialogArgument5 = context;
	DialogArgument1 = a;
	if (library != 0) {
		DialogBoxParamA(library, MAKEINTRESOURCEA(101), owner, dd_SelectDeviceDialogProc, 0);
		FreeLibrary(library);
	}
}

/* Inferred name; Dd_vesa.c diagnostics and the enumeration/create calls identify it. */
/* ADDRESS: GOLD 0x0041cfb0 */
/* ADDRESS: GOLDDE 0x0041cfb0 */
char dd_SelectDirectDrawDriver(int mode, int dialog_argument, HWND owner, int dialog_option)
{
	char buffer[0x100];
	Guid parsed_guid;
	GUID* selected;
	int key;
	int i;
	char need_prompt;
	char prompted;
	void* object;

	dd_DriverCount = 0;
	if (DirectDrawEnumerateExA(dd_EnumDriversCallback, 0, mode == 3 || mode == 4 ? 7 : 0) != 0 || dd_DriverCount == 0) {
		return 0;
	}
	selected = 0;
	if (dd_DriverCount > 1) {
		need_prompt = 1;
		prompted = 0;
		for (;;) {
			if (prompted) {
				need_prompt = 0;
			}
			key = io_OpenRegistryKey("dd_vesa", 1);
			if (key != -1) {
				if (io_ReadRegistryString((HKEY) key, "dd_Guid", buffer)) {
					if (strcmp("00000000-0000-0000-0000000000000000", buffer) == 0) {
						selected = 0;
						need_prompt = 0;
					}
					else if (d3_ParseGuid(buffer, &parsed_guid)) {
						for (i = 0; i < dd_DriverCount; i++) {
							if (memcmp(&parsed_guid, dd_Drivers[i].gap, 16) == 0) {
								selected = dd_Drivers[i].guid;
								need_prompt = 0;
							}
						}
					}
				}
				io_CloseRegistryKey(key);
			}
			if (!need_prompt) {
				break;
			}
			dd_ShowDeviceSelectionDialog(dialog_argument, dialog_option, owner, 0, 0);
			prompted = 1;
		}
	}
	else {
		selected = dd_Drivers[0].guid;
	}
	if (DirectDrawCreate(selected, (IDirectDraw**) &dd_DDBase, 0) != 0) {
		ReportMessage("Unable to create DirectDraw-Object");
		return 0;
	}
	object = dd_DDBase;
	d3d_LastResult = ((int(__stdcall*)(void*, const GUID*, void**))(
		*(void***) object
	)[0])(object, &IID_IDirectDraw4, (void**) &dd_DD);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
			0x431,
			"dd_DDBase->lpVtbl->QueryInterface(dd_DDBase, &IID_IDirectDraw4, &dd_DD)"
		);
	}
	if (d3d_LastResult == 0) {
		return 1;
	}
	object = dd_DDBase;
	dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
	dd_DDBase = 0;
	return 0;
}

/* Inferred name: display setup passes 0, 0, width - 1, height - 1. */
/* ADDRESS: GOLD 0x0041d190 */
/* ADDRESS: GOLDDE 0x0041d190 */
void dd_SetSoftwareClipRect(int left, int top, int right, int bottom)
{
	*(int*) dd_SoftwareClipRect = left;
	*(int*) ((char*) dd_SoftwareClipRect + 0x4) = top;
	*(int*) ((char*) dd_SoftwareClipRect + 0x8) = right;
	*(int*) ((char*) dd_SoftwareClipRect + 0xc) = bottom;
}

/* ADDRESS: GOLD 0x0041d1c0 */
/* ADDRESS: GOLDDE 0x0041d1c0 */
int __stdcall dd_EnumVideoModesCallback(int surface_desc, int requested_bpp)
{
	if ((*(unsigned char*) (surface_desc + 0x4c) & 0x40) != 0) {
		if (*(int*) (surface_desc + 0x54) == requested_bpp) {
			if (*(int*) (surface_desc + 0xc) == 0x320 && *(int*) (surface_desc + 8) == 0x258) {
				dd_HasMode800x600 = 1;
			}
			if (*(int*) (surface_desc + 0xc) == 0x400 && *(int*) (surface_desc + 8) == 0x300) {
				dd_HasMode1024x768 = 1;
			}
			if (*(int*) (surface_desc + 0xc) == 0x480 && *(int*) (surface_desc + 8) == 0x360) {
				dd_HasMode1152x864 = 1;
			}
		}
	}
	return 1;
}

/* Inferred from the DirectDraw4 enumeration and resolution-flag callback. */
/* ADDRESS: GOLD 0x0041d230 */
/* ADDRESS: GOLDDE 0x0041d230 */
char dd_EnumerateDisplayModes(int mode, int bpp, HWND owner, int dialogOption)
{
	char created_here;
	void* direct_draw;

	direct_draw = dd_DD;
	created_here = 0;
	dd_HasMode800x600 = 0;
	dd_HasMode1024x768 = 0;
	dd_HasMode1152x864 = 0;
	if (direct_draw == 0) {
		dd_SelectDirectDrawDriver(mode, bpp, owner, dialogOption);
		direct_draw = dd_DD;
		created_here = 1;
	}
	if (direct_draw != 0) {
		d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int(__stdcall*)(int, int)))(
			*(void***) direct_draw
		)[8])(direct_draw, 2, 0, bpp, dd_EnumVideoModesCallback);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
				0x4b9,
				"dd_DD->lpVtbl->EnumDisplayModes(dd_DD, DDEDM_STANDARDVGAMODES, NULL, (LPVOID)bpp, "
				"dd_EnumVideoModesCallback)"
			);
		}
		direct_draw = dd_DD;
		if (direct_draw != 0 && created_here) {
			dd_ComResult = ((int(__stdcall*)(void*))(*(void***) direct_draw)[2])(direct_draw);
			dd_DD = 0;
		}
		return 1;
	}
	return 0;
}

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
	dd_DisplayMode = mode;
	dd_LockedPixels = 0;
	dd_SoftwareInitFlag = 0;
	dd_SoftwareBuffer = 0;
	dd_BackbufferBottomRow = 0;
	D3_SCREEN_WIDTH = width;
	D3_SCREEN_HEIGHT = height;
	dd_RedShift = dd_GreenShift = dd_BlueShift = 0;
	DialogArgument1 = bits_per_pixel;
	dd_Window = (HWND) window;
	rounded_bits = bits_per_pixel;
	while (rounded_bits & 7) {
		rounded_bits++;
	}
	dd_BackBufferCleared = 0;
	dd_BackBufferPresented = 0;
	dd_BytesPerPixel = rounded_bits / 8;
	dd_SoftwarePitchBytes = dd_BytesPerPixel * width;
	dd_SoftwareBufferSize = dd_SoftwarePitchBytes * height;
	dd_CpuHasMmx = dd_HasMmx();
	dd_HasMode800x600 = 0;
	dd_HasMode1024x768 = 0;
	dd_HasMode1152x864 = 0;
	if (dd_CpuHasMmx == 0) {
		return 0;
	}
	dd_BuildGlyphIndexTable(dd_GlyphIndexTable);
	dd_WaitForVsync = 0;
	if (dd_DisplayMode == 4 || dd_DisplayMode == 2) {
		dd_SoftwareBuffer = m_alloc(dd_SoftwareBufferSize, "dd:membuff");
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dd_SoftwareBuffer);
			int fill_len_ = (int) (dd_SoftwareBufferSize);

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
			mov edi, dd_SoftwareBuffer   ; edi = destination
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
	switch (dd_DisplayMode) {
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
		desc.size = sizeof(desc);
		desc.flags = 0x21;
		desc.caps = 0x2218;
		if (triple_buffer) {
			desc.back_buffer_count = 2;
			d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &dd_FrontBuffer, 0);
			if (d3d_LastResult != 0) {
				desc.back_buffer_count = 1;
				d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &dd_FrontBuffer, 0);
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
			d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &dd_FrontBuffer, 0);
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
		dd_SetSurfaceStringTag(dd_FrontBuffer, "dd_FrontBuffer", 0);
		caps.caps = 4;
		d3d_LastResult =
			DD_METHOD(DD_GET_ATTACHED_SURFACE, dd_FrontBuffer, 0x30)(dd_FrontBuffer, &caps, &dd_BackBuffer);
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
		dd_SetSurfaceStringTag(dd_BackBuffer, "dd_BackBuffer", 0);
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
		d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &dd_FrontBuffer, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(DD_SOURCE, 0x550, "dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, &dd_FrontBuffer, NULL)");
			if (d3d_LastResult != 0) {
				dd_ReleaseDisplayResources();
				return 0;
			}
		}
		dd_SetSurfaceStringTag(dd_FrontBuffer, "dd_FrontBuffer", 0);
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
		d3d_LastResult = DD_METHOD(DD_SET_CLIPPER, dd_FrontBuffer, 0x70)(dd_FrontBuffer, dd_WindowClipper);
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
		d3d_LastResult = DD_METHOD(DD_CREATE_SURFACE, dd_DD, 0x18)(dd_DD, &desc, &dd_BackBuffer, 0);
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
		dd_SetSurfaceStringTag(dd_BackBuffer, "dd_BackBuffer", 0);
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
		dd_DibSection = CreateDIBSection(dc, &bitmap, 0, &dd_SoftwareBuffer, 0, 0);
		if (dd_DibSection == 0) {
			return 0;
		}
		ReleaseDC(dd_Window, dc);
		{
			int fill_size = bits_per_pixel / 8 * width * height;

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dd_SoftwareBuffer);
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
				mov edi, dd_SoftwareBuffer   ; edi = destination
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
			dd_BackbufferBottomRow = (char*) dd_SoftwareBuffer + (height - 1) * dd_SoftwarePitchBytes;
		}
		else {
			dd_BackbufferBottomRow = 0;
		}
		switch (bits_per_pixel) {
		case 24:
		case 32:
			dd_RedShift = 16;
			dd_GreenShift = 8;
			dd_BlueShift = 0;
			dd_RedLoss = 8;
			dd_GreenLoss = 8;
			dd_BlueLoss = 8;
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
			dd_RedLoss = 3;
			dd_GreenLoss = 3;
			dd_BlueLoss = 3;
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
	if (bits_per_pixel > 8 && dd_DisplayMode != 0) {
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
		d3d_LastResult = DD_METHOD(DD_GET_PIXEL_FORMAT, dd_FrontBuffer, 0x54)(dd_BackBuffer, &format);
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
		dd_RedLoss = 8 - red_bits;
		dd_GreenLoss = 8 - green_bits;
		dd_BlueLoss = 8 - blue_bits;
	}
	dd_SurfacePitch = 0;
	dd_SurfacePitchPixels = 0;
	dd_PixelFormatCode = (8 - dd_RedLoss) * 100 + (8 - dd_GreenLoss) * 10 + (8 - dd_BlueLoss);
	mask = (((1 << (7 - dd_BlueLoss)) - 1) << dd_BlueShift) + (((1 << (7 - dd_GreenLoss)) - 1) << dd_GreenShift) +
		   (((1 << (7 - dd_RedLoss)) - 1) << dd_RedShift);
	dd_HalfMaskPair = (mask << 16) | mask;
	dd_HalfMaskHigh = mask | 0xffff0000;
	d3_ClearSoftwareViewport(0, 0, 0, 0);
	dd_SetSoftwareClipRect(0, 0, width - 1, height - 1);
	return 1;
}

/* ADDRESS: GOLD 0x0041ddb0 */
/* ADDRESS: GOLDDE 0x0041ddb0 */
void* dd_LockPrimarySurface(void* surface)
{
	unsigned int surface_desc[31];
	unsigned int pixel_depth;
	unsigned int pitch_bytes;
	unsigned long pitch_units;
	int lock_result;

	surface_desc[0] = 124;
	do {
		lock_result = ((int(__stdcall*)(void*, void*, void*, unsigned int, void*))(
			*(void***) surface
		)[25])(surface, 0, surface_desc, 1, 0);
		if (lock_result == 0) {
			goto locked;
		}
	} while (lock_result == (int) 0x887601c2 && ((int(__stdcall*)(void*))(*(void***) surface)[27])(surface) == 0);
	return 0;
locked:
	pixel_depth = surface_desc[21];
	pitch_bytes = surface_desc[4];
	dd_SurfaceBitDepth = pixel_depth;
	dd_SurfacePitchBytes = pitch_bytes;
	dd_SurfacePitch = pitch_bytes;
	pitch_units = pitch_bytes / dd_BytesPerPixel;
	pixel_depth = pixel_depth >> 3;
	dd_ActiveBytesPerPixel = pixel_depth;
	dd_SurfacePitchPixels = pitch_units;
	return (void*) surface_desc[9];
}

/* ADDRESS: GOLD 0x0041de30 */
/* ADDRESS: GOLDDE 0x0041de30 */
void* d3_LockSurface(void* surface, unsigned int flags)
{
	unsigned int desc[0x7c / 4];
	unsigned int bits;
	unsigned int pitch;
	int hr;

	desc[0] = 0x7c;
	flags |= 0x801;
	do {
		hr = ((SurfLock) (*(void***) surface)[0x64 / 4])(surface, 0, desc, flags, 0);
		if (hr == 0) {
			goto locked;
		}
	} while (hr == (int) 0x887601c2 && ((SurfRestore) (*(void***) surface)[0x6c / 4])(surface) == 0);
	return 0;

locked:
	bits = desc[0x54 / 4];
	pitch = desc[0x10 / 4];
	dd_SurfaceBitDepth = bits;
	dd_SurfacePitchBytes = pitch;
	dd_SurfacePitch = pitch;
	dd_ActiveBytesPerPixel = bits >> 3;
	dd_SurfacePitchPixels = pitch / dd_BytesPerPixel;
	return (void*) desc[0x24 / 4];
}

/* Inferred name: select software storage or lock the DirectDraw surface. */
/* ADDRESS: GOLD 0x0041dec0 */
/* ADDRESS: GOLDDE 0x0041dec0 */
char dd_LockDrawingBuffer(void)
{
	void* buffer;

	switch (dd_DisplayMode) {
	case 2:
	case 4:
		dd_LockedPixels = dd_SoftwareBuffer;
		dd_SurfacePitch = dd_SoftwarePitchBytes;
		dd_SurfacePitchPixels = D3_SCREEN_WIDTH;
		return 1;
	case 0:
		buffer = dd_BackbufferBottomRow;
		if (buffer == 0) {
			dd_LockedPixels = dd_SoftwareBuffer;
			dd_SurfacePitch = dd_SoftwarePitchBytes;
			dd_SurfacePitchPixels = D3_SCREEN_WIDTH;
		}
		else {
			dd_LockedPixels = buffer;
			dd_SurfacePitch = -dd_SoftwarePitchBytes;
			dd_SurfacePitchPixels = -D3_SCREEN_WIDTH;
		}
		return 1;
	case 1:
	case 3:
		buffer = dd_LockPrimarySurface(dd_BackBuffer);
		dd_LockedPixels = buffer;
		return buffer != 0;
	default:
		return 0;
	}
}

/* Inferred name: DirectDraw path uses the helper that adds flags 0x801. */
/* ADDRESS: GOLD 0x0041df80 */
/* ADDRESS: GOLDDE 0x0041df80 */
char dd_LockDrawingBufferWithWait(void)
{
	void* buffer;

	switch (dd_DisplayMode) {
	case 2:
	case 4:
		dd_LockedPixels = dd_SoftwareBuffer;
		dd_SurfacePitch = dd_SoftwarePitchBytes;
		dd_SurfacePitchPixels = D3_SCREEN_WIDTH;
		return 1;
	case 0:
		buffer = dd_BackbufferBottomRow;
		if (buffer == 0) {
			dd_LockedPixels = dd_SoftwareBuffer;
			dd_SurfacePitch = dd_SoftwarePitchBytes;
			dd_SurfacePitchPixels = D3_SCREEN_WIDTH;
		}
		else {
			dd_LockedPixels = buffer;
			dd_SurfacePitch = -dd_SoftwarePitchBytes;
			dd_SurfacePitchPixels = -D3_SCREEN_WIDTH;
		}
		return 1;
	case 1:
	case 3:
		buffer = d3_LockSurface(dd_BackBuffer, 0);
		dd_LockedPixels = buffer;
		return buffer != 0;
	default:
		return 0;
	}
}

/* Inferred name: releases the active drawing buffer for valid display modes. */
/* ADDRESS: GOLD 0x0041e050 */
/* ADDRESS: GOLDDE 0x0041e050 */
void dd_UnlockDrawingBuffer(void)
{
	void* surface;

	if (dd_LockedPixels != 0) {
		switch (*(unsigned int*) &dd_DisplayMode) {
		case 1:
		case 3:
			surface = dd_BackBuffer;
			((int(__stdcall*)(void*, void*))(*(void***) surface)[32])(surface, 0);
		case 0:
		case 2:
		case 4:
			dd_LockedPixels = 0;
		}
	}
}

/* Inferred name: color-fill Blt, restoring and retrying a lost surface. */
/* ADDRESS: GOLD 0x0041e0a0 */
/* ADDRESS: GOLDDE 0x0041e0a0 */
char dd_FillSurfaceRect(void* surface, void* rect, unsigned int color)
{
	unsigned int effects[25];
	int result;

	effects[0] = 100;
	effects[20] = color;
	do {
		result = ((int(__stdcall*)(void*, void*, void*, void*, unsigned int, void*))(
			*(void***) surface
		)[5])(surface, rect, 0, 0, 0x1000400, effects);
		if (result == 0) {
			return 1;
		}
		if (result != (int) 0x887601c2) {
			break;
		}
		((int(__stdcall*)(void*))(*(void***) surface)[27])(surface);
	} while (1);
	return 0;
}

/* ADDRESS: GOLD 0x0041e100 */
/* ADDRESS: GOLDDE 0x0041e100 */
void d3_ClearSoftwareViewport(void* clip, unsigned int red, unsigned int green, unsigned int blue)
{
	RECT* rect;
	char* line;
	int width;
	int y;

	rect = (RECT*) clip;
	if (dd_BackBufferCleared) {
		return;
	}
	switch (dd_DisplayMode) {
	case 2:
	case 4:
		if (dd_SoftwareBuffer == 0) {
			return;
		}
		if (rect == 0) {
#ifdef NOASM
			{
				char* fill_dst_ = (char*) dd_SoftwareBuffer;
				int fill_len_ = dd_SoftwareBufferSize;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			/* clang-format off */
	__asm {
		mov edi, dd_SoftwareBuffer ; edi = destination
		mov ebx, dd_SoftwareBufferSize ; ebx = byte count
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
		else {
			line = (char*) dd_SoftwareBuffer + rect->left * dd_BytesPerPixel + rect->top * dd_SoftwarePitchBytes;
			width = (rect->right - rect->left) * dd_BytesPerPixel;
			for (y = rect->top; y < rect->bottom; y++) {
#ifdef NOASM
				{
					char* fill_dst_ = (char*) line;
					int fill_len_ = width;

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary,
				 * then dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the
				 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
	__asm {
		mov edi, line ; edi = destination
		mov ebx, width ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L3         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L3:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
				line += dd_SoftwarePitchBytes;
			}
		}
		break;
	case 0:
		if (dd_SoftwareBuffer == 0) {
			return;
		}
		if (rect == 0) {
#ifdef NOASM
			{
				char* fill_dst_ = (char*) dd_SoftwareBuffer;
				int fill_len_ = dd_SoftwareBufferSize;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			/* clang-format off */
	__asm {
		mov edi, dd_SoftwareBuffer ; edi = destination
		mov ebx, dd_SoftwareBufferSize ; ebx = byte count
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
		else if (dd_BackbufferBottomRow == 0) {
			line = (char*) dd_SoftwareBuffer + rect->left * dd_BytesPerPixel + rect->top * dd_SoftwarePitchBytes;
			width = (rect->right - rect->left) * dd_BytesPerPixel;
			for (y = rect->top; y < rect->bottom; y++) {
#ifdef NOASM
				{
					char* fill_dst_ = (char*) line;
					int fill_len_ = width;

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary,
				 * then dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the
				 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
	__asm {
		mov edi, line ; edi = destination
		mov ebx, width ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L4         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L4:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
				line += dd_SoftwarePitchBytes;
			}
		}
		else {
			line = (char*) dd_BackbufferBottomRow + rect->left * dd_BytesPerPixel - rect->top * dd_SoftwarePitchBytes;
			width = (rect->right - rect->left) * dd_BytesPerPixel;
			for (y = rect->top; y < rect->bottom; y++) {
#ifdef NOASM
				{
					char* fill_dst_ = (char*) line;
					int fill_len_ = width;

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary,
				 * then dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the
				 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
	__asm {
		mov edi, line ; edi = destination
		mov ebx, width ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L5         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L5:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
				line -= dd_SoftwarePitchBytes;
			}
		}
		break;
	case 1:
	case 3:
		if (dd_BackBuffer == 0) {
			return;
		}
		dd_FillSurfaceRect(dd_BackBuffer, rect, d2_PackColorForPixelFormat(red, green, blue));
		break;
	}
	dd_BackBufferCleared = 1;
}

/* Inferred name: presents software, windowed DirectDraw or flipping buffers. */
/* ADDRESS: GOLD 0x0041e390 */
/* ADDRESS: GOLDDE 0x0041e390 */
void dd_PresentDrawingBuffer(void)
{
	void* buffer;
	POINT origin;
	RECT destination;
	RECT source;
	void* primary;
	int result;
	int mode;
	int flags;
	HDC dc;
	HDC memoryDC;
	HGDIOBJ previousBitmap;

	flags = 1;
	if (dd_WaitForVsync == 0) {
		flags = 9;
	}
	mode = dd_DisplayMode;
	dd_BackBufferCleared = 0;
	dd_BackBufferPresented = 0;
	switch (mode) {
	case 4:
		buffer = (void*) dd_LockPrimarySurface(dd_BackBuffer);
		if (buffer == 0) {
			return;
		}
		{
#ifdef NOASM
			{
				char* copy_dst_ = (char*) buffer;
				const char* copy_src_ = (const char*) dd_SoftwareBuffer;
				int copy_len_ = dd_SoftwareBufferSize;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, buffer                ; edi = destination
				mov esi, dd_SoftwareBuffer     ; esi = source
				mov ebx, dd_SoftwareBufferSize ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		d3_UnlockSurface(dd_BackBuffer);
		do {
			primary = dd_FrontBuffer;
			result = ((DD_PRESENT_FLIP) (*(void***) primary)[11])(primary, 0, flags);
			if (result == 0) {
				return;
			}
			if (result != (int) 0x887601c2) {
				return;
			}
		} while (dd_RestoreAllSurfacesIfActive());
		return;
	case 2:
		buffer = (void*) dd_LockPrimarySurface(dd_BackBuffer);
		if (buffer) {
			{
#ifdef NOASM
				{
					char* copy_dst_ = (char*) buffer;
					const char* copy_src_ = (const char*) dd_SoftwareBuffer;
					int copy_len_ = dd_SoftwareBufferSize;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because
				 * the original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, buffer                ; edi = destination
					mov esi, dd_SoftwareBuffer     ; esi = source
					mov ebx, dd_SoftwareBufferSize ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L2         ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				L2:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
			}
			d3_UnlockSurface(dd_BackBuffer);
			GetClientRect(*(HWND*) ((int) &dd_Window), &destination);
			flags = 0;
			origin.x = origin.y = flags;
			ClientToScreen(*(HWND*) ((int) &dd_Window), &origin);
			OffsetRect(&destination, origin.x, origin.y);
			do {
				primary = dd_FrontBuffer;
				result = ((DD_PRESENT_BLT) (*(
					void***
				) primary)[5])(primary, &destination, dd_BackBuffer, (void*) flags, 0x1000000, (void*) flags);
				if (result == 0) {
					return;
				}
				if (result != (int) 0x887601c2) {
					return;
				}
			} while (dd_RestoreAllSurfacesIfActive());
			return;
		}
	case 3:
		do {
			primary = dd_FrontBuffer;
			result = ((DD_PRESENT_FLIP) (*(void***) primary)[11])(primary, 0, flags);
			if (result == 0) {
				dd_FlipParity = (dd_FlipParity == 0);
				return;
			}
			if (result != (int) 0x887601c2) {
				return;
			}
		} while (dd_RestoreAllSurfacesIfActive());
		return;
	case 1:
		GetClientRect(*(HWND*) ((int) &dd_Window), &destination);
		flags = 0;
		origin.x = origin.y = flags;
		ClientToScreen(*(HWND*) ((int) &dd_Window), &origin);
		OffsetRect(&destination, origin.x, origin.y);
		source.bottom = D3_SCREEN_HEIGHT;
		source.right = D3_SCREEN_WIDTH;
		primary = dd_FrontBuffer;
		source.left = source.top = flags;
		((DD_PRESENT_BLT) (*(void***)
							   primary)[5])(primary, &destination, dd_BackBuffer, &source, 0x1000200, (void*) flags);
		return;
	case 0:
		dc = GetDC(*(HWND*) ((int) &dd_Window));
		memoryDC = CreateCompatibleDC(dc);
		previousBitmap = SelectObject(memoryDC, *(HGDIOBJ*) ((int) &dd_DibSection));
		BitBlt(dc, 0, 0, D3_SCREEN_WIDTH, D3_SCREEN_HEIGHT, memoryDC, 0, 0, 0xcc0020);
		ReleaseDC(*(HWND*) ((int) &dd_Window), dc);
		SelectObject(memoryDC, previousBitmap);
		DeleteDC(memoryDC);
		return;
	}
}

/* ADDRESS: GOLD 0x0041e670 */
/* ADDRESS: GOLDDE 0x0041e670 */
unsigned int d2_PackColorForPixelFormat(unsigned int r, unsigned int g, unsigned int b)
{
	return (((r & 0xff) >> dd_RedLoss) << dd_RedShift) | (((g & 0xff) >> dd_GreenLoss) << dd_GreenShift) |
		   (((b & 0xff) >> dd_BlueLoss) << dd_BlueShift);
}

/* ADDRESS: GOLD 0x0041e6d0 */
/* ADDRESS: GOLDDE 0x0041e6d0 */
void gfx_UnpackPixelRgb(int wert, unsigned char* ziel_0, unsigned char* ziel_1, unsigned char* ziel_2)
{
	unsigned int logisch;
	unsigned char n;
	unsigned char out;

	logisch = wert;
	n = dd_RedShift;
	out = (logisch >> n);
	n = dd_RedLoss;
	*ziel_0 = (out << n);
	n = dd_GreenShift;
	out = (logisch >> n);
	n = dd_GreenLoss;
	*ziel_1 = (out << n);
	n = dd_BlueShift;
	out = (logisch >> n);
	n = dd_BlueLoss;
	*ziel_2 = (out << n);
}

/* ADDRESS: GOLD 0x0041e720 */
/* dd_ReleaseSurface: if(arg) *(void**)0x146356c = arg->vtable[2](arg). */
/* ADDRESS: GOLDDE 0x0041e720 */
void dd_ReleaseSurface(void* a)
{
	if (a != 0) {
		*(void**) &dd_ComResult = ((void*(__stdcall*) (void*) )(*(void***) a)[2])(a);
	}
}

/* ADDRESS: GOLD 0x0041e740 */
/* ADDRESS: GOLDDE 0x0041e740 */
int d3_UnlockSurface(void* surface)
{
	int result;

	result = (int) surface;
	if (surface != 0) {
		result = ((int(__stdcall*)(void*, int))(*(int**) surface)[32])(surface, 0);
	}
	return result;
}

/* Inferred name: native axis-aligned paths omit the final pixel. */
/* ADDRESS: GOLD 0x0041e760 */
/* ADDRESS: GOLDDE 0x0041e760 */
void dd_DrawLine16(int x, int y, int endX, int endY, int color)
{
	int dx, dy, stepX, stepY, incDiag, increment, error;
	int idx, stride;
	unsigned short* base;

	if (y == endY) {
		stride = dd_SurfacePitchPixels;
		if (endX < x) {
			idx = stride * y + endX;
			dy = x - endX;
		}
		else {
			idx = stride * y + x;
			dy = endX - x;
		}
		if (dy > 0) {
			error = idx;
			do {
				base = (unsigned short*) dd_LockedPixels;
				base[error++] = color;
				--dy;

			} while (dy != 0);
		}
		return;
	}
	if (x == endX) {
		stride = dd_SurfacePitchPixels;
		if (endY < y) {
			idx = stride * endY + x;
			dy = y - endY;
		}
		else {
			idx = stride * y + x;
			dy = endY - y;
		}
		if (dy > 0) {
			do {
				base = (unsigned short*) dd_LockedPixels;
				*(unsigned short*) ((int) base + idx * 2) = color;
				stride = dd_SurfacePitchPixels;
				idx += stride;
				--dy;
			} while (dy != 0);
		}
		return;
	}
	if (x < endX) {
		stepX = 1;
		dx = endX - x;
	}
	else {
		stepX = -1;
		dx = x - endX;
	}
	if (y < endY) {
		stepY = 1;
		dy = endY - y;
	}
	else {
		stepY = -1;
		dy = y - endY;
	}
	stride = dd_SurfacePitchPixels;
	base = (unsigned short*) dd_LockedPixels;
	stride = dd_SurfacePitchPixels;
	*(unsigned short*) ((char*) base + (stride * y + x) * 2) = color;
	if (dx > dy) {
		incDiag = (dy - dx) * 2;
		increment = dy * 2;
		error = increment - dx;
		do {
			x += stepX;
			if (error >= 0) {
				y += stepY;
				error += incDiag;
			}
			else {
				error += increment;
			}
			stride = dd_SurfacePitchPixels;
			base = (unsigned short*) dd_LockedPixels;
			*(unsigned short*) ((char*) base + (stride * y + x) * 2) = color;
			if (x == endX) {
				break;
			}
		} while (1);
	}
	else {
		incDiag = (dx - dy) * 2;
		increment = dx * 2;
		error = increment - dy;
		do {
			y += stepY;
			if (error >= 0) {
				x += stepX;
				error += incDiag;
			}
			else {
				error += increment;
			}
			stride = dd_SurfacePitchPixels;
			base = (unsigned short*) dd_LockedPixels;
			*(unsigned short*) ((char*) base + (stride * y + x) * 2) = color;
			if (y == endY) {
				break;
			}
		} while (1);
	}
}

/* ADDRESS: GOLD 0x0041e8f0 */
/* ADDRESS: GOLDDE 0x0041e8f0 */
void dd_DrawLine(int a, int b, int c, int d, int e)
{
	if (dd_LockDrawingBuffer()) {
		dd_DrawLine16(a, b, c, d, e);
		dd_UnlockDrawingBuffer();
	}
}

/* Inferred name: extracts channel loss and shift from three pixel masks. */
/* ADDRESS: GOLD 0x0041e920 */
/* ADDRESS: GOLDDE 0x0041e920 */
void dd_GetPixelMaskShifts(
	unsigned int red,
	unsigned int green,
	unsigned int blue,
	unsigned char* redLoss,
	unsigned char* redShift,
	unsigned char* greenLoss,
	unsigned char* greenShift,
	unsigned char* blueLoss,
	unsigned char* blueShift
)
{
	unsigned char shiftR;
	unsigned char shiftG;
	unsigned char shiftB;
	unsigned char bitsR;
	unsigned char bitsG;
	unsigned char bitsB;
	int i;

	shiftR = shiftG = shiftB = 0;
	for (i = 32; i != 0; --i) {
		if ((red & 1) == 0) {
			red >>= 1;
			++shiftR;
		}
		if ((green & 1) == 0) {
			green >>= 1;
			++shiftG;
		}
		if ((blue & 1) == 0) {
			blue >>= 1;
			++shiftB;
		}
	}
	bitsR = bitsG = bitsB = 0;
	for (i = 32; i != 0; --i) {
		if ((red & 1) == 1) {
			red >>= 1;
			++bitsR;
		}
		if ((green & 1) == 1) {
			green >>= 1;
			++bitsG;
		}
		if ((blue & 1) == 1) {
			blue >>= 1;
			++bitsB;
		}
	}
	*redLoss = 8 - bitsR;
	*greenLoss = 8 - bitsG;
	*blueLoss = 8 - bitsB;
	*redShift = shiftR;
	*greenShift = shiftG;
	*blueShift = shiftB;
}

/* Inferred name: builds three contiguous 256-entry pixel channel tables. */
/* ADDRESS: GOLD 0x0041ea20 */
/* ADDRESS: GOLDDE 0x0041ea20 */
void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table)
{
	unsigned int shiftG;
	unsigned int lossB;
	unsigned int shiftB;
	unsigned int i;

	dd_GetPixelMaskShifts(
		red,
		green,
		blue,
		(unsigned char*) &blue,
		(unsigned char*) &green,
		(unsigned char*) &red,
		(unsigned char*) &shiftG,
		(unsigned char*) &lossB,
		(unsigned char*) &shiftB
	);
	for (i = 0; i < 256; ++i) {
		table[i] = (i >> (unsigned char) blue) << (unsigned char) green;
		table[i + 256] = (i >> (unsigned char) red) << (unsigned char) shiftG;
		table[i + 512] = (i >> (unsigned char) lossB) << (unsigned char) shiftB;
	}
}

/* Inferred name: stores a NUL-terminated private-data string under a GUID. */
/* ADDRESS: GOLD 0x0041eb00 */
/* ADDRESS: GOLDDE 0x0041eb00 */
char dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag)
{
	GUID key;

	key.Data1 = 0xf0eb1210;
	key.Data2 = 0xaa9c;
	key.Data3 = 0x4919;
	key.Data4[0] = 0x9c;
	key.Data4[1] = 0x15;
	key.Data4[2] = 0x65;
	key.Data4[3] = 0x99;
	key.Data4[4] = 4;
	key.Data4[5] = 0xd9;
	key.Data4[6] = 0x8f;
	key.Data4[7] = 0x51;
	if (surface == 0) {
		return 0;
	}
	key.Data4[7] += tag;
	d3d_LastResult = ((int(__stdcall*)(void*, GUID*, void*, unsigned int, unsigned int))(
		*(void***) surface
	)[40])(surface, &key, text, strlen(text) + 1, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\dd_vesa\\Dd_vesa.c",
			0xa31,
			"surf->lpVtbl->SetPrivateData(surf, &userdata, (void *)data, strlen(data) + 1, 0)"
		);
	}
	return d3d_LastResult == 0;
}

/* Inferred: nearest-neighbor scaling of an 8-bit surface. */
/* ADDRESS: GOLD 0x0041ebc0 */
/* ADDRESS: GOLDDE 0x0041ebc0 */
void d3_ScaleSurface8(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned char* output;
	unsigned char* input;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned char*) (destination[9] + destination[4] * row);
		input = (unsigned char*) (source[9] + source[4] * (source[2] * row / destination[2]));
		for (column = 0; column < destination[3]; column++) {
			output[column] = input[source[3] * column / destination[3]];
		}
	}
}

/* ADDRESS: GOLD 0x0041ec50 */
/* ADDRESS: GOLDDE 0x0041ec50 */
void d3_DownsampleSurface16(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rshift;
	unsigned int gshift;
	unsigned int bshift;
	unsigned int row;
	unsigned int column;
	unsigned int first_row;
	unsigned int end_row;
	unsigned int first_column;
	unsigned int end_column;
	unsigned int y;
	unsigned int x;
	unsigned int cols;
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	unsigned int samples;
	unsigned short* input;
	unsigned short* output;
	rshift = 0;
	mask = source[0x16];
	while (!(mask & 1)) {
		rshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	gshift = 0;
	mask = source[0x17];
	while (!(mask & 1)) {
		gshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	bshift = 0;
	mask = source[0x18];
	while (!(mask & 1)) {
		bshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	end_row = 0;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned short*) (destination[9] + destination[4] * row);
		first_row = end_row;
		end_row = source[2] * (row + 1) / destination[2];
		end_column = 0;
		for (column = 0; column < destination[3]; column++) {
			first_column = end_column;
			end_column = source[3] * (column + 1) / destination[3];
			red = 0;
			green = 0;
			blue = 0;
			cols = end_column - first_column;
			samples = 0;
			for (y = 0; y < end_row - first_row; y++) {
				input = (unsigned short*) (source[9] + source[4] * (first_row + y));
				for (x = 0; x < cols; x++) {
					red += (input[first_column + x] & source[0x16]) >> rshift;
					green += (input[first_column + x] & source[0x17]) >> gshift;
					blue += (input[first_column + x] & source[0x18]) >> bshift;
					samples++;
				}
			}
			output[column] = (unsigned short) (((blue / samples) << bshift) | ((green / samples) << gshift) |
											   ((red / samples) << rshift));
		}
	}
}

/* Inferred: box-filter downsampling of 24-bit surface channels. */
/* ADDRESS: GOLD 0x0041ee70 */
/* ADDRESS: GOLDDE 0x0041ee70 */
void d3_DownsampleSurface24(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned int first_row;
	unsigned int end_row;
	unsigned int first_column;
	unsigned int end_column;
	unsigned int y;
	unsigned int x;
	unsigned int cols;
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	unsigned int samples;
	unsigned char* input;
	unsigned char* output;
	end_row = 0;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned char*) (destination[9] + destination[4] * row);
		first_row = end_row;
		end_row = source[2] * (row + 1) / destination[2];
		end_column = 0;
		for (column = 0; column < destination[3]; column++) {
			first_column = end_column;
			end_column = source[3] * (column + 1) / destination[3];
			red = 0;
			green = 0;
			blue = 0;
			samples = 0;
			cols = end_column - first_column;
			for (y = 0; y < end_row - first_row; y++) {
				input = (unsigned char*) (source[9] + source[4] * (first_row + y));
				for (x = 0; x < cols; x++) {
					red += input[3 * (first_column + x)];
					green += input[3 * (first_column + x) + 1];
					blue += input[3 * (first_column + x) + 2];
					samples++;
				}
			}
			output[3 * column] = (unsigned char) (red / samples);
			output[3 * column + 1] = (unsigned char) (green / samples);
			output[3 * column + 2] = (unsigned char) (blue / samples);
		}
	}
}

/* Inferred: box-filter downsampling of masked 32-bit pixels. */
/* ADDRESS: GOLD 0x0041f000 */
/* ADDRESS: GOLDDE 0x0041f000 */
void d3_DownsampleSurface32(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rshift;
	unsigned int gshift;
	unsigned int bshift;
	unsigned int row;
	unsigned int column;
	unsigned int first_row;
	unsigned int end_row;
	unsigned int first_column;
	unsigned int end_column;
	unsigned int y;
	unsigned int x;
	unsigned int cols;
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	unsigned int samples;
	unsigned int* input;
	unsigned int* output;
	rshift = 0;
	mask = source[0x16];
	while (!(mask & 1)) {
		rshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	gshift = 0;
	mask = source[0x17];
	while (!(mask & 1)) {
		gshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	bshift = 0;
	mask = source[0x18];
	while (!(mask & 1)) {
		bshift++;
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	end_row = 0;
	for (row = 0; row < destination[2]; row++) {
		output = (unsigned int*) (destination[9] + destination[4] * row);
		first_row = end_row;
		end_row = source[2] * (row + 1) / destination[2];
		end_column = 0;
		for (column = 0; column < destination[3]; column++) {
			first_column = end_column;
			end_column = source[3] * (column + 1) / destination[3];
			red = 0;
			green = 0;
			blue = 0;
			cols = end_column - first_column;
			samples = 0;
			for (y = 0; y < end_row - first_row; y++) {
				input = (unsigned int*) (source[9] + source[4] * (first_row + y));
				for (x = 0; x < cols; x++) {
					red += (input[first_column + x] & source[0x16]) >> rshift;
					green += (input[first_column + x] & source[0x17]) >> gshift;
					blue += (input[first_column + x] & source[0x18]) >> bshift;
					samples++;
				}
			}
			output[column] = ((blue / samples << bshift) | (green / samples << gshift) | (red / samples << rshift));
		}
	}
}

/* Inferred: scatter source bytes to proportionally scaled coordinates. */
/* ADDRESS: GOLD 0x0041f220 */
/* ADDRESS: GOLDDE 0x0041f220 */
void d3_ScatterSurface8(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned char* input;
	unsigned char* output;
	for (row = 0; row < source[2]; row++) {
		input = (unsigned char*) (source[9] + source[4] * row);
		output = (unsigned char*) (destination[9] + destination[4] * (destination[2] * row / source[2]));
		for (column = 0; column < source[3]; column++) {
			output[destination[3] * column / source[3]] = input[column];
		}
	}
}

/* Bilinear enlargement of a surface: every source pixel spreads over its block of destination pixels.
 * next_row is half the pitch in all three formats; only for 16-bit pixels is that one row. */
/* ADDRESS: GOLD 0x0041f2b0 */
/* ADDRESS: GOLDDE 0x0041f2b0 */
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rs, gs, bs;
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned int r[4], g[4], b[4];
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int x;
	unsigned int y;
	unsigned short* input;
	unsigned short* output;

	mask = source[0x16];
	for (rs = 0; !(mask & 1); rs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x17];
	for (gs = 0; !(mask & 1); gs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x18];
	for (bs = 0; !(mask & 1); bs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}

	end_y = 0;
	for (row = 0; row < source[2]; row++) {
		first_y = end_y;
		end_y = destination[2] * (row + 1) / source[2];
		input = (unsigned short*) (source[9] + source[4] * row);
		end_x = 0;
		for (column = 0; column < source[3]; column++) {
			first_x = end_x;
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			height = end_y - first_y;
			next_column = column + 1 < source[3] ? 1 : 0;
			next_row = row + 1 < source[2] ? (int) source[4] >> 1 : 0;
			r[0] = (input[column] & source[0x16]) >> rs;
			g[0] = (input[column] & source[0x17]) >> gs;
			b[0] = (input[column] & source[0x18]) >> bs;
			r[1] = (input[column + next_column] & source[0x16]) >> rs;
			g[1] = (input[column + next_column] & source[0x17]) >> gs;
			b[1] = (input[column + next_column] & source[0x18]) >> bs;
			r[2] = (input[column + next_row] & source[0x16]) >> rs;
			g[2] = (input[column + next_row] & source[0x17]) >> gs;
			b[2] = (input[column + next_row] & source[0x18]) >> bs;
			r[3] = (input[column + next_row + next_column] & source[0x16]) >> rs;
			g[3] = (input[column + next_row + next_column] & source[0x17]) >> gs;
			b[3] = (input[column + next_row + next_column] & source[0x18]) >> bs;
			for (y = 0; y < height; y++) {
				left_r = r[0] + (r[2] - r[0]) * y / height;
				left_g = g[0] + (g[2] - g[0]) * y / height;
				left_b = b[0] + (b[2] - b[0]) * y / height;
				right_r = r[1] + (r[3] - r[1]) * y / height;
				right_g = g[1] + (g[3] - g[1]) * y / height;
				right_b = b[1] + (b[3] - b[1]) * y / height;
				output = (unsigned short*) (destination[9] + destination[4] * (first_y + y));
				for (x = 0; x < width; x++) {
					output[first_x + x] = (unsigned short) (((left_b + (right_b - left_b) * x / width) << bs) |
															((left_g + (right_g - left_g) * x / width) << gs) |
															((left_r + (right_r - left_r) * x / width) << rs));
				}
			}
		}
	}
}

/* Inferred: interpolation of 24-bit surface pixels. */
/* ADDRESS: GOLD 0x0041f800 */
/* ADDRESS: GOLDDE 0x0041f800 */
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned int r[4], g[4], b[4];
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int x;
	unsigned int y;
	unsigned char* input;
	unsigned char* output;

	end_y = 0;
	for (row = 0; row < source[2]; row++) {
		first_y = end_y;
		end_y = destination[2] * (row + 1) / source[2];
		input = (unsigned char*) (source[9] + source[4] * row);
		end_x = 0;
		for (column = 0; column < source[3]; column++) {
			first_x = end_x;
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			height = end_y - first_y;
			next_column = column + 1 < source[3] ? 1 : 0;
			next_row = row + 1 < source[2] ? (int) source[4] >> 1 : 0;
			r[0] = input[3 * column + 0];
			g[0] = input[3 * column + 1];
			b[0] = input[3 * column + 2];
			r[1] = input[3 * (column + next_column) + 0];
			g[1] = input[3 * (column + next_column) + 1];
			b[1] = input[3 * (column + next_column) + 2];
			r[2] = input[next_row + 3 * column + 0];
			g[2] = input[next_row + 3 * column + 1];
			b[2] = input[next_row + 3 * column + 2];
			r[3] = input[next_row + 3 * (column + next_column) + 0];
			g[3] = input[next_row + 3 * (column + next_column) + 1];
			b[3] = input[next_row + 3 * (column + next_column) + 2];
			for (y = 0; y < height; y++) {
				left_r = r[0] + (r[2] - r[0]) * y / height;
				left_g = g[0] + (g[2] - g[0]) * y / height;
				left_b = b[0] + (b[2] - b[0]) * y / height;
				right_r = r[1] + (r[3] - r[1]) * y / height;
				right_g = g[1] + (g[3] - g[1]) * y / height;
				right_b = b[1] + (b[3] - b[1]) * y / height;
				output = (unsigned char*) (destination[9] + destination[4] * (first_y + y));
				for (x = 0; x < width; x++) {
					output[3 * (first_x + x) + 0] = (unsigned char) (left_r + (right_r - left_r) * x / width);
					output[3 * (first_x + x) + 1] = (unsigned char) (left_g + (right_g - left_g) * x / width);
					output[3 * (first_x + x) + 2] = (unsigned char) (left_b + (right_b - left_b) * x / width);
				}
			}
		}
	}
}

/* Inferred: interpolation of masked 32-bit surface pixels. */
/* ADDRESS: GOLD 0x0041fc00 */
/* ADDRESS: GOLDDE 0x0041fc00 */
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rs, gs, bs;
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned int r[4], g[4], b[4];
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int x;
	unsigned int y;
	unsigned int* input;
	unsigned int* output;

	mask = source[0x16];
	for (rs = 0; !(mask & 1); rs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x17];
	for (gs = 0; !(mask & 1); gs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}
	mask = source[0x18];
	for (bs = 0; !(mask & 1); bs++) {
		mask >>= 1;
	}
	while (mask) {
		mask >>= 1;
	}

	end_y = 0;
	for (row = 0; row < source[2]; row++) {
		first_y = end_y;
		end_y = destination[2] * (row + 1) / source[2];
		input = (unsigned int*) (source[9] + source[4] * row);
		end_x = 0;
		for (column = 0; column < source[3]; column++) {
			first_x = end_x;
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			height = end_y - first_y;
			next_column = column + 1 < source[3] ? 1 : 0;
			next_row = row + 1 < source[2] ? (int) source[4] >> 1 : 0;
			r[0] = (input[column] & source[0x16]) >> rs;
			g[0] = (input[column] & source[0x17]) >> gs;
			b[0] = (input[column] & source[0x18]) >> bs;
			r[1] = (input[column + next_column] & source[0x16]) >> rs;
			g[1] = (input[column + next_column] & source[0x17]) >> gs;
			b[1] = (input[column + next_column] & source[0x18]) >> bs;
			r[2] = (input[column + next_row] & source[0x16]) >> rs;
			g[2] = (input[column + next_row] & source[0x17]) >> gs;
			b[2] = (input[column + next_row] & source[0x18]) >> bs;
			r[3] = (input[column + next_row + next_column] & source[0x16]) >> rs;
			g[3] = (input[column + next_row + next_column] & source[0x17]) >> gs;
			b[3] = (input[column + next_row + next_column] & source[0x18]) >> bs;
			for (y = 0; y < height; y++) {
				left_r = r[0] + (r[2] - r[0]) * y / height;
				left_g = g[0] + (g[2] - g[0]) * y / height;
				left_b = b[0] + (b[2] - b[0]) * y / height;
				right_r = r[1] + (r[3] - r[1]) * y / height;
				right_g = g[1] + (g[3] - g[1]) * y / height;
				right_b = b[1] + (b[3] - b[1]) * y / height;
				output = (unsigned int*) (destination[9] + destination[4] * (first_y + y));
				for (x = 0; x < width; x++) {
					output[first_x + x] =
						(((left_b + (right_b - left_b) * x / width) << bs) |
						 ((left_g + (right_g - left_g) * x / width) << gs) |
						 ((left_r + (right_r - left_r) * x / width) << rs));
				}
			}
		}
	}
}

/* Copies or rescales source into destination when both surfaces have the same
 * pixel format: smaller destinations are downsampled, larger ones upsampled
 * and equal sizes copied row by row. Only 8-bit indexed, 16, 24 and 32 bit
 * formats are handled. */
/* ADDRESS: GOLD 0x00420140 */
/* ADDRESS: GOLDDE 0x00420140 */
void d3_ScaleSurface(void* destination_arg, void* source_arg)
{
	unsigned int* destination = (unsigned int*) destination_arg;
	unsigned int* source = (unsigned int*) source_arg;
	unsigned int bpp;
	unsigned int srcWidth;
	unsigned int dstWidth;
	unsigned int indexed;
	unsigned int y;
	char* s;
	char* d;
	int n;

	bpp = source[0x15];
	if (bpp != destination[0x15]) {
		return;
	}
	if (!(source[0x13] & 0x20) && bpp != 16 && bpp != 24 && bpp != 32) {
		return;
	}
	if (destination[3] < source[3]) {
		if (source[0x13] & 0x20) {
			d3_ScaleSurface8(destination, source);
		}
		else if (bpp == 16) {
			d3_DownsampleSurface16(destination, source);
		}
		else if (bpp == 24) {
			d3_DownsampleSurface24(destination, source);
		}
		else if (bpp == 32) {
			d3_DownsampleSurface32(destination, source);
		}
		return;
	}
	if (destination[3] == source[3]) {
		if (source[0x13] & 0x20) {
			n = source[3];
		}
		else if (bpp == 16) {
			n = source[3] * 2;
		}
		else if (bpp == 24) {
			n = source[3] * 3;
		}
		else if (bpp == 32) {
			n = source[3] * 4;
		}
		for (y = 0; y < destination[3]; y++) {
			s = (char*) source[9] + source[4] * y;
			d = (char*) destination[9] + destination[4] * y;
			/* clang-format off */
			__asm {
				mov edi, d
				mov esi, s
				mov ebx, n
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short tail
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			tail:
				add ecx, ebx
				rep movsb
			}
			/* clang-format on */
		}
		return;
	}
	if (source[0x13] & 0x20) {
		d3_ScatterSurface8(destination, source);
	}
	else if (bpp == 16) {
		d3_UpsampleSurface16(destination, source);
	}
	else if (bpp == 24) {
		d3_UpsampleSurface24(destination, source);
	}
	else if (bpp == 32) {
		d3_UpsampleSurface32(destination, source);
	}
}

/* Inferred: expand indexed RGB palette entries to a masked 16-bit surface. */
/* ADDRESS: GOLD 0x004202d0 */
/* ADDRESS: GOLDDE 0x004202d0 */
void d3_ExpandIndexedSurface16(unsigned int* destination, unsigned int* source, unsigned char* palette)
{
	unsigned int mask;
	unsigned int row;
	unsigned int rs;
	unsigned int bs;
	unsigned int gs;
	unsigned int rb;
	unsigned int gb;
	unsigned int bb;
	unsigned int column;
	unsigned char* input;
	unsigned short* output;

	mask = destination[0x16];
	rs = 0;
	while (!(mask & 1)) {
		mask >>= 1;
		rs++;
	}
	rb = 0;
	while (mask) {
		mask >>= 1;
		rb++;
	}
	mask = destination[0x17];
	gs = 0;
	while (!(mask & 1)) {
		mask >>= 1;
		gs++;
	}
	gb = 0;
	while (mask) {
		mask >>= 1;
		gb++;
	}
	mask = destination[0x18];
	bs = 0;
	while (!(mask & 1)) {
		mask >>= 1;
		bs++;
	}
	bb = 0;
	while (mask) {
		mask >>= 1;
		bb++;
	}

	for (row = 0; row < source[2]; row++) {
		input = (unsigned char*) (source[9] + source[4] * row);
		output = (unsigned short*) (destination[9] + destination[4] * row);
		for (column = 0; column < source[3]; column++) {
			output[column] = (unsigned short) ((((unsigned int) palette[input[column] * 4 + 2] >>
												 (unsigned char) (8 - (unsigned char) bb))
												<< bs) |
											   (((unsigned int) palette[input[column] * 4 + 1] >>
												 (unsigned char) (8 - (unsigned char) gb))
												<< gs) |
											   (((unsigned int) palette[input[column] * 4 + 0] >>
												 (unsigned char) (8 - (unsigned char) rb))
												<< rs));
		}
	}
}

/* Inferred: convert packed RGB24 pixels to a masked 16-bit surface. */
/* ADDRESS: GOLD 0x00420450 */
/* ADDRESS: GOLDDE 0x00420450 */
void d3_ConvertSurface24To16(unsigned int* destination, unsigned int* source)
{
	unsigned int mask;
	unsigned int rs, gs, bs;
	unsigned int rb, gb, bb;
	unsigned int row;
	unsigned int column;
	unsigned char* input;
	unsigned short* output;
	unsigned char* color;
	unsigned char shift_r, shift_g, shift_b;

	rs = 0;
	mask = destination[0x16];
	while (!(mask & 1)) {
		mask >>= 1;
		rs++;
	}
	rb = 0;
	while (mask) {
		mask >>= 1;
		rb++;
	}
	gs = 0;
	mask = destination[0x17];
	while (!(mask & 1)) {
		mask >>= 1;
		gs++;
	}
	gb = 0;
	while (mask) {
		mask >>= 1;
		gb++;
	}
	bs = 0;
	mask = destination[0x18];
	while (!(mask & 1)) {
		mask >>= 1;
		bs++;
	}
	bb = 0;
	while (mask) {
		mask >>= 1;
		bb++;
	}

	for (row = 0; row < source[2]; row++) {
		input = (unsigned char*) (source[9] + source[4] * row);
		output = (unsigned short*) (destination[9] + destination[4] * row);
		for (column = 0; column < source[3]; column++) {
			color = input + 3 * column;
			shift_r = (unsigned char) (8 - rb);
			shift_g = (unsigned char) (8 - gb);
			shift_b = (unsigned char) (8 - bb);
			output[column] = (unsigned short) (((unsigned int) color[1] >> shift_g << gs) |
											   ((unsigned int) color[2] >> shift_b << bs) |
											   ((unsigned int) color[0] >> shift_r << rs));
		}
	}
}

/* Copies source rows into destination when both surfaces have the same size,
 * converting 8-bit indexed or 24-bit source pixels to 16-bit when the formats
 * differ. Other format pairs are left unchanged. */
/* ADDRESS: GOLD 0x004205c0 */
/* ADDRESS: GOLDDE 0x004205c0 */
void d3_ConvertSurfaceFormat(void* destination_arg, void* dstPalette, void* source_arg, void* srcPalette_arg)
{
	unsigned int* destination = (unsigned int*) destination_arg;
	unsigned int* source = (unsigned int*) source_arg;
	unsigned char* srcPalette = (unsigned char*) srcPalette_arg;
	unsigned int width;
	unsigned int srcBpp;
	unsigned int dstBpp;

	unsigned int y;
	char* d;
	char* s;
	int n;

	width = source[3];
	if (width != destination[3]) {
		return;
	}
	if (source[2] != destination[2]) {
		return;
	}
	srcBpp = source[0x15];
	dstBpp = destination[0x15];
	if (srcBpp != dstBpp) {

		if (!(source[0x13] & 0x20) || !(((unsigned char*) destination)[0x4c] & 0x20)) {
			if ((source[0x13] & 0x20) && dstBpp == 16) {
				d3_ExpandIndexedSurface16(destination, source, srcPalette);
				return;
			}
			if (srcBpp == 24 && dstBpp == 16) {
				d3_ConvertSurface24To16(destination, source);
			}
			return;
		}
	}
	if (((unsigned char*) source)[0x4c] & 0x20) {
		n = width;
	}
	else if (srcBpp == 16) {
		n = width * 2;
	}
	else if (srcBpp == 24) {
		n = width * 3;
	}
	else if (srcBpp == 32) {
		n = width * 4;
	}
	else {
		return;
	}
	for (y = 0; y < source[2]; y++) {
		s = (char*) source[9] + source[4] * y;
		d = (char*) destination[9] + destination[4] * y;
		/* clang-format off */
		__asm {
			mov edi, d
			mov esi, s
			mov ebx, n
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short tail
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		tail:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
	}
}
