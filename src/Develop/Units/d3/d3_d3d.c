#include "Develop/Units/d3/d3_d3d.h"

#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_d3_dialog.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
extern char IID_IDirect3D3[];
extern int d3d_UsedTexFormat[20];
extern char dd_Devices[8][824];
extern char d3d_UsedCard[824];
extern const char dd_IID_IDirect3DTexture2[16];
extern float d3d_ViewportFarClip;
extern float d3d_ViewportHeight;
extern float d3d_ViewportNearClip;
extern float d3d_ViewportWidth;
extern float d3d_ViewportX;
extern float d3d_ViewportY;
extern int d3d_UsedZBufferFormat[10];
extern int d3d_ZBufferMemoryCaps;
extern unsigned char d3d_AdditiveBlend;
extern unsigned char d3d_AlternateBlend;
extern unsigned char d3d_AppliedOptions[16];
extern unsigned char d3d_BlendDisablesZWrite;
extern unsigned char d3d_ColorKeyEnabled;
extern unsigned char d3d_ColorKeyMode;
extern unsigned char d3d_HasMultitexture;
extern unsigned char d3d_OptionsCached;
extern unsigned char d3d_balpha;
extern unsigned int d3d_MinMipSize;
extern void* d3d_D3D;
extern void* d3d_Viewport;
extern void* d3d_ZBuffer;
extern void* dd_BackBuffer;
extern unsigned char dd_BlueBits;
extern unsigned char dd_GreenBits;
extern unsigned char dd_RedBits;
extern int __stdcall dd_EnumDevicesCallback(
	void* guid,
	char* description,
	char* name,
	unsigned char* capsA,
	unsigned char* capsB,
	int depth
);
extern int dd_DeviceCount;

extern char g_631222;
extern char g_631223;
extern int g_631208;
extern void* g_633420;
extern void* g_63341c;
extern unsigned int g_6334a0;
extern int g_14661a4;

/* Inferred name: native Direct3D pixel-format enumeration callback (RET 8). */
/* ADDRESS: GOLD 0x004359f0 */
/* ADDRESS: GOLDDE 0x004359f0 */
int __stdcall d3d_SelectTexturePixelFormat(unsigned int* format, unsigned int* selection)
{
	unsigned int* selection_local = selection;
	unsigned int bits;
	unsigned int mask;
	int i;
	unsigned int sum;
	unsigned char redBits;
	unsigned char greenBits;
	unsigned char blueBits;

	bits = format[3];
	if (((unsigned char*) selection_local)[0x4e] == 0 && (format[1] & 4) != 0 && selection_local[1] != 0 &&
		format[2] == selection_local[1]) {
		((unsigned char*) selection_local)[0x4e] = 1;
		selection_local[0] = bits;
		{
			char* dst;
			int n;
			n = 32;
			dst = (char*) (selection_local + 2);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst);
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = (int) (n);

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
				mov esi, format      ; esi = source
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
	}
	if ((format[1] & 3) != 0 || bits < 8) {
		return 1;
	}
	if (bits == 8) {
		if ((format[1] & 0x20) == 0) {
			return 1;
		}
	}
	else if (bits > 8 && (format[1] & 0x40) == 0) {
		return 1;
	}
	sum = format[4] + format[5] + format[6];
	if (((unsigned char*) selection_local)[0x4e] == 0 &&
		(selection_local[5] == 0 ||
		 (bits >= selection_local[0] &&
		  abs((bits - selection_local[0])) < abs((selection_local[5] - selection_local[0]))) ||
		 (bits == selection_local[5] && sum > selection_local[6] + selection_local[7] + selection_local[8]))) {
		{
			char* dst;
			int n;
			dst = (char*) (selection_local + 2);
			n = 32;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst);
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = (int) (n);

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
				mov esi, format      ; esi = source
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
	}
	redBits = 0;
	mask = format[4];
	for (i = 32; i != 0; --i) {
		if (mask & 1) {
			++redBits;
		}
		mask >>= 1;
	}
	greenBits = 0;
	mask = format[5];
	for (i = 32; i != 0; --i) {
		if (mask & 1) {
			++greenBits;
		}
		mask >>= 1;
	}
	blueBits = 0;
	mask = format[6];
	for (i = 32; i != 0; --i) {
		if (mask & 1) {
			++blueBits;
		}
		mask >>= 1;
	}
	if (selection_local[14] == 0 ||
		(bits >= selection_local[10] &&
		 abs((bits - selection_local[10])) < abs((selection_local[14] - selection_local[10]))) ||
		(bits == selection_local[14] && sum > selection_local[15] + selection_local[16] + selection_local[17] &&
		 *(unsigned char*) ((int) &d3d_UsedTexFormat + 0x4c) == 0)) {
		if (redBits == dd_RedBits && greenBits == dd_GreenBits && blueBits == dd_BlueBits) {
			*(unsigned char*) ((int) &d3d_UsedTexFormat + 0x4c) = 1;
		}
		{
			char* dst;
			int n;
			dst = (char*) (selection_local + 11);
			n = 32;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst);
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = (int) (n);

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
				mov esi, format      ; esi = source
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
	}
	return 1;
}

/* clang-format off */
#include "Develop/Units/d3/d3_d3d.h"
/* clang-format on */

/* Inferred name: enumerates and publishes the selected texture pixel formats. */
/* ADDRESS: GOLD 0x00435c50 */
/* ADDRESS: GOLDDE 0x00435c50 */
void d3d_ChooseTextureFormats(unsigned int bits, unsigned int fourCC, unsigned int secondaryBits)
{
	unsigned int* selection;
	void* device;

	selection = (unsigned int*) ((int) &d3d_UsedTexFormat);
	{
		int n;
		char* dst;
		n = 0x50;
		dst = (char*) selection;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
	selection[0] = bits;
	device = d3d_Device;
	selection[1] = fourCC;
	selection[10] = secondaryBits;
	*(unsigned char*) ((int) &d3d_UsedTexFormat + 0x4c) = 0;
	*(unsigned char*) ((int) &d3d_UsedTexFormat + 0x4e) = 0;
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void*))(
		*(void***) device
	)[8])(device, (void*) d3d_SelectTexturePixelFormat, selection);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0xc3,
			"d3d_Device->lpVtbl->EnumTextureFormats(d3d_Device, d3d_EnumTextureFormatsCallback, &d3d_UsedTexFormat)"
		);
	}
	if (selection[1] != 0 && *(unsigned char*) ((int) &d3d_UsedTexFormat + 0x4e) == 0) {
		selection[1] = 0;
	}
	selection[0] = selection[5];
	if (selection[1] == 0x31545844) {
		selection[0] = 4;
	}
	selection[10] = selection[14];
	*(unsigned char*) ((int) &d3d_UsedTexFormat + 0x4d) =
		selection[5] == selection[14] && selection[6] == selection[15] && selection[7] == selection[16] &&
		selection[8] == selection[17];
}

/* clang-format off */
#include "Develop/Units/d3/client_d3_dialog.h"
/* clang-format on */

/* Same 16-byte GUID view as d3_ParseGuid.c. */
typedef struct {
	unsigned long d1;
	unsigned short d2;
	unsigned short d3;
	unsigned char d4[8];
} Guid;
int io_OpenRegistryKey(const char*, int);
int io_ReadRegistryString(HKEY, const char*, char*);
void io_CloseRegistryKey(int);
char d3_ParseGuid(const char*, Guid*);

/* Inferred name: selects an enumerated Direct3D device and publishes its caps. */
/* ADDRESS: GOLD 0x00435d70 */
/* ADDRESS: GOLDDE 0x00435d70 */
char d3d_SelectRenderDevice(int bits, HWND owner, int dialogOption)
{
	void* object;
	int selected;
	int i;
	int key;
	char needPrompt;
	char prompted;
	char buffer[256];
	Guid guid;

	object = dd_DD;
	if (object == 0) {
		return 0;
	}
	d3d_LastResult = ((int(__stdcall*)(void*, const void*, void**))(
		*(void***) object
	)[0])(object, (void*) ((int) &IID_IDirect3D3), (void**) &d3d_D3D);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0xe4,
			"dd_DD->lpVtbl->QueryInterface(dd_DD, &IID_IDirect3D3, &d3d_D3D)"
		);
	}
	if (d3d_LastResult != 0) {
		return 0;
	}
	object = d3d_D3D;
	dd_DeviceCount = 0;
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void*))(
		*(void***) object
	)[3])(object, (void*) dd_EnumDevicesCallback, (void*) bits);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0xe9,
			"d3d_D3D->lpVtbl->EnumDevices(d3d_D3D, d3d_EnumDeviceCallback, (void *)bitplanes)"
		);
	}
	if (d3d_LastResult != 0 || dd_DeviceCount == 0) {
		return 0;
	}
	selected = 0;
	for (i = 0; i < dd_DeviceCount; ++i) {
		if ((*(unsigned char*) (((int) &dd_Devices + 0x30d) + i * 0x338) & 4) == 0) {
			selected = i;
			break;
		}
	}
	if (dd_DeviceCount > 1) {
		needPrompt = 1;
		prompted = 0;
		for (;;) {
			if (prompted) {
				needPrompt = 0;
			}
			key = io_OpenRegistryKey("dd_vesa", 1);
			if (key != -1) {
				if (io_ReadRegistryString((HKEY) key, "d3d_Guid", buffer) && d3_ParseGuid(buffer, &guid)) {
					for (i = 0; i < dd_DeviceCount; ++i) {
						if (memcmp(&guid, (void*) (((int) &dd_Devices) + i * 0x338), 16) == 0) {
							needPrompt = 0;
							selected = i;
						}
					}
				}
				io_CloseRegistryKey(key);
			}
			if (!needPrompt) {
				break;
			}
			dd_ShowDeviceSelectionDialog(bits, dialogOption, owner, 1, *(int*) &d3d_D3D);
			prompted = 1;
		}
	}
	{
		int n;
		char* src;
		char* dst;
		n = 0x338;
		src = (char*) ((void*) (((int) &dd_Devices) + selected * 0x338));
		dst = (char*) ((void*) d3d_UsedCard);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (dst);
			const char* copy_src_ = (const char*) (src);
			int copy_len_ = (int) (n);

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
	d3d_HasMultitexture = *(int*) ((char*) d3d_UsedCard + 0x334) > 1;
	d3d_ZBufferMemoryCaps = (*(unsigned char*) ((char*) d3d_UsedCard + 0x30d) & 4) != 0 ? 0x800 : 0x6000;
	return 1;
}

typedef struct Vec4Words {
	int a;
	int b;
	int c;
	int d;
} Vec4Words;

typedef int(__stdcall* ObjFn)(void*, int, Vec4Words*, int, int, float, int);

/* ADDRESS: GOLD 0x00435fb0 */
/* ADDRESS: GOLDDE 0x00435fb0 */
void d3_ClearViewport(void)
{
	int mr[4];
	unsigned char first;
	unsigned char second;
	unsigned int flags;

	first = g_631223;
	second = g_631222;
	if (first != 0 && second != 0) {
		return;
	}

	flags = 0;
	if (g_633420 != 0 && first == 0) {
		flags = 2;
	}
	if (g_631208 != 0 && second == 0) {
		flags |= 1;
	}

	if (flags != 0) {
		mr[0] = d3_ViewportRect[0];
		mr[1] = d3_ViewportRect[1];
		mr[2] = d3_ViewportRect[2];
		mr[3] = d3_ViewportRect[3];

		if ((g_14661a4 = ((int(__stdcall*)(void*, int, int*, int, int, float, int))(
				 *(void***) g_63341c
			 )[20])(g_63341c, 1, mr, flags, g_6334a0, 1.0f, 0)) != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x145,
				"d3d_Viewport->lpVtbl->Clear2(d3d_Viewport, 1, &mr, fl, d3_fog_color.col, 1.0f, 0)"
			);
		}
	}

	g_631222 = 1;
	g_631223 = 1;
}

/* Inferred name: native depth-format enumeration callback, RET 8. */
/* ADDRESS: GOLD 0x00436070 */
/* ADDRESS: GOLDDE 0x00436070 */
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection)
{
	unsigned int type;
	unsigned int count;
	unsigned int last;
	unsigned char* dst;

	type = format[1];
	last = format[3];
	if (type != 0x400) {
		return 1;
	}

	count = selection[5];
	if (count != 0) {
		type = selection[0];
		if (last < type) {
			return 1;
		}
		count = count - type;
		last = last - type;
		if (last > count) {
			return 1;
		}
	}

	{
		int n;
		n = 32;
		dst = (unsigned char*) (selection + 2);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (dst);
			const char* copy_src_ = (const char*) (format);
			int copy_len_ = (int) (n);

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
			mov esi, format      ; esi = source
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

	return 1;
}

#if !defined(REBREW_GOLD)
/* Inferred function name; native unit and buffer name are attested. */
void d3_PrecacheTexture(void* t)
{
	int result;
	void* device;

	if (t == 0) {
		return;
	}
	device = d3d_Device;
	result = ((int(__stdcall*)(void*, int, void*))(*(void***) device)[38])(device, 0, t);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x167,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t)"
		);
	}
	device = d3d_Device;
	result = ((int(__stdcall*)(void*, int, int, void*, int, int))(
		*(void***) device
	)[28])(device, 4, 0x1c4, d3d_PrecacheBuffer, 3, 0);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x168,
			"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, "
			"(void*)d3d_PrecacheBuffer, 3, 0)"
		);
	}
}
#endif

/* ADDRESS: GOLD 0x004360e0 */
/* ADDRESS: GOLDDE 0x004360e0 */
void d3_PrecacheTexture(void* texture)
{
	if (texture != 0) {
		d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(int**) d3d_Device)[0x98 / 4])(d3d_Device, 0, texture);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x167,
				"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t)"
			);
		}
		d3d_LastResult = ((int(__stdcall*)(void*, int, int, void*, int, int))(
			*(int**) d3d_Device
		)[0x70 / 4])(d3d_Device, 4, 0x1c4, d3d_PrecacheBuffer, 3, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x168,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, "
				"(void*)d3d_PrecacheBuffer, 3, 0)"
			);
		}
	}
}

extern unsigned int tb_TimeCaps[];
/* Inferred name: creates Gold's depth surface, device and current viewport. */
/* ADDRESS: GOLD 0x00436160 */
/* ADDRESS: GOLDDE 0x00436160 */
char d3d_CreateRenderDevice(unsigned int bits, unsigned int fourCC, unsigned int secondaryBits, int depthBits)
{
	int depthBits_local = depthBits;
	unsigned int desc[31];
	void* object;
	void* ptr;
	float* vertex;
	int flag;

	flag = *(unsigned char*) ((char*) d3d_UsedCard + 0x30c);
	d3_WBufferEnabled = 0;
	*(int*) &d3d_MinMipSize = 4;
	d3_TextureMipSkip = 0;
	d3d_balpha = 0;
	d3d_AdditiveBlend = 0;
	d3d_ColorKeyMode = 0;
	d3d_ColorKeyEnabled = 0;
	d3d_AlternateBlend = 0;
	d3d_BlendDisablesZWrite = 1;
	d3d_ViewportY = -1.0f;
	d3d_ViewportX = -1.0f;
	d3d_ViewportHeight = -1.0f;
	d3d_ViewportWidth = -1.0f;
	d3d_ViewportFarClip = -1.0f;
	d3d_ViewportNearClip = -1.0f;
	if ((flag & 0x20) != 0) {
		*(int*) d3d_UsedZBufferFormat = depthBits_local;
		object = d3d_D3D;
		d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, void*))(
			*(void***) object
		)[10])(object, (void*) d3d_UsedCard, (void*) d3d_SelectDepthPixelFormat, (void*) d3d_UsedZBufferFormat);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x18d,
				"d3d_D3D->lpVtbl->EnumZBufferFormats(d3d_D3D, &d3d_UsedCard.Guid, d3d_EnumZBufferFormatsCallback, "
				"(void *) &d3d_UsedZBufferFormat)"
			);
		}
		ptr = desc;
		depthBits_local = 124;
		{
			int n;
			char* dst;
			n = (int) depthBits_local;
			dst = (char*) ptr;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst);
				int fill_len_ = (int) (n);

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
		desc[2] = d3_ScreenHeight;
		desc[0] = 124;
		desc[1] = 0x1007;
		desc[3] = d3_ScreenWidth;
		desc[26] = *(unsigned int*) &d3d_ZBufferMemoryCaps | 0x20000;
		ptr = desc + 18;
		depthBits_local = 32;
		{
			char* dst2;
			char* src;
			int n2;
			dst2 = (char*) ptr;
			src = (char*) ((void*) ((char*) d3d_UsedZBufferFormat + 0x8));
			n2 = (int) depthBits_local;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst2);
				const char* copy_src_ = (const char*) (src);
				int copy_len_ = (int) (n2);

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
				mov edi, dst2        ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n2          ; ebx = byte count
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
		object = dd_DD;
		d3d_LastResult = ((int(__stdcall*)(void*, void*, void**, void*))(
			*(void***) object
		)[6])(object, desc, (void**) &d3d_ZBuffer, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x195,
				"dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, &d3d_ZBuffer, NULL)"
			);
			if (d3d_LastResult != 0) {
				return 0;
			}
		}
		dd_SetSurfaceStringTag(d3d_ZBuffer, "d3d_ZBuffer", 0);
		object = dd_BackBuffer;
		d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[3])(object, d3d_ZBuffer);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x199,
				"dd_BackBuffer->lpVtbl->AddAttachedSurface(dd_BackBuffer, d3d_ZBuffer)"
			);
			if (d3d_LastResult != 0) {
				return 0;
			}
		}
	}
	object = d3d_D3D;
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, void**, void*))(
		*(void***) object
	)[8])(object, (void*) d3d_UsedCard, dd_BackBuffer, &d3d_Device, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x19d,
			"d3d_D3D->lpVtbl->CreateDevice(d3d_D3D, &d3d_UsedCard.Guid, dd_BackBuffer, &d3d_Device, NULL)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	object = d3d_D3D;
	d3d_LastResult = ((int(__stdcall*)(void*, void**, void*))(*(void***) object)[6])(object, (void**) &d3d_Viewport, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x1a1,
			"d3d_D3D->lpVtbl->CreateViewport(d3d_D3D, &d3d_Viewport, NULL)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	object = d3d_Device;
	d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[5])(object, d3d_Viewport);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x1a4,
			"d3d_Device->lpVtbl->AddViewport(d3d_Device, d3d_Viewport)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	object = d3d_Device;
	d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[12])(object, d3d_Viewport);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x1a7,
			"d3d_Device->lpVtbl->SetCurrentViewport(d3d_Device, d3d_Viewport)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	vertex = (float*) d3d_PrecacheBuffer;
	for (depthBits_local = 0; vertex < (float*) tb_TimeCaps; ++depthBits_local) {
		vertex[0] = (float) depthBits_local;
		vertex[1] = (float) depthBits_local;
		vertex[2] = 0.0f;
		vertex[3] = 1.0f;
		((unsigned int*) vertex)[4] = 0xffffffff;
		vertex[6] = (float) depthBits_local;
		vertex[7] = (float) depthBits_local;
		vertex += 8;
	}
	d3d_VertexBuffer = m_alloc(0x10000, "d3d:VertexBuffer");
	d3d_OptionsCached = 0;
	d3d_ChooseTextureFormats(bits, fourCC, secondaryBits);
	return 1;
}

/* ADDRESS: GOLD 0x004364f0 */
/* ADDRESS: GOLDDE 0x004364f0 */
int d3d_GetVertexBufferStorage(void** out_ptr, int* out_count)
{
	*out_ptr = d3d_VertexBuffer;
	*out_count = 0x800;
	return 0;
}

/* ADDRESS: GOLD 0x00436510 */
/* ADDRESS: GOLDDE 0x00436510 */
void d3d_DrawTriangleList(int a, int b, unsigned int c)
{
	void* obj;
	int result;

	(void) a;
	if (c > 2) {
		obj = d3d_Device;
		result = ((int(__stdcall*)(void*, int, int, int, unsigned int, int))(
			*(void***) obj
		)[0x70 / 4])(obj, 4, 0x1c4, b, c, 0x1c);
		d3d_LastResult = result;
		if (result) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x1f0,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, buf, num, "
				"D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT)"
			);
		}
	}
}

#include <string.h>

typedef int(__stdcall* D3D_OPTION_STATE)(void*, unsigned int, unsigned int);
typedef int(__stdcall* D3D_OPTION_STAGE)(void*, unsigned int, unsigned int, unsigned int);
#define OPTION_STATE(state, value, line, expression)                                                                   \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_OPTION_STATE) (*(void***) d3d_Device)[22])(d3d_Device, (state), (value));               \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", (line), (char*) (expression));                      \
	} while (0)
#define OPTION_STAGE(state, value, line, expression)                                                                   \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_OPTION_STAGE) (*(void***) d3d_Device)[40])(d3d_Device, 0, (state), (value));            \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", (line), (char*) (expression));                      \
	} while (0)

/* Inferred name: initializes or updates the native 12-byte render-option cache. */
/* ADDRESS: GOLD 0x00436560 */
/* ADDRESS: GOLDDE 0x00436560 */
void d3d_ApplyRenderOptions(unsigned char* options)
{
	int level;
	int one;
	volatile int copySize;
	unsigned char* opt8;
	unsigned char* cache;
	unsigned char al, cl;

	opt8 = options;
	if (d3d_OptionsCached) {
		OPTION_STATE(
			7,
			*(unsigned int*) ((char*) d3d_UsedCard + 0x320),
			0x203,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)")
		);
		if (*(int*) ((int) &d3d_AppliedOptions + 0x4) != *(int*) (opt8 + 4)) {
			OPTION_STATE(
				8,
				*(int*) (opt8 + 4),
				0x205,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FILLMODE, c->fillmode)")
			);
		}
		if (*(int*) ((int) &d3d_AppliedOptions + 0x8) != *(int*) (opt8 + 8)) {
			level = *(int*) ((char*) d3d_UsedCard + 0x334);
			if (*(int*) (opt8 + 8) < level) {
				level = *(int*) (opt8 + 8);
			}
			OPTION_STAGE(
				0x12,
				level,
				0x20c,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MIPFILTER, mipfilter)")
			);
		}
		copySize = 1;
		one = copySize;
		al = (unsigned char) ((*opt8 >> 3) & one);
		cl = (unsigned char) ((*(unsigned char*) d3d_AppliedOptions >> 3) & one);
		if (cl != al) {
			if ((*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 4) && al) {
				OPTION_STATE(
					4,
					one,
					0x212,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE)")
				);
			}
			else {
				OPTION_STATE(
					4,
					0,
					0x214,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, FALSE)")
				);
			}
		}
		al = (unsigned char) ((*opt8 >> 1) & one);
		cl = (unsigned char) ((*(unsigned char*) d3d_AppliedOptions >> 1) & one);
		if (cl != al && (*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 0x10)) {
			if (al) {
				OPTION_STAGE(
					0x10,
					2,
					0x21b,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_LINEAR)")
				);
				OPTION_STAGE(
					0x11,
					2,
					0x21c,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_LINEAR)")
				);
			}
			else {
				OPTION_STAGE(
					0x10,
					one,
					0x220,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_POINT)")
				);
				OPTION_STAGE(
					0x11,
					one,
					0x221,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_POINT)")
				);
			}
		}
		al = (unsigned char) (*opt8 & one);
		cl = (unsigned char) (*(unsigned char*) d3d_AppliedOptions & one);
		if (cl != al && (*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 0x40)) {
			if (al) {
				OPTION_STATE(
					2,
					2,
					0x228,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, "
						   "D3DANTIALIAS_SORTINDEPENDENT)")
				);
			}
			else {
				OPTION_STATE(
					2,
					0,
					0x22a,
					((
						int
					) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE)")
				);
			}
		}
		if (((*(unsigned char*) d3d_AppliedOptions ^ *opt8) & 4) &&
			(*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 0x80)) {
			OPTION_STATE(
				0x1a,
				((unsigned int) *opt8 >> 2) & one,
				0x22e,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DITHERENABLE, c->dither)")
			);
		}
		if (((*(unsigned char*) d3d_AppliedOptions ^ *opt8) & 0x10) &&
			(*(unsigned char*) ((char*) d3d_UsedCard + 0x30d) & one)) {
			OPTION_STATE(
				0x1f,
				((unsigned int) *opt8 >> 4) & one,
				0x231,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SUBPIXEL, c->subpixel)")
			);
		}
	}
	else {
		copySize = 1;
		OPTION_STATE(
			7,
			*(unsigned int*) ((char*) d3d_UsedCard + 0x320),
			0x238,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)")
		);
		OPTION_STATE(
			0x17,
			4,
			0x239,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL)")
		);
		one = copySize;
		OPTION_STATE(
			0x16,
			one,
			0x23a,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE)")
		);
		OPTION_STAGE(
			one,
			4,
			0x23b,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE)")
		);
		OPTION_STATE(
			8,
			*(int*) (opt8 + 4),
			0x23c,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FILLMODE, c->fillmode)")
		);
		OPTION_STAGE(
			one,
			4,
			0x23e,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE)")
		);
		OPTION_STAGE(
			2,
			2,
			0x23f,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE)")
		);
		OPTION_STAGE(
			3,
			0,
			0x240,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE)")
		);
		OPTION_STAGE(
			4,
			4,
			0x242,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE)")
		);
		OPTION_STAGE(
			5,
			2,
			0x243,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE)")
		);
		OPTION_STAGE(
			6,
			0,
			0x244,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE)")
		);
		if ((*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 4) && (*opt8 & 8)) {
			OPTION_STATE(
				4,
				one,
				0x249,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE)")
			);
		}
		else {
			OPTION_STATE(
				4,
				0,
				0x24b,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, FALSE)")
			);
		}
		level = *(int*) ((char*) d3d_UsedCard + 0x334);
		if (*(int*) (opt8 + 8) < level) {
			level = *(int*) (opt8 + 8);
		}
		OPTION_STAGE(
			0x12,
			level,
			0x250,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MIPFILTER, mipfilter)")
		);
		if ((*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 0x10) && (*opt8 & 2)) {
			OPTION_STAGE(
				0x11,
				2,
				0x254,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_LINEAR)")
			);
			OPTION_STAGE(
				0x10,
				2,
				0x255,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_LINEAR)")
			);
		}
		else {
			OPTION_STAGE(
				0x11,
				one,
				0x259,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_POINT)")
			);
			OPTION_STAGE(
				0x10,
				one,
				0x25a,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_POINT)")
			);
		}
		d3d_LastResult = ((D3D_OPTION_STATE) (*(void***) d3d_Device)[24])(d3d_Device, 4, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x25d,
				"d3d_Device->lpVtbl->SetLightState(d3d_Device, D3DLIGHTSTATE_FOGMODE, D3DFOG_NONE)"
			);
		}
		OPTION_STATE(
			0x23,
			0,
			0x25e,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGTABLEMODE, D3DFOG_NONE)")
		);
		if ((*opt8 & one) && (*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 0x40)) {
			OPTION_STATE(
				2,
				2,
				0x261,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, "
					   "D3DANTIALIAS_SORTINDEPENDENT)")
			);
		}
		else {
			OPTION_STATE(
				2,
				0,
				0x263,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE)")
			);
		}
		if ((*opt8 & 4) && (*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 0x80)) {
			OPTION_STATE(
				0x1a,
				one,
				0x266,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DITHERENABLE, TRUE)")
			);
		}
		if ((*opt8 & 0x10) && (*(unsigned char*) ((char*) d3d_UsedCard + 0x30d) & one)) {
			OPTION_STATE(
				0x1f,
				((*opt8 & 0x10) >> 4) & one,
				0x269,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SUBPIXEL, c->subpixel)")
			);
		}
		d3d_OptionsCached = (unsigned char) one;
	}
	copySize = 12;
	cache = (unsigned char*) d3d_AppliedOptions;
	{
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (cache);
			const char* copy_src_ = (const char*) (options);
			int copy_len_ = (int) (copySize);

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
			mov edi, cache       ; edi = destination
			mov esi, options     ; esi = source
			mov ebx, copySize    ; ebx = byte count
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
}
#undef OPTION_STATE
#undef OPTION_STAGE

/* Inferred name: updates the native viewport and cached projection transforms. */
/* ADDRESS: GOLD 0x00436de0 */
/* ADDRESS: GOLDDE 0x00436de0 */
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip)
{
	__try {
		volatile int copySize;

		if (d3d_Device == 0 || d3d_Viewport == 0) {
			return;
		}
		if (width != d3d_ViewportWidth || height != d3d_ViewportHeight || x != d3d_ViewportX || y != d3d_ViewportY) {
			unsigned int viewport[11];
			void* volatile vp;
			void* object;

			copySize = 44;
			memset((void*) (viewport), 0, copySize);
			viewport[0] = 44;
			viewport[1] = x;
			viewport[2] = y;
			viewport[3] = width;
			viewport[4] = height;
			((float*) viewport)[6] = height / width;
			((float*) viewport)[5] = -1.0f;
			object = d3d_Viewport;
			((float*) viewport)[10] = 1.0f;
			((float*) viewport)[7] = 2.0f;
			((float*) viewport)[8] = ((float*) viewport)[6] + ((float*) viewport)[6];
			viewport[9] = 0;
			d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[17])(object, viewport);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x294,
					"d3d_Viewport->lpVtbl->SetViewport2(d3d_Viewport, &viewData)"
				);
			}
			d3d_ViewportWidth = width;
			d3d_ViewportY = y;
			d3d_ViewportX = x;
			d3d_ViewportHeight = height;
		}
		if (nearClip != d3d_ViewportNearClip || farClip != d3d_ViewportFarClip) {
			float matrix[16];
			void* volatile mp;

			mp = matrix;
			memset((void*) mp, 0, (64));
			matrix[15] = 1.0f;
			matrix[10] = 1.0f;
			matrix[5] = 1.0f;
			matrix[0] = 1.0f;
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) d3d_Device)[25])(d3d_Device, 1, matrix);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x2a1,
					"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_WORLD, &mat)"
				);
			}
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) d3d_Device)[25])(d3d_Device, 2, matrix);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x2a2,
					"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_VIEW, &mat)"
				);
			}
			matrix[10] = nearClip / (farClip - nearClip) + 1.0f;
			matrix[11] = 1.0f;
			matrix[15] = nearClip;
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) d3d_Device)[25])(d3d_Device, 3, matrix);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x2a6,
					"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_PROJECTION, &mat)"
				);
			}
			d3d_ViewportFarClip = farClip;
			d3d_ViewportNearClip = nearClip;
		}
	}
	__except (0) {
	}
}

/* ADDRESS: GOLD 0x00437060 */
/* ADDRESS: GOLDDE 0x00437060 */
void d3_SetZEnable(unsigned char mode)
{
	if (d3d_Device != 0 && *(int*) &d3d_ZBuffer != 0 &&
		(*(unsigned char*) ((char*) d3d_UsedCard + 0x30d) & 0x10) != 0 && mode != d3_WBufferEnabled) {
		*(int*) ((char*) d3d_UsedCard + 0x320) = (mode != 0) + 1;
		d3d_LastResult = ((int(__stdcall*)(void*, int, int))(
			*(int**) d3d_Device
		)[0x58 / 4])(d3d_Device, 7, *(int*) ((char*) d3d_UsedCard + 0x320));
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2bb,
				"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)"
			);
		}
		d3_WBufferEnabled = mode;
	}
}

/* ADDRESS: GOLD 0x004370d0 */
/* ADDRESS: GOLDDE 0x004370d0 */
unsigned char main_ReturnTrue8000(void)
{
	return 1;
}

/* Inferred name: releases Gold's depth surface, viewport and rendering device. */
/* ADDRESS: GOLD 0x004370e0 */
/* ADDRESS: GOLDDE 0x004370e0 */
void d3d_ReleaseRenderDevice(void)
{
	void* object;

	m_FreeTracked(d3d_VertexBuffer);
	object = d3d_ZBuffer;
	d3d_VertexBuffer = 0;
	if (object != 0) {
		if (dd_BackBuffer != 0) {
			void* surf = dd_BackBuffer;
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) surf)[8])(surf, 0, object);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x2e1,
					"dd_BackBuffer->lpVtbl->DeleteAttachedSurface(dd_BackBuffer, 0, d3d_ZBuffer)"
				);
			}
			object = d3d_ZBuffer;
		}
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_ZBuffer = 0;
	}
	if (d3d_Viewport != 0) {
		object = d3d_Device;
		d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[6])(object, d3d_Viewport);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2e6,
				"d3d_Device->lpVtbl->DeleteViewport(d3d_Device, d3d_Viewport)"
			);
		}
		object = d3d_Viewport;
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_Viewport = 0;
	}
	object = d3d_Device;
	if (object != 0) {
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_Device = 0;
	}
	object = d3d_D3D;
	if (object != 0) {
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_D3D = 0;
	}
	d3_WBufferEnabled = 0;
}

#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/d3_d3d.h"

void d3_ScaleSurface(unsigned int*, unsigned int*);
#define TEX_VTBL(t) (*(int**) (t))

/* ADDRESS: GOLD 0x004371d0 */
/* ADDRESS: GOLDDE 0x004371d0 */
void d3_BuildTextureMipMaps(void* tex, unsigned int* back)
{
	unsigned int* back_local = back;
	unsigned int ddsd_back[31];
	unsigned int ddsd2[31];
	unsigned int query[4];
	void* surf;
	unsigned char locked;
	char* x8;
	char* xc;

	surf = tex;
	locked = 0;
	if (surf == 0) {
		return;
	}
	query[0] = 0x401000;
	if (((int(__stdcall*)(void*, unsigned int*, void**)) TEX_VTBL(surf)[12])(surf, query, &tex) != 0) {
		return;
	}
	if (back_local == 0) {
		back_local = (unsigned int*) 0x7c;
		x8 = (char*) ddsd_back;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (x8);
			int fill_len_ = (int) back_local;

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
			mov edi, x8          ; edi = destination
			mov ebx, back_local        ; ebx = byte count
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
		ddsd_back[0] = 0x7c;
		d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(surf)[25])(surf, 0, ddsd_back, 1, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x30e,
				"tex->lpVtbl->Lock(tex, 0, &ddsd_back, DDLOCK_WAIT, NULL)"
			);
		}
		back_local = ddsd_back;
		locked = 1;
	}
	x8 = (char*) 0x7c;
	xc = (char*) ddsd2;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (xc);
		int fill_len_ = (int) (x8);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, xc          ; edi = destination
		mov ebx, x8          ; ebx = byte count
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
	ddsd2[0] = 0x7c;
	d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(tex)[25])(tex, 0, ddsd2, 1, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x316,
			"tex2->lpVtbl->Lock(tex2, 0, &ddsd2, DDLOCK_WAIT, NULL)"
		);
	}
	d3_ScaleSurface(ddsd2, back_local);
	d3_BuildTextureMipMaps(tex, ddsd2);
	d3d_LastResult = ((int(__stdcall*)(void*, int)) TEX_VTBL(tex)[32])(tex, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x31b, "tex2->lpVtbl->Unlock(tex2, NULL)");
	}
	if (locked) {
		d3d_LastResult = ((int(__stdcall*)(void*, int)) TEX_VTBL(surf)[32])(surf, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x31e, "tex->lpVtbl->Unlock(tex, NULL)");
		}
	}
}

/* Inferred name; uploads BMP pixels and attached mip levels to DirectDraw textures. */
/* ADDRESS: GOLD 0x00437390 */
/* ADDRESS: GOLDDE 0x00437390 */
void d3d_LoadTextureResources(
	char* bitmap_path,
	int* pixel_format_or_resize_desc,
	int* surface_output_or_tag_delta,
	int* texture_output_or_desc_size,
	unsigned int mipmap_limit_or_level,
	unsigned int width,
	unsigned int height
)
{
	unsigned int mipmap_limit_or_level_local = mipmap_limit_or_level;
	int* source_width_or_mip_count;
	int* source_height_or_temporary_surface;
	unsigned char palette_red;
	unsigned int(__stdcall * release_interface)(int*);
	int* surface_format_or_extent;
	int* surface_slot_or_extent;
	int palette_index;
	int mipmap_level_count;
	unsigned int* palette_green_cursor;
	unsigned int mipmap_level;
	unsigned char rgba[1024];
	unsigned char rgb[768];
	unsigned int mainDesc[31];
	int sourceDesc[31];
	int resizeDesc[31];
	int nextDesc[31];
	int* source_surface;
	char error_message[512];
	int* palette;
	unsigned int key[2];
	int* destination_mip_surface;
	unsigned int attached_surface_caps[4];
	int mipmap_surface_tag[128];
	char mipmap_level_text[12];
	char* error_operation;
	unsigned int bitmap_mode_or_error_line;
	int* last_mipmap_level;

	source_width_or_mip_count = (int*) width;
	source_height_or_temporary_surface = (int*) height;
	surface_format_or_extent = surface_output_or_tag_delta;
	key[0] = 0;
	key[1] = 0;
	source_surface = NULL;
	if (!(d3d_HasMultitexture)) {
		mipmap_limit_or_level_local &= 0xffffff00;
	}
	surface_slot_or_extent = (int*) *surface_output_or_tag_delta;
	if (surface_slot_or_extent) {
		release_interface = *(unsigned int(__stdcall**)(int*))(*surface_slot_or_extent + 8);
		dd_ComResult = (*release_interface)(surface_slot_or_extent);
		*surface_format_or_extent = 0;
	}
	surface_slot_or_extent = texture_output_or_desc_size;
	surface_format_or_extent = (int*) *texture_output_or_desc_size;
	if (surface_format_or_extent) {
		release_interface = *(unsigned int(__stdcall**)(int*))(*surface_format_or_extent + 8);
		dd_ComResult = (*release_interface)(surface_format_or_extent);
		*surface_slot_or_extent = 0;
	}
	{
		int n6;
		char* dst4;
		n6 = (int) (sizeof(rgb));
		dst4 = (char*) rgb;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst4);
			int fill_len_ = (int) (n6);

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
			mov edi, dst4        ; edi = destination
			mov ebx, n6          ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L6         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L6:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int n5;
		char* dst_mainDesc;
		n5 = (int) (sizeof(mainDesc));
		dst_mainDesc = (char*) mainDesc;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst_mainDesc);
			int fill_len_ = (int) (n5);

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
			mov edi, dst_mainDesc; edi = destination
			mov ebx, n5          ; ebx = byte count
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
	}
	mainDesc[0] = 0x7c;
	mainDesc[26] = 0x1000;
	memcpy(mainDesc + 18, pixel_format_or_resize_desc, 32);
	mainDesc[1] = 0x1007;
	surface_format_or_extent = (int*) ((unsigned int) source_width_or_mip_count >> ((d3_TextureMipSkip) & 0x1f));
	if (surface_format_or_extent > (*(unsigned int*) ((char*) d3d_UsedCard + 0x318))) {
		mainDesc[3] = (*(unsigned int*) ((char*) d3d_UsedCard + 0x318));
	}
	else {
		mainDesc[3] = (*(unsigned int*) ((char*) d3d_UsedCard + 0x310));
		if (surface_format_or_extent >= (*(unsigned int*) ((char*) d3d_UsedCard + 0x310))) {
			mainDesc[3] = (int) surface_format_or_extent;
		}
	}
	surface_format_or_extent =
		(int*) ((unsigned int) source_height_or_temporary_surface >> ((d3_TextureMipSkip) & 0x1f));
	if (surface_format_or_extent <= (*(unsigned int*) ((char*) d3d_UsedCard + 0x31c))) {
		mainDesc[2] = (*(unsigned int*) ((char*) d3d_UsedCard + 0x314));
		if (surface_format_or_extent >= (*(unsigned int*) ((char*) d3d_UsedCard + 0x314))) {
			mainDesc[2] = (int) surface_format_or_extent;
		}
	}
	else {
		mainDesc[2] = (*(unsigned int*) ((char*) d3d_UsedCard + 0x31c));
	}
	if (*(unsigned char*) &pixel_format_or_resize_desc[1] & 0x20) {
		{
			int n4;
			char* dst_sourceDesc;
			n4 = (int) (sizeof(sourceDesc));
			dst_sourceDesc = (char*) sourceDesc;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst_sourceDesc);
				int fill_len_ = (int) (n4);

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
				mov edi, dst_sourceDesc; edi = destination
				mov ebx, n4          ; ebx = byte count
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
		}
		sourceDesc[1] = 0x1007;
		sourceDesc[0] = 0x7c;
		sourceDesc[2] = (int) source_height_or_temporary_surface;
		sourceDesc[26] = 0x840;
		sourceDesc[3] = (int) source_width_or_mip_count;
		sourceDesc[18] = 0x20;
		sourceDesc[19] = 0x60;
		sourceDesc[21] = 8;
		{
			char* dst;
			char* src;
			int n;
			dst = (char*) resizeDesc;
			src = (char*) sourceDesc;
			n = (int) (sizeof(resizeDesc));
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst);
				const char* copy_src_ = (const char*) (src);
				int copy_len_ = (int) (n);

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
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(*(int**) &dd_DD) + 0x18))(
			(*(int**) &dd_DD),
			sourceDesc,
			&source_surface,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x368,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &loadddsd, &loadt, NULL)")
			);
		}
		dd_SetSurfaceStringTag(source_surface, ("loadt8"), 0);
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*source_surface + 100))(
				source_surface,
				0,
				sourceDesc,
				0x801,
				0
			);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x36a,
				("loadt->lpVtbl->Lock(loadt, 0, &loadddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK, NULL)")
			);
		}
		bitmap_mode_or_error_line = 7;
	}
	else {
		{
			int n3;
			char* dst3;
			n3 = (int) (sizeof(sourceDesc));
			dst3 = (char*) sourceDesc;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst3);
				int fill_len_ = (int) (n3);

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
				mov edi, dst3        ; edi = destination
				mov ebx, n3          ; ebx = byte count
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
		}
		sourceDesc[0] = 0x7c;
		sourceDesc[1] = 0x1007;
		sourceDesc[2] = (int) source_height_or_temporary_surface;
		sourceDesc[3] = (int) source_width_or_mip_count;
		sourceDesc[26] = 0x840;
		sourceDesc[18] = 0x20;
		sourceDesc[19] = 0x40;
		sourceDesc[21] = 0x18;
		sourceDesc[22] = 0xff;
		sourceDesc[23] = 0xff00;
		sourceDesc[24] = 0xff0000;
		{
			int n8;
			char* src4;
			char* dst6;
			n8 = (int) (sizeof(resizeDesc));
			src4 = (char*) sourceDesc;
			dst6 = (char*) resizeDesc;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst6);
				const char* copy_src_ = (const char*) (src4);
				int copy_len_ = (int) (n8);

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
				mov edi, dst6        ; edi = destination
				mov esi, src4        ; esi = source
				mov ebx, n8          ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L8         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L8:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(*(int**) &dd_DD) + 0x18))(
			(*(int**) &dd_DD),
			sourceDesc,
			&source_surface,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x37c,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &loadddsd, &loadt, NULL)")
			);
		}
		dd_SetSurfaceStringTag(source_surface, ("loadt24"), 0);
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*source_surface + 100))(
				source_surface,
				0,
				sourceDesc,
				0x801,
				0
			);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x37e,
				("loadt->lpVtbl->Lock(loadt, 0, &loadddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK, NULL)")
			);
		}
		bitmap_mode_or_error_line = 9;
	}
	vfs_LoadBmpBuffer(bitmap_path, (char*) sourceDesc[9], (char*) rgb, bitmap_mode_or_error_line);
	if ((source_width_or_mip_count != mainDesc[2]) || (source_height_or_temporary_surface != mainDesc[2])) {
		resizeDesc[3] = mainDesc[3];
		resizeDesc[2] = mainDesc[2];
		resizeDesc[26] = 0x840;
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(*(int**) &dd_DD) + 0x18))(
			(*(int**) &dd_DD),
			resizeDesc,
			&source_height_or_temporary_surface,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x388,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &dest, &stretcht, NULL)")
			);
		}
		dd_SetSurfaceStringTag(source_height_or_temporary_surface, ("stretcht"), 0);
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*source_height_or_temporary_surface + 100))(
				source_height_or_temporary_surface,
				0,
				resizeDesc,
				0x821,
				0
			);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x38a,
				("stretcht->lpVtbl->Lock(stretcht, 0, &dest, DDLOCK_WAIT | DDLOCK_NOSYSLOCK | DDLOCK_WRITEONLY, NULL)")
			);
		}
		d3_ScaleSurface(resizeDesc, sourceDesc);
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*source_surface + 0x80))(source_surface, 0);
		if (d3d_LastResult) {
			d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x38c, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
		}
		release_interface = *(unsigned int(__stdcall**)(int*))(*source_surface + 8);
		dd_ComResult = (*release_interface)(source_surface);
		source_surface = source_height_or_temporary_surface;
		source_width_or_mip_count = (int*) 0x7c;
		{
			int n7;
			char* src3;
			char* dst5;
			n7 = (int) (sizeof(sourceDesc));
			src3 = (char*) resizeDesc;
			dst5 = (char*) sourceDesc;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst5);
				const char* copy_src_ = (const char*) (src3);
				int copy_len_ = (int) (n7);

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
				mov edi, dst5        ; edi = destination
				mov esi, src3        ; esi = source
				mov ebx, n7          ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L7         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L7:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
	}
	d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*source_surface + 0x80))(source_surface, 0);
	if (d3d_LastResult) {
		d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x391, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
	}
	surface_format_or_extent = surface_output_or_tag_delta;
	surface_slot_or_extent = (int*) mainDesc[2];
	if (mainDesc[2] <= mainDesc[3]) {
		surface_slot_or_extent = (int*) mainDesc[3];
	}
	if ((int*) ((unsigned int) surface_slot_or_extent >> ((unsigned char) mipmap_limit_or_level_local & 0x1f)) >=
		(d3d_MinMipSize)) {
		mipmap_level_count = (mipmap_limit_or_level_local & 0xff) + 1;
	apply_mipmap_level_count:
		source_width_or_mip_count = (int*) mipmap_level_count;
		if (2 <= mipmap_level_count) {
			mainDesc[26] |= 0x400008;
			mainDesc[1] |= 0x20000;
			mainDesc[6] = mipmap_level_count;
		}
	}
	else {
		surface_slot_or_extent = (int*) mainDesc[2];
		if (mainDesc[2] <= mainDesc[3]) {
			surface_slot_or_extent = (int*) mainDesc[3];
		}
		source_width_or_mip_count = NULL;
		if ((d3d_MinMipSize) <= surface_slot_or_extent) {
			do {
				surface_slot_or_extent = (int*) ((int) surface_slot_or_extent >> 1);
				mipmap_level_count = (int) source_width_or_mip_count + 1;
				source_width_or_mip_count = (int*) mipmap_level_count;
			} while ((d3d_MinMipSize) <= surface_slot_or_extent);
			goto apply_mipmap_level_count;
		}
		mipmap_level_count = 0;
	}
	mainDesc[27] = 0x10;
	d3d_LastResult = (**(int(__stdcall**)(int*, void*, int*, unsigned int))(*(*(int**) &dd_DD) + 0x18))(
		(*(int**) &dd_DD),
		&mainDesc[0],
		surface_output_or_tag_delta,
		0
	);
	if (d3d_LastResult) {
		d3d_LogResultError(
			("D:\\develop\\Units\\d3\\d3_d3d.c"),
			0x3a3,
			("dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, surf, NULL)")
		);
	}
	destination_mip_surface = (int*) *surface_format_or_extent;
	if (!destination_mip_surface) {
		sprintf(error_message, ("Could not load create surface for %s"), bitmap_path);
		ReportMessage(error_message);
		return;
	}
	dd_SetSurfaceStringTag(destination_mip_surface, bitmap_path, 0);
	d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, int*)) * destination_mip_surface)(
		destination_mip_surface,
		((int) dd_IID_IDirect3DTexture2),
		texture_output_or_desc_size
	);
	if (d3d_LastResult) {
		d3d_LogResultError(
			("D:\\develop\\Units\\d3\\d3_d3d.c"),
			0x3b0,
			("texture->lpVtbl->QueryInterface(texture, &IID_IDirect3DTexture2, (LPVOID *)surftext)")
		);
	}
	surface_format_or_extent = pixel_format_or_resize_desc;
	palette_index = 0;
	palette_green_cursor = ((unsigned int*) (rgb + 1));
	while (palette_index < 0x100) {
		palette_red = ((unsigned char*) palette_green_cursor)[-1];
		rgba[palette_index * 4 + 1] = *(unsigned char*) palette_green_cursor;
		rgba[palette_index * 4] = palette_red;
		rgba[palette_index * 4 + 3] = 0xff;
		rgba[palette_index * 4 + 2] = ((unsigned char*) palette_green_cursor)[1];
		palette_index += 1;
		palette_green_cursor = (unsigned int*) ((int) palette_green_cursor + 3);
	}
	rgba[3] = 0;
	if ((9 <= (unsigned int) pixel_format_or_resize_desc[3]) ||
		(!(*(unsigned char*) &pixel_format_or_resize_desc[1] & 0x20))) {
		key[0] = ((unsigned int) rgb[0] << 8 | (*(unsigned int*) (rgb + 1)) & 0xff) << 8 |
				 (*(unsigned int*) (rgb + 1)) >> 8 & 0xff;
		key[1] = key[0];
	}
	else {
		palette = NULL;
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, void*, unsigned int))(*(*(int**) &dd_DD) + 0x14))(
				(*(int**) &dd_DD),
				0x444,
				rgba,
				&palette,
				0
			);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x3bd,
				("dd_DD->lpVtbl->CreatePalette(dd_DD, DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_ALPHA, adw, &Palette, "
				 "NULL)")
			);
		}
		d3d_LastResult =
			(**(int(__stdcall**)(int*, int*))(*destination_mip_surface + 0x7c))(destination_mip_surface, palette);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x3be,
				("texture->lpVtbl->SetPalette(texture, Palette)")
			);
		}
		release_interface = *(unsigned int(__stdcall**)(int*))(*palette + 8);
		dd_ComResult = (*release_interface)(palette);
		palette = NULL;
	}
	d3d_LastResult =
		(**(int(__stdcall**)(int*, unsigned int, void*))(*source_surface + 0x74))(source_surface, 8, &key[0]);
	if (d3d_LastResult) {
		d3d_LogResultError(
			("D:\\develop\\Units\\d3\\d3_d3d.c"),
			0x3c7,
			("loadt->lpVtbl->SetColorKey(loadt, DDCKEY_SRCBLT, &ddk)")
		);
	}
	if (*(unsigned char*) &surface_format_or_extent[1] & 4) {
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, int*, unsigned int, unsigned int, unsigned int))(*destination_mip_surface + 0x14))(
				destination_mip_surface,
				0,
				source_surface,
				0,
				0x1000000,
				0
			);
		if (!d3d_LastResult) {
			goto build_attached_mipmaps;
		}
		error_operation = ("texture->lpVtbl->Blt(texture, NULL, loadt, NULL, DDBLT_WAIT, NULL)");
		bitmap_mode_or_error_line = 0x3ca;
	}
	else {
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*destination_mip_surface + 0x74))(
			destination_mip_surface,
			8,
			&key[0]
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x3cd,
				("texture->lpVtbl->SetColorKey(texture, DDCKEY_SRCBLT, &ddk)")
			);
		}
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*source_surface + 100))(
				source_surface,
				0,
				sourceDesc,
				0x811,
				0
			);
		if ((d3d_LastResult) &&
			(d3d_LogResultError(
				 ("D:\\develop\\Units\\d3\\d3_d3d.c"),
				 0x3ce,
				 ("loadt->lpVtbl->Lock(loadt, NULL, &loadddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK | DDLOCK_READONLY, NULL)")
			 ),
			 d3d_LastResult)) {
			goto build_attached_mipmaps;
		}
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*destination_mip_surface + 100))(
				destination_mip_surface,
				0,
				&mainDesc[0],
				0x821,
				0
			);
		if ((!d3d_LastResult) || (d3d_LogResultError(
									  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
									  0x3d1,
									  ("texture->lpVtbl->Lock(texture, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK | "
									   "DDLOCK_WRITEONLY, NULL)")
								  ),
								  !d3d_LastResult)) {
			d3_ConvertSurfaceFormat(&mainDesc[0], 0, sourceDesc, rgba);
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int))(*destination_mip_surface + 0x80))(destination_mip_surface, 0);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3d5,
					("texture->lpVtbl->Unlock(texture, NULL)")
				);
			}
		}
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*source_surface + 0x80))(source_surface, 0);
		if (!d3d_LastResult) {
			goto build_attached_mipmaps;
		}
		error_operation = ("loadt->lpVtbl->Unlock(loadt, NULL)");
		bitmap_mode_or_error_line = 0x3d7;
	}
	d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), bitmap_mode_or_error_line, error_operation);
build_attached_mipmaps:
	if (2 <= mipmap_level_count) {
		attached_surface_caps[0] = 0x401000;
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*))(*destination_mip_surface + 0x30))(
			destination_mip_surface,
			attached_surface_caps,
			&destination_mip_surface
		);
		if ((!d3d_LastResult) || (d3d_LogResultError(
									  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
									  0x3e0,
									  ("texture->lpVtbl->GetAttachedSurface(texture, &ddscaps2, &texture)")
								  ),
								  !d3d_LastResult)) {
			(**(void(__stdcall**)(int*))(*destination_mip_surface + 8))(destination_mip_surface);
		}
		mipmap_limit_or_level_local = 1;
		if (2 <= mipmap_level_count) {
			surface_output_or_tag_delta = (int*) ((int) mipmap_surface_tag - (int) bitmap_path);
			pixel_format_or_resize_desc = resizeDesc;
			last_mipmap_level = (int*) (mipmap_level_count + -1);
			texture_output_or_desc_size = (int*) 0x7c;
			surface_format_or_extent = surface_output_or_tag_delta;
			while (1) {
				_itoa(mipmap_limit_or_level_local, mipmap_level_text, 10);
				strcpy((char*) mipmap_surface_tag, bitmap_path);
				*(unsigned short*) ((char*) mipmap_surface_tag + strlen((char*) mipmap_surface_tag)) =
					*(unsigned short*) "_";
				strcat((char*) mipmap_surface_tag, mipmap_level_text);
				dd_SetSurfaceStringTag(destination_mip_surface, (char*) mipmap_surface_tag, 0);
				mipmap_level = mipmap_limit_or_level_local;
				{
					int n2;
					char* src2;
					char* dst2;
					n2 = (int) (sizeof(nextDesc));
					src2 = (char*) resizeDesc;
					dst2 = (char*) nextDesc;
#ifdef NOASM
					{
						char* copy_dst_ = (char*) (dst2);
						const char* copy_src_ = (const char*) (src2);
						int copy_len_ = (int) (n2);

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
						mov edi, dst2        ; edi = destination
						mov esi, src2        ; esi = source
						mov ebx, n2          ; ebx = byte count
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
				nextDesc[3] = (unsigned int) sourceDesc[3] >> ((unsigned char) mipmap_limit_or_level_local & 0x1f);
				nextDesc[2] = (unsigned int) sourceDesc[2] >> ((unsigned char) mipmap_limit_or_level_local & 0x1f);
				nextDesc[26] = 0x840;
				d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(*(int**) &dd_DD) + 0x18))(
					(*(int**) &dd_DD),
					nextDesc,
					&source_height_or_temporary_surface,
					0
				);
				if (d3d_LastResult) {
					d3d_LogResultError(
						("D:\\develop\\Units\\d3\\d3_d3d.c"),
						0x3f5,
						("dd_DD->lpVtbl->CreateSurface(dd_DD, &tempddsd, &tempt, NULL)")
					);
				}
				dd_SetSurfaceStringTag(source_height_or_temporary_surface, ("tempt(mipmap)"), 0);
				d3d_LastResult =
					(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*source_surface + 100))(
						source_surface,
						0,
						sourceDesc,
						0x811,
						0
					);
				if ((!d3d_LastResult) || (d3d_LogResultError(
											  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
											  0x3f8,
											  ("loadt->lpVtbl->Lock(loadt, NULL, &loadddsd, DDLOCK_WAIT | "
											   "DDLOCK_NOSYSLOCK | DDLOCK_READONLY, NULL)")
										  ),
										  !d3d_LastResult)) {
					d3d_LastResult =
						(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*source_height_or_temporary_surface + 100))(
							source_height_or_temporary_surface,
							0,
							nextDesc,
							0x821,
							0
						);
					if ((!d3d_LastResult) || (d3d_LogResultError(
												  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
												  0x3fb,
												  ("tempt->lpVtbl->Lock(tempt, NULL, &tempddsd, DDLOCK_WAIT | "
												   "DDLOCK_NOSYSLOCK | DDLOCK_WRITEONLY, NULL)")
											  ),
											  !d3d_LastResult)) {
						d3_ScaleSurface(nextDesc, sourceDesc);
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int))(*source_height_or_temporary_surface + 0x80))(
								source_height_or_temporary_surface,
								0
							);
						if (d3d_LastResult) {
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								0x3ff,
								("tempt->lpVtbl->Unlock(tempt, NULL)")
							);
						}
					}
					d3d_LastResult =
						(**(int(__stdcall**)(int*, unsigned int))(*source_surface + 0x80))(source_surface, 0);
					if (d3d_LastResult) {
						d3d_LogResultError(
							("D:\\develop\\Units\\d3\\d3_d3d.c"),
							0x401,
							("loadt->lpVtbl->Unlock(loadt, NULL)")
						);
					}
				}
				d3d_LastResult =
					(**(int(__stdcall**)(int*, unsigned int, void*))(*source_height_or_temporary_surface + 0x74))(
						source_height_or_temporary_surface,
						8,
						&key[0]
					);
				if (d3d_LastResult) {
					d3d_LogResultError(
						("D:\\develop\\Units\\d3\\d3_d3d.c"),
						0x403,
						("tempt->lpVtbl->SetColorKey(tempt, DDCKEY_SRCBLT, &ddk)")
					);
				}
				if ((mainDesc + 18)[2]) {
					d3d_LastResult =
						(**(int(__stdcall**)(int*, unsigned int, int*, unsigned int, unsigned int, unsigned int))(*destination_mip_surface + 0x14))(
							destination_mip_surface,
							0,
							source_height_or_temporary_surface,
							0,
							0x1000000,
							0
						);
					if (d3d_LastResult) {
						error_operation = ("texture->lpVtbl->Blt(texture, NULL, tempt, NULL, DDBLT_WAIT, NULL)");
						bitmap_mode_or_error_line = 0x405;
						d3d_LogResultError(
							("D:\\develop\\Units\\d3\\d3_d3d.c"),
							bitmap_mode_or_error_line,
							error_operation
						);
					}
				}
				else {
					d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*destination_mip_surface + 0x74))(
						destination_mip_surface,
						8,
						&key[0]
					);
					if (d3d_LastResult) {
						d3d_LogResultError(
							("D:\\develop\\Units\\d3\\d3_d3d.c"),
							0x408,
							("texture->lpVtbl->SetColorKey(texture, DDCKEY_SRCBLT, &ddk)")
						);
					}
					d3d_LastResult =
						(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*destination_mip_surface + 100))(
							destination_mip_surface,
							0,
							&mainDesc[0],
							0x821,
							0
						);
					if ((!d3d_LastResult) || (d3d_LogResultError(
												  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
												  0x409,
												  ("texture->lpVtbl->Lock(texture, NULL, &ddsd, DDLOCK_WAIT | "
												   "DDLOCK_NOSYSLOCK | DDLOCK_WRITEONLY, NULL)")
											  ),
											  !d3d_LastResult)) {
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*source_height_or_temporary_surface + 100))(
								source_height_or_temporary_surface,
								0,
								nextDesc,
								0x811,
								0
							);
						if ((!d3d_LastResult) || (d3d_LogResultError(
													  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
													  0x40c,
													  ("tempt->lpVtbl->Lock(tempt, NULL, &tempddsd, DDLOCK_WAIT | "
													   "DDLOCK_NOSYSLOCK | DDLOCK_READONLY, NULL)")
												  ),
												  !d3d_LastResult)) {
							d3_ConvertSurfaceFormat(&mainDesc[0], 0, nextDesc, rgba);
							d3d_LastResult =
								(**(int(__stdcall**)(int*, unsigned int))(*source_height_or_temporary_surface + 0x80))(
									source_height_or_temporary_surface,
									0
								);
							if (d3d_LastResult) {
								d3d_LogResultError(
									("D:\\develop\\Units\\d3\\d3_d3d.c"),
									0x410,
									("tempt->lpVtbl->Unlock(tempt, NULL)")
								);
							}
						}
						d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*destination_mip_surface + 0x80))(
							destination_mip_surface,
							0
						);
						if (d3d_LastResult) {
							error_operation = ("texture->lpVtbl->Unlock(texture, NULL)");
							bitmap_mode_or_error_line = 0x412;
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								bitmap_mode_or_error_line,
								error_operation
							);
						}
					}
				}
				release_interface = *(unsigned int(__stdcall**)(int*))(*source_height_or_temporary_surface + 8);
				dd_ComResult = (*release_interface)(source_height_or_temporary_surface);
				source_height_or_temporary_surface = NULL;
				if ((int) mipmap_level < (int) last_mipmap_level) {
					attached_surface_caps[0] = 0x401000;
					d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*))(*destination_mip_surface + 0x30))(
						destination_mip_surface,
						attached_surface_caps,
						&destination_mip_surface
					);
					if ((!d3d_LastResult) || (d3d_LogResultError(
												  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
												  0x41e,
												  ("texture->lpVtbl->GetAttachedSurface(texture, &ddscaps2, &texture)")
											  ),
											  !d3d_LastResult)) {
						(**(void(__stdcall**)(int*))(*destination_mip_surface + 8))(destination_mip_surface);
					}
				}
				mipmap_limit_or_level_local = mipmap_level + 1;
				if ((int) source_width_or_mip_count <= (int) mipmap_limit_or_level_local) {
					break;
				}
				surface_format_or_extent = surface_output_or_tag_delta;
			}
		}
	}
	release_interface = *(unsigned int(__stdcall**)(int*))(*source_surface + 8);
	dd_ComResult = (*release_interface)(source_surface);
}

/* Inferred name; applies an RGB palette and color key throughout a mip chain. */
/* ADDRESS: GOLD 0x00438180 */
/* ADDRESS: GOLDDE 0x00438180 */
void d3d_SetTexturePaletteAndColorKey(unsigned int* desc, void* surface, unsigned int count, unsigned char* rgb)
{
	unsigned int localDesc[31];
	unsigned char rgba[1024];
	unsigned int key[2];
	unsigned int caps[4];
	unsigned int i;
	void* palette;
	void* dd;

	key[0] = 0;
	key[1] = 0;
	if (surface == 0) {
		return;
	}
	if (desc == 0) {
		localDesc[0] = 124;
		d3d_LastResult = ((int(__stdcall*)(void*, unsigned int*)) TEX_VTBL(surface)[22])(surface, localDesc);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x441,
				"surf->lpVtbl->GetSurfaceDesc(surf, &ddsd_back)"
			);
		}
		desc = localDesc;
	}
	if (count != 0 && desc[21] <= 8 && (desc[19] & 0x20) != 0) {
		{
			int n;
			char* dst;
			n = (int) (sizeof(rgba));
			dst = (char*) rgba;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst);
				int fill_len_ = (int) (n);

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
		for (i = 0; i < count; ++i) {
			rgba[i * 4 + 3] = 255;
			rgba[i * 4] = rgb[i * 3];
			rgba[i * 4 + 1] = rgb[i * 3 + 1];
			rgba[i * 4 + 2] = rgb[i * 3 + 2];
		}
		dd = dd_DD;
		rgba[3] = 0;
		d3d_LastResult =
			((int(__stdcall*)(void*, int, void*, void**, int)) TEX_VTBL(dd)[5])(dd, 0x444, rgba, &palette, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x452,
				"dd_DD->lpVtbl->CreatePalette(dd_DD, DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_ALPHA, adw, &Palette, "
				"NULL)"
			);
		}
		d3d_LastResult = ((int(__stdcall*)(void*, void*)) TEX_VTBL(surface)[31])(surface, palette);
		if (d3d_LastResult != 0) {
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x453, "surf->lpVtbl->SetPalette(surf, Palette)");
		}
		dd_ComResult = ((int(__stdcall*)(void*)) TEX_VTBL(palette)[2])(palette);
	}
	while (surface != 0) {
		d3d_LastResult = ((int(__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x45c,
				"surf->lpVtbl->SetColorKey(surf, DDCKEY_SRCBLT, NULL)"
			);
		}
		if (desc[21] <= 8 && (desc[19] & 0x20) != 0) {
			if (count != 0) {
				d3d_LastResult = ((int(__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, key);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\d3\\d3_d3d.c",
						0x460,
						"surf->lpVtbl->SetColorKey(surf, DDCKEY_SRCBLT, &ddk)"
					);
				}
			}
		}
		else {
			key[0] = 0;
			key[1] = 0;
			d3d_LastResult = ((int(__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, key);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x466,
					"surf->lpVtbl->SetColorKey(surf, DDCKEY_SRCBLT, &ddk)"
				);
			}
		}
		caps[0] = 0x401000;
		if (((int(__stdcall*)(void*, unsigned int*, void**)) TEX_VTBL(surface)[12])(surface, caps, &surface) != 0) {
			break;
		}
		((int(__stdcall*)(void*)) TEX_VTBL(surface)[2])(surface);
	}
}

/* Inferred name; creates a square DirectDraw texture with optional mip levels. */
/* ADDRESS: GOLD 0x004383d0 */
/* ADDRESS: GOLDDE 0x004383d0 */
void d3d_CreateSquareTexture(
	unsigned int size,
	unsigned int* format,
	void** surface,
	void** texture,
	unsigned int paletteCount,
	unsigned char* rgb,
	unsigned int requestedLevels
)
{
	unsigned int desc[31];
	unsigned int dimension;
	int levels;
	int remaining;
	void* dd;

	if (*surface != 0) {
		dd_ComResult = ((int(__stdcall*)(void*)) TEX_VTBL(*surface)[2])(*surface);
		*surface = 0;
	}
	if (*texture != 0) {
		dd_ComResult = ((int(__stdcall*)(void*)) TEX_VTBL(*texture)[2])(*texture);
		*texture = 0;
	}
	if (d3d_HasMultitexture == 0) {
		requestedLevels &= 0xffffff00;
	}
	if ((format[1] & 4) != 0) {
		ReportMessage("Bad dynamic pixel format...");
	}
	{
		int n;
		char* dst;
		n = (int) (sizeof(desc));
		dst = (char*) desc;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
	desc[0] = 124;
	if (size > *(unsigned int*) ((char*) d3d_UsedCard + 0x318)) {
		desc[2] = desc[3] = *(unsigned int*) ((char*) d3d_UsedCard + 0x318);
	}
	else if (size < *(unsigned int*) ((char*) d3d_UsedCard + 0x310)) {
		desc[2] = desc[3] = *(unsigned int*) ((char*) d3d_UsedCard + 0x310);
	}
	else {
		desc[2] = size;
		desc[3] = size;
	}
	desc[1] = 0x1007;
	memcpy(desc + 18, format, 32);
	desc[26] = 0x1000;
	dimension = desc[2] > desc[3] ? desc[2] : desc[3];
	levels = requestedLevels & 255;
	if ((int) (dimension >> (levels)) > 0) {
		++levels;
	}
	else {
		remaining = (desc[2] > desc[3] ? desc[2] : desc[3]);
		levels = 0;
		while (remaining > 0) {
			remaining >>= 1;
			++levels;
		}
	}
	if (levels > 1) {
		desc[26] = 0x401008;
		desc[1] = 0x21007;
		desc[6] = levels;
		desc[27] = 0x10;
	}
	else {
		desc[27] = 0x14;
	}
	dd = dd_DD;
	d3d_LastResult = ((int(__stdcall*)(void*, unsigned int*, void**, int)) TEX_VTBL(dd)[6])(dd, desc, surface, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4b8,
			"dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, surf, NULL)"
		);
	}
	dd_SetSurfaceStringTag(*surface, "texture(createtexture(dyn))", 0);
	d3d_SetTexturePaletteAndColorKey(desc, *surface, paletteCount, rgb);
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void**))
						  TEX_VTBL(*surface)[0])(*surface, (void*) dd_IID_IDirect3DTexture2, texture);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4bb,
			"(*surf)->lpVtbl->QueryInterface(*surf, &IID_IDirect3DTexture2, (LPVOID *) surftext)"
		);
	}
}

typedef int(__stdcall* D3D_BEGIN_METHOD)(void*);
typedef int(__stdcall* D3D_STATE_METHOD)(void*, int, int);

extern void* g_633418;
extern int g_fe79a0;
extern unsigned char g_63342e;
extern unsigned char g_5f9448;
extern unsigned char g_633432;

/* ADDRESS: GOLD 0x004385a0 */
/* ADDRESS: GOLDDE 0x004385a0 */
void d3d_BeginScene(unsigned char fog, int color, unsigned char light)
{
	void* device;
	int result;
	int state;

	device = g_633418;
	result = ((D3D_BEGIN_METHOD) (*(int**) device)[9])(device);
	g_14661a4 = result;
	if (result != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x4cb, "d3d_Device->lpVtbl->BeginScene(d3d_Device)");
	}

	device = g_633418;
	result = ((D3D_STATE_METHOD) (*(int**) device)[38])(device, 0, 0);
	g_14661a4 = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4cc,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, NULL)"
		);
	}

	device = g_633418;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x18, 0xbf);
	g_14661a4 = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4cd,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAREF, 0xbf)"
		);
	}

	device = g_633418;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x19, 5);
	g_14661a4 = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4ce,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_GREATER)"
		);
	}

	if (fog) {
		device = g_633418;
		result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x22, color);
		g_14661a4 = result;
		if (result != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x4d1,
				"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGCOLOR, fogcol)"
			);
		}
	}

	device = g_633418;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x1c, fog);
	g_14661a4 = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d2,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, fog)"
		);
	}

	device = g_633418;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 7, light ? g_fe79a0 : 0);
	g_14661a4 = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d4,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, zbuffer ? d3d_UsedCard.info.zmode "
			": D3DZB_FALSE)"
		);
	}

	state = light && !g_63342e;
	device = g_633418;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0xe, state);
	g_14661a4 = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d5,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, zbuffer && !d3d_balpha)"
		);
	}

	g_5f9448 = light;
	g_633432 = fog;
}

/* ADDRESS: GOLD 0x00438780 */
/* ADDRESS: GOLDDE 0x00438780 */
void d3d_EndScene(void)
{
	int result;
	void* device;

	device = d3d_Device;
	result = ((int(__stdcall*)(void*))(*(void***) device)[10])(device);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x4f0, "d3d_Device->lpVtbl->EndScene(d3d_Device)");
	}
}

unsigned char _dpad_fc28f4[151852];

#if defined(REBREW_GOLD)
typedef int(__stdcall* D3D_BLEND_METHOD)(void*, unsigned int, unsigned int);
#define SET_BLEND_STATE(state, value, line, expression)                                                                \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_BLEND_METHOD) (*(void***) d3d_Device)[22])(d3d_Device, (state), (value));               \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", (line), (char*) (expression));                      \
	} while (0)

/* Inferred name: preserves Gold's cached blending and alpha-test transitions. */
/* ADDRESS: GOLD 0x004387b0 */
/* ADDRESS: GOLDDE 0x004387b0 */
void d3d_SetBlendAndAlphaState(char blend, char additive, unsigned int test)
{
	unsigned char key;
	int enabled;

	key = test;
	if (blend || additive) {
		if (d3d_balpha == 0) {
			SET_BLEND_STATE(
				0x2f,
				0x10,
				0x505,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZBIAS, 16)")
			);
			if (d3d_BlendDisablesZWrite) {
				SET_BLEND_STATE(
					0xe,
					0,
					0x507,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, FALSE)")
				);
			}
			SET_BLEND_STATE(
				0x1b,
				1,
				0x508,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE)")
			);
			if (*(unsigned char*) ((char*) d3d_UsedCard + 0x30d) & 8) {
				SET_BLEND_STATE(
					0x21,
					1,
					0x50a,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_STIPPLEDALPHA, TRUE)")
				);
			}
			d3d_balpha = 1;
		}
		if (additive) {
			if (d3d_AdditiveBlend == 0) {
				SET_BLEND_STATE(
					0x14,
					*(unsigned int*) ((char*) d3d_UsedCard + 0x32c),
					0x50f,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, "
						   "d3d_UsedCard.info.glow_destblend)")
				);
				SET_BLEND_STATE(
					0x13,
					*(unsigned int*) ((char*) d3d_UsedCard + 0x330),
					0x510,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, "
						   "d3d_UsedCard.info.glow_srcblend)")
				);
				if (d3d_AlternateBlend) {
					SET_BLEND_STATE(
						0x1c,
						0,
						0x512,
						((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, FALSE)")
					);
				}
				d3d_AdditiveBlend = 1;
			}
		}
		else {
			SET_BLEND_STATE(
				0x14,
				*(unsigned int*) ((char*) d3d_UsedCard + 0x324),
				0x517,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, "
					   "d3d_UsedCard.info.trans_destblend)")
			);
			SET_BLEND_STATE(
				0x13,
				*(unsigned int*) ((char*) d3d_UsedCard + 0x328),
				0x518,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, "
					   "d3d_UsedCard.info.trans_srcblend)")
			);
			if (d3d_AlternateBlend) {
				SET_BLEND_STATE(
					0x1c,
					1,
					0x51a,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, TRUE)")
				);
			}
			d3d_AdditiveBlend = 0;
		}
	}
	else if (d3d_balpha != 0) {
		SET_BLEND_STATE(
			0x2f,
			0,
			0x520,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZBIAS, 0)")
		);
		if (d3d_BlendDisablesZWrite) {
			SET_BLEND_STATE(
				0xe,
				1,
				0x522,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, TRUE)")
			);
		}
		SET_BLEND_STATE(
			0x1b,
			0,
			0x523,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHABLENDENABLE, FALSE)")
		);
		if (*(unsigned char*) ((char*) d3d_UsedCard + 0x30d) & 8) {
			SET_BLEND_STATE(
				0x21,
				0,
				0x525,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_STIPPLEDALPHA, FALSE)")
			);
		}
		SET_BLEND_STATE(
			0x14,
			1,
			0x526,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_ZERO)")
		);
		SET_BLEND_STATE(
			0x13,
			2,
			0x527,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE)")
		);
		d3d_balpha = 0;
		d3d_AdditiveBlend = 0;
	}
	if (key != d3d_ColorKeyMode) {
		SET_BLEND_STATE(
			0x29,
			key,
			0x52c,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_COLORKEYENABLE, colorkey)")
		);
		d3d_ColorKeyMode = key;
	}
	enabled = key != 0 && d3d_balpha == 0;
	if (enabled != d3d_ColorKeyEnabled) {
		SET_BLEND_STATE(
			0xf,
			key != 0 && d3d_balpha == 0,
			0x531,
			((
				int
			) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHATESTENABLE, colorkey && !d3d_balpha)")
		);
		if (key != 0) {
			unsigned char blending;

			blending = d3d_balpha;
			d3d_ColorKeyEnabled = 1;
			if (blending != 0) {
				d3d_ColorKeyEnabled = 0;
			}
		}
		else {
			d3d_ColorKeyEnabled = 0;
		}
	}
}
#undef SET_BLEND_STATE
#endif
