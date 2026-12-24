#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_d3_dialog.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
#include <windows.h>
extern int dd_DibSection;
extern int dd_Window;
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
extern int d3_ScreenHeight;
extern int d3_ScreenWidth;

typedef struct IDirectDraw IDirectDraw;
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

struct IDirectDraw {
	DD_VTABLE* lpVtbl;
};

struct IDirectDraw4 {
	DD_VTABLE* lpVtbl;
};

struct IDirect3D3 {
	D3D_VTABLE* lpVtbl;
};

/* Driver record, stride 0x214. Stored GUID pointer at +0, description at
 * +0x14, name at +0x114.
 */
typedef struct DD_DRIVER {
	GUID* guid;
	char gap[16];
	char description[256];
	char name[256];
} DD_DRIVER;

typedef char dd_driver_size_ok[(sizeof(DD_DRIVER) == 0x214) ? 1 : -1];

/* SIZE 0x10 */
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

extern HWND dd_DriverCombo;
extern HWND dd_DeviceCombo;
extern int dd_LastDriver;
extern DD_DRIVER dd_Drivers[];
#include "Develop/Units/vfs/txt_text_ids.h"
extern unsigned int g_1463568;
extern unsigned int g_146357c;
extern unsigned int g_1463588;
extern unsigned int g_1464fa0;
extern unsigned int g_1464fb4;
extern unsigned int g_14661a0;
extern unsigned int g_14635ac;
extern void* g_14635a0;
extern void* g_1463590;
extern void* g_1463584;
extern int g_1464fac;
extern int g_1463598;
extern unsigned char g_1464fc4;
extern unsigned char g_1464fbc;
extern unsigned char g_1463581;
extern unsigned char g_1463578;
extern unsigned char g_14650e4;
extern unsigned char g_1463579;

int __stdcall DirectDrawCreate(const GUID* guid, IDirectDraw** out, void* outer);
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
void dd_DrawLine16(int x, int y, int endX, int endY, int color);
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
#pragma intrinsic(memset, memcpy, strcpy)
#pragma optimize("y", off)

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
	/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
	 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
	 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
#pragma optimize("", on)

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
			/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
			 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
			 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
			 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
			 * (docs/handwritten-asm.md). */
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
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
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
		if (desc->tri.filter & 2) {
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
#pragma intrinsic(memset, memcpy, strcpy)
#pragma optimize("y", off)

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
	unsigned int kind = hardware->colorModel;
	unsigned int depths = dd_GetBitDepthFlag(depth);

	if (kind) {
		int n;
		if (!(hardware->renderDepths & depths)) {
			return 1;
		}
		if (kind == 1) {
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
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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

		if (!(emulation->renderDepths & depths)) {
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
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
#pragma optimize("", on)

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
		SetWindowTextA(hwnd, txt_TextEntries[TXT_DIALOG_CAPTION]);
		SetDlgItemTextA(hwnd, 0x68, txt_TextEntries[14464]);
		SetDlgItemTextA(hwnd, 0x69, txt_TextEntries[14465]);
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

/* clang-format on */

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
#pragma intrinsic(memset, memcpy, strcpy)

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
	g_1464fb4 = pixel_depth;
	g_146357c = pitch_bytes;
	g_1463588 = pitch_bytes;
	pitch_units = pitch_bytes / g_1463568;
	pixel_depth = pixel_depth >> 3;
	g_1464fa0 = pixel_depth;
	g_14661a0 = pitch_units;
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
	g_1464fb4 = bits;
	g_146357c = pitch;
	g_1463588 = pitch;
	g_1464fa0 = bits >> 3;
	g_14661a0 = pitch / g_1463568;
	return (void*) desc[0x24 / 4];
}

/* Inferred name: select software storage or lock the DirectDraw surface. */
/* ADDRESS: GOLD 0x0041dec0 */
/* ADDRESS: GOLDDE 0x0041dec0 */
char dd_LockDrawingBuffer(void)
{
	void* buffer;

	switch (g_14635ac) {
	case 2:
	case 4:
		g_1463590 = g_1463584;
		g_1463588 = g_1464fac;
		g_14661a0 = g_1463598;
		return 1;
	case 0:
		buffer = g_14635a0;
		if (buffer == 0) {
			g_1463590 = g_1463584;
			g_1463588 = g_1464fac;
			g_14661a0 = g_1463598;
		}
		else {
			g_1463590 = buffer;
			g_1463588 = -g_1464fac;
			g_14661a0 = -g_1463598;
		}
		return 1;
	case 1:
	case 3:
		buffer = dd_LockPrimarySurface(dd_BackBuffer);
		g_1463590 = buffer;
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

	switch (g_14635ac) {
	case 2:
	case 4:
		g_1463590 = g_1463584;
		g_1463588 = g_1464fac;
		g_14661a0 = g_1463598;
		return 1;
	case 0:
		buffer = g_14635a0;
		if (buffer == 0) {
			g_1463590 = g_1463584;
			g_1463588 = g_1464fac;
			g_14661a0 = g_1463598;
		}
		else {
			g_1463590 = buffer;
			g_1463588 = -g_1464fac;
			g_14661a0 = -g_1463598;
		}
		return 1;
	case 1:
	case 3:
		buffer = d3_LockSurface(dd_BackBuffer, 0);
		g_1463590 = buffer;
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
	switch (g_14635ac) {
	case 2:
	case 4:
		if (g_1463584 == 0) {
			return;
		}
		if (rect == 0) {
#ifdef NOASM
			{
				char* fill_dst_ = (char*) g_1463584;
				int fill_len_ = dd_SoftwareBufferSize;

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
		mov edi, g_1463584 ; edi = destination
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
			line = (char*) g_1463584 + rect->left * g_1463568 + rect->top * g_1464fac;
			width = (rect->right - rect->left) * g_1463568;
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
				/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
	 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
	 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
				line += g_1464fac;
			}
		}
		break;
	case 0:
		if (g_1463584 == 0) {
			return;
		}
		if (rect == 0) {
#ifdef NOASM
			{
				char* fill_dst_ = (char*) g_1463584;
				int fill_len_ = dd_SoftwareBufferSize;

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
		mov edi, g_1463584 ; edi = destination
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
		else if (g_14635a0 == 0) {
			line = (char*) g_1463584 + rect->left * g_1463568 + rect->top * g_1464fac;
			width = (rect->right - rect->left) * g_1463568;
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
				/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
	 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
	 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
				line += g_1464fac;
			}
		}
		else {
			line = (char*) g_14635a0 + rect->left * g_1463568 - rect->top * g_1464fac;
			width = (rect->right - rect->left) * g_1463568;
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
				/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
	 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
	 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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
				line -= g_1464fac;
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
	volatile unsigned int flipFlags;
	volatile void* buffer;
	POINT origin;
	RECT destination;
	RECT source;
	void* primary;
	int result;
	int mode;
	int flags;
	HDC dc;
	HDC memoryDC;

	flags = 1;
	flipFlags = flags;
	if (dd_WaitForVsync == 0) {
		flipFlags = 9;
		flags = flipFlags;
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
			int n;
			char* src;
			char* dst;
			src = (char*) (dd_SoftwareBuffer);
			n = (int) (dd_SoftwareBufferSize);
			dst = (char*) buffer;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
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
		d3_UnlockSurface(dd_BackBuffer);
		do {
			primary = dd_FrontBuffer;
			result = ((DD_PRESENT_FLIP) (*(void***) primary)[11])(primary, 0, flipFlags);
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
				int n;
				char* src;
				char* dst;
				n = (int) (dd_SoftwareBufferSize);
				src = (char*) (dd_SoftwareBuffer);
				dst = (char*) buffer;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
				 * destination boundary, then dwords, then the tail. Inputs: edi
				 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
				 * edi. Asm because the original likely used an inline asm copy macro, and
				 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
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
		source.bottom = d3_ScreenHeight;
		source.right = d3_ScreenWidth;
		primary = dd_FrontBuffer;
		source.left = source.top = flags;
		((DD_PRESENT_BLT) (*(void***)
							   primary)[5])(primary, &destination, dd_BackBuffer, &source, 0x1000200, (void*) flags);
		return;
	case 0:
		dc = GetDC(*(HWND*) ((int) &dd_Window));
		memoryDC = CreateCompatibleDC(dc);
		buffer = (void*) SelectObject(memoryDC, *(HGDIOBJ*) ((int) &dd_DibSection));
		BitBlt(dc, 0, 0, d3_ScreenWidth, d3_ScreenHeight, memoryDC, 0, 0, 0xcc0020);
		ReleaseDC(*(HWND*) ((int) &dd_Window), dc);
		SelectObject(memoryDC, (HGDIOBJ) buffer);
		DeleteDC(memoryDC);
		return;
	}
}

/* ADDRESS: GOLD 0x0041e670 */
/* ADDRESS: GOLDDE 0x0041e670 */
unsigned int d2_PackColorForPixelFormat(unsigned int r, unsigned int g, unsigned int b)
{
	return (((r & 0xff) >> g_14650e4) << g_1463579) | (((g & 0xff) >> g_1463581) << g_1463578) |
		   (((b & 0xff) >> g_1464fc4) << g_1464fbc);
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

/* clang-format on */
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
		stride = g_14661a0;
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
				base = (unsigned short*) g_1463590;
				base[error++] = color;
				--dy;

			} while (dy != 0);
		}
		return;
	}
	if (x == endX) {
		stride = g_14661a0;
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
				base = (unsigned short*) g_1463590;
				*(unsigned short*) ((int) base + idx * 2) = color;
				stride = g_14661a0;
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
	stride = g_14661a0;
	base = (unsigned short*) g_1463590;
	stride = g_14661a0;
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
			stride = g_14661a0;
			base = (unsigned short*) g_1463590;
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
			stride = g_14661a0;
			base = (unsigned short*) g_1463590;
			*(unsigned short*) ((char*) base + (stride * y + x) * 2) = color;
			if (y == endY) {
				break;
			}
		} while (1);
	}
}

/* clang-format on */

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
