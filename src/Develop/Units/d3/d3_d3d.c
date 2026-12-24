/* The Direct3D device: DirectX 7 in 1.06, DirectX 8 in the Transform and Lighting version. The two
 * versions share no function, but their variables follow the same plan. */
/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/Units/d3/d3_d3d.h"
#include <string.h>
#include <stdio.h>
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_d3_dialog.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_formats.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
#include <stdlib.h>
#include <windows.h>
/* clang-format on */

#ifdef REBREW_GOLD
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
#define SET_BLEND_STATE(state, value, line, expression)                                                                \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_BLEND_METHOD) (*(void***) d3d_Device)[22])(d3d_Device, (state), (value));               \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", (line), (char*) (expression));                      \
	} while (0)
#define TEX_VTBL(t) (*(int**) (t))

/* Same 16-byte GUID view as d3_ParseGuid.c. */
typedef struct {
	unsigned long d1;
	unsigned short d2;
	unsigned short d3;
	unsigned char d4[8];
} Guid;

typedef struct Vec4Words {
	int a;
	int b;
	int c;
	int d;
} Vec4Words;

typedef int(__stdcall* ObjFn)(void*, int, Vec4Words*, int, int, float, int);

typedef int(__stdcall* D3D_OPTION_STATE)(void*, unsigned int, unsigned int);

typedef int(__stdcall* D3D_OPTION_STAGE)(void*, unsigned int, unsigned int, unsigned int);

/* D3DVIEWPORT2 (DirectX 6), SIZE 0x2c. */
typedef struct D3D_VIEWPORT2 {
	unsigned int size;
	unsigned int x;
	unsigned int y;
	unsigned int width;
	unsigned int height;
	float clipX;
	float clipY;
	float clipWidth;
	float clipHeight;
	float minZ;
	float maxZ;
} D3D_VIEWPORT2;

typedef int(__stdcall* D3D_SET_VIEWPORT2)(void*, D3D_VIEWPORT2*);

typedef int(__stdcall* D3D_SET_TRANSFORM)(void*, int, float (*)[4]);

typedef int(__stdcall* D3D_BEGIN_METHOD)(void*);

typedef int(__stdcall* D3D_STATE_METHOD)(void*, int, int);

typedef int(__stdcall* D3D_BLEND_METHOD)(void*, unsigned int, unsigned int);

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
char d3_ParseGuid(const char*, Guid*);
int io_ReadRegistryString(HKEY, const char*, char*);
#else
struct D3D_DEV_CTX;

struct D3D_DEV_CTX_VTBL {
	char pad0[0x94];
	long(__stdcall* SetTransform)(struct D3D_DEV_CTX*, int, const float*);
	char pad98[0xa0 - 0x98];
	long(__stdcall* SetViewport)(struct D3D_DEV_CTX*, const void*);
};

struct D3D_DEV_CTX {
	struct D3D_DEV_CTX_VTBL* vtbl;
};

struct D3D_VIEWPORT8 {
	unsigned long x;
	unsigned long y;
	unsigned long width;
	unsigned long height;
	float min_z;
	float max_z;
};

typedef int(__stdcall* Fn3)(void* self, int a, int b);

struct D3DTexture8Com;

/* SIZE 0xc */
struct D3DTexture8ComVtbl {
	long(__stdcall* QueryInterface)(struct D3DTexture8Com*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct D3DTexture8Com*);
	unsigned long(__stdcall* Release)(struct D3DTexture8Com*);
};

/* SIZE 0x4 */
struct D3DTexture8Com {
	struct D3DTexture8ComVtbl* vtbl;
};

typedef int(__stdcall* D3_TEXTURE_RELEASE_FN)(void* self);

typedef long(__stdcall* D3_SCENE_METHOD_FN)(D3D_DEVICE_VIEW*);

typedef long(__stdcall* D3_TEXTURE_SET_FN)(D3D_DEVICE_VIEW*, int, int);

typedef int(__stdcall* Fn1)(void* self);

typedef int(__stdcall* Fn4)(void* self, int a, int b, int c);

float* __stdcall D3DXMatrixPerspectiveFovLH(float*, float, float, float, float);
void __stdcall D3DXFilterTexture(void*, int, int, int);
extern unsigned long d3_LastReleaseRefCount;
int vfs_ReadData(char* buf, int size, int count, char* stream);
long __stdcall D3DXCreateTextureFromFileInMemoryEx(
	void*,
	void*,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned long,
	int,
	int,
	unsigned long,
	unsigned long,
	unsigned long,
	void*,
	void*,
	struct D3DTexture8Com**
);
long __stdcall D3DXCreateTexture(
	void* device,
	int width,
	int height,
	int mip_levels,
	int usage,
	int format,
	int pool,
	void** texture_out
);
void io_WriteRegistryDword(int, const char*, int);
int io_ReadRegistryString(int h, const char* name, char* out);
int _strcmpi(const char* a, const char* b);
#endif

/* The smallest edge of a mip level; the Transform and Lighting version no longer uses it. */
/* ADDRESS: GOLD 0x005f942c */
unsigned int d3d_MinMipSize = 4;
#ifdef REBREW_GOLD
/* Viewport last sent to the device. */
float d3d_ViewportWidth = -1.0f;
float d3d_ViewportHeight = -1.0f;
float d3d_ViewportX = -1.0f;
float d3d_ViewportY = -1.0f;
float d3d_ViewportNearClip = -1.0f;
float d3d_ViewportFarClip = -1.0f;
/* Set while a scene writes depth; blending then turns depth writes off. */
unsigned char d3d_BlendDisablesZWrite = 1;
void* d3d_VertexBuffer = 0;
void* d3d_D3D = 0;
void* d3d_Device = 0;
void* d3d_Viewport = 0;
void* d3d_ZBuffer = 0;
#else
/* Viewport and projection last sent to the device. */
float d3_CachedViewportWidth = -1.0f;
float d3_CachedViewportHeight = -1.0f;
float d3_CachedViewportX = -1.0f;
float d3_CachedViewportY = -1.0f;
float d3_CachedProjZNear = -1.0f;
float d3_CachedProjZFar = -1.0f;
float d3_CachedProjFov = -1.0f;
float d3_CachedProjAspect = -1.0f;
char d3_LightingEnabled = 1;
#endif
/* No function of any client names these 8 bytes; type, number and names are unknown. */
int d3d_Unused1 = 0;
int d3d_Unused2 = 0;
unsigned char d3_TextureMipSkip = 0;
unsigned char d3_WBufferEnabled = 0;
/* Render state last sent to the device. */
#ifdef REBREW_GOLD
unsigned char d3d_balpha = 0;
unsigned char d3d_AdditiveBlend = 0;
unsigned char d3d_ColorKeyMode = 0;
unsigned char d3d_ColorKeyEnabled = 0;
unsigned char d3d_AlternateBlend = 0;
unsigned char d3d_OptionsCached = 0;
unsigned char d3d_HasMultitexture = 0;
int d3d_ZBufferMemoryCaps;
D3D_TEX_FORMATS d3d_UsedZBufferFormat;
D3D_RENDER_OPTIONS d3d_AppliedOptions;
DD_DEVICE d3d_UsedCard;
D3D_TEX_FORMATS d3d_UsedTexFormat;
D3D_TL_VERTEX d3d_PrecacheBuffer[3];
#else
char d3_RenderAmbientOnly = 0;
unsigned char d3_AdditiveBlendActive = 0;
unsigned char d3_AlphaTestActive = 0;
unsigned char d3_ScenePassFogActive = 0;
unsigned char d3_CullDisabled = 0;
unsigned char d3_SphereEnvMapActive = 0;
char d3_ReflectionPassActive = 0;
unsigned char d3_AnisotropicFilterEnabled = 0;
D3_DISPLAY_CONFIG d3_RenderQualityFlags;
float d3_CachedMaterialAlpha;
int d3_CachedMaterialColor;
char d3_D3DViewport[sizeof(struct D3D_VIEWPORT8)];
float d3_ProjectionMatrix[16];
char d3_CachedMaterialFlags;
#endif

#ifdef REBREW_GOLD
/* Inferred inline helpers of d3d_SelectTexturePixelFormat. */
__inline static int d3d_BitsDistance(unsigned int bits, unsigned int wanted)
{
	int difference = bits - wanted;

	return abs(difference);
}

__inline static unsigned int d3d_SumMasks(unsigned int red, unsigned int green, unsigned int blue)
{
	return red + green + blue;
}

__inline static void d3d_CountMaskBits(unsigned int mask, unsigned char* count)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (mask & 1) {
			(*count)++;
		}
		mask >>= 1;
	}
}

/* Inferred name: native Direct3D pixel-format enumeration callback (RET 8). */
/* ADDRESS: GOLD 0x004359f0 */
/* ADDRESS: GOLDDE 0x004359f0 */
int __stdcall d3d_SelectTexturePixelFormat(D3D_PIXEL_FORMAT* format, D3D_TEX_FORMATS* selection)
{
	unsigned int bits = format->bits;
	unsigned char redBits = 0;
	unsigned char greenBits = 0;
	unsigned char blueBits = 0;

	if (!selection->fourcc_found && (format->flags & 4) && selection->fourcc != 0 &&
		format->fourcc == selection->fourcc) {
		selection->fourcc_found = 1;
		selection->bits = format->bits;
		{
			int bytes = sizeof *format;
			char* dst = (char*) &selection->format;

#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = bytes;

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
				mov ebx, bytes       ; ebx = byte count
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
	if ((format->flags & 3) || bits < 8) {
		return 1;
	}
	if (bits == 8 && !(format->flags & 0x20)) {
		return 1;
	}
	if (bits > 8 && !(format->flags & 0x40)) {
		return 1;
	}
	if (!selection->fourcc_found &&
		(selection->format.bits == 0 ||
		 (bits >= selection->bits &&
		  d3d_BitsDistance(bits, selection->bits) < d3d_BitsDistance(selection->format.bits, selection->bits)) ||
		 (bits == selection->format.bits &&
		  d3d_SumMasks(format->red_mask, format->green_mask, format->blue_mask) >
			  d3d_SumMasks(selection->format.red_mask, selection->format.green_mask, selection->format.blue_mask)))) {
		{
			int bytes = sizeof *format;
			char* dst = (char*) &selection->format;

#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = bytes;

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
				mov ebx, bytes       ; ebx = byte count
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
	d3d_CountMaskBits(format->red_mask, &redBits);
	d3d_CountMaskBits(format->green_mask, &greenBits);
	d3d_CountMaskBits(format->blue_mask, &blueBits);
	if (selection->alpha_format.bits == 0 ||
		(bits >= selection->alpha_bits && d3d_BitsDistance(bits, selection->alpha_bits) <
											  d3d_BitsDistance(selection->alpha_format.bits, selection->alpha_bits)) ||
		(bits == selection->alpha_format.bits &&
		 d3d_SumMasks(format->red_mask, format->green_mask, format->blue_mask) > d3d_SumMasks(
																					 selection->alpha_format.red_mask,
																					 selection->alpha_format.green_mask,
																					 selection->alpha_format.blue_mask
																				 ) &&
		 !d3d_UsedTexFormat.alpha_matches_screen)) {
		if (redBits == dd_RedBits && greenBits == dd_GreenBits && blueBits == dd_BlueBits) {
			d3d_UsedTexFormat.alpha_matches_screen = 1;
		}
		{
			int bytes = sizeof *format;
			char* dst = (char*) &selection->alpha_format;

#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = bytes;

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
				mov ebx, bytes       ; ebx = byte count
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

/* Inferred name: enumerates and publishes the selected texture pixel formats. */
/* ADDRESS: GOLD 0x00435c50 */
/* ADDRESS: GOLDDE 0x00435c50 */
void d3d_ChooseTextureFormats(unsigned int bits, unsigned int fourCC, unsigned int secondaryBits)
{
	{
		int bytes = sizeof d3d_UsedTexFormat;

#ifdef NOASM
		{
			char* fill_dst_ = (char*) &d3d_UsedTexFormat;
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
			mov edi, offset d3d_UsedTexFormat ; edi = destination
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
	d3d_UsedTexFormat.bits = bits;
	d3d_UsedTexFormat.fourcc = fourCC;
	d3d_UsedTexFormat.alpha_bits = secondaryBits;
	d3d_UsedTexFormat.fourcc_found = 0;
	d3d_UsedTexFormat.alpha_matches_screen = 0;
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void*))(
		*(void***) d3d_Device
	)[8])(d3d_Device, (void*) d3d_SelectTexturePixelFormat, &d3d_UsedTexFormat);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0xc3,
			"d3d_Device->lpVtbl->EnumTextureFormats(d3d_Device, d3d_EnumTextureFormatsCallback, &d3d_UsedTexFormat)"
		);
	}
	if (d3d_UsedTexFormat.fourcc != 0 && !d3d_UsedTexFormat.fourcc_found) {
		d3d_UsedTexFormat.fourcc = 0;
	}
	d3d_UsedTexFormat.bits = d3d_UsedTexFormat.format.bits;
	if (d3d_UsedTexFormat.fourcc == 0x31545844) { /* DXT1 */
		d3d_UsedTexFormat.bits = 4;
	}
	d3d_UsedTexFormat.alpha_bits = d3d_UsedTexFormat.alpha_format.bits;
	d3d_UsedTexFormat.same_format = d3d_UsedTexFormat.format.bits == d3d_UsedTexFormat.alpha_format.bits &&
									d3d_UsedTexFormat.format.red_mask == d3d_UsedTexFormat.alpha_format.red_mask &&
									d3d_UsedTexFormat.format.green_mask == d3d_UsedTexFormat.alpha_format.green_mask &&
									d3d_UsedTexFormat.format.blue_mask == d3d_UsedTexFormat.alpha_format.blue_mask;
}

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
	d3d_LastResult =
		((int(__stdcall*)(void*, const void*, void**))(*(void***) object)[0])(object, &IID_IDirect3D3, &d3d_D3D);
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
	for (selected = 0; selected < dd_DeviceCount; ++selected) {
		if (!dd_Devices[selected].info.software) {
			break;
		}
	}
	if (selected >= dd_DeviceCount) {
		selected = 0;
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
						if (memcmp(&guid, &dd_Devices[i].guid, 16) == 0) {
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
			dd_ShowDeviceSelectionDialog(bits, dialogOption, owner, 1, (int) d3d_D3D);
			prompted = 1;
		}
	}
	{
		int bytes = sizeof d3d_UsedCard;
		char* src = (char*) &dd_Devices[selected];

#ifdef NOASM
		{
			char* copy_dst_ = (char*) &d3d_UsedCard;
			const char* copy_src_ = src;
			int copy_len_ = bytes;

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
			mov edi, offset d3d_UsedCard ; edi = destination
			mov esi, src         ; esi = source
			mov ebx, bytes       ; ebx = byte count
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
	d3d_HasMultitexture = d3d_UsedCard.info.mipfilter > 1;
	d3d_ZBufferMemoryCaps = d3d_UsedCard.info.software ? 0x800 : 0x6000;
	return 1;
}

/* ADDRESS: GOLD 0x00435fb0 */
/* ADDRESS: GOLDDE 0x00435fb0 */
void d3_ClearViewport(void)
{
	int mr[4];
	unsigned char first;
	unsigned char second;
	unsigned int flags;

	first = dd_BackBufferPresented;
	second = dd_BackBufferCleared;
	if (first != 0 && second != 0) {
		return;
	}

	flags = 0;
	if (d3d_ZBuffer != 0 && first == 0) {
		flags = 2;
	}
	if (dd_BackBuffer != 0 && second == 0) {
		flags |= 1;
	}

	if (flags != 0) {
		mr[0] = d3_ViewportRect[0];
		mr[1] = d3_ViewportRect[1];
		mr[2] = d3_ViewportRect[2];
		mr[3] = d3_ViewportRect[3];

		if ((d3d_LastResult = ((int(__stdcall*)(void*, int, int*, int, int, float, int))(
				 *(void***) d3d_Viewport
			 )[20])(d3d_Viewport, 1, mr, flags, d3_FogColor, 1.0f, 0)) != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x145,
				"d3d_Viewport->lpVtbl->Clear2(d3d_Viewport, 1, &mr, fl, d3_fog_color.col, 1.0f, 0)"
			);
		}
	}

	dd_BackBufferCleared = 1;
	dd_BackBufferPresented = 1;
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

/* Inferred name: creates Gold's depth surface, device and current viewport. */
/* ADDRESS: GOLD 0x00436160 */
/* ADDRESS: GOLDDE 0x00436160 */
char d3d_CreateRenderDevice(unsigned int bits, unsigned int fourCC, unsigned int secondaryBits, int depthBits)
{
	unsigned int desc[31];
	void* object;
	int i;

	d3_WBufferEnabled = 0;
	d3d_MinMipSize = 4;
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
	if (d3d_UsedCard.info.zBuffer) {
		d3d_UsedZBufferFormat.bits = depthBits;
		object = d3d_D3D;
		d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, void*))(
			*(void***) object
		)[10])(object, &d3d_UsedCard.guid, (void*) d3d_SelectDepthPixelFormat, &d3d_UsedZBufferFormat);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x18d,
				"d3d_D3D->lpVtbl->EnumZBufferFormats(d3d_D3D, &d3d_UsedCard.Guid, d3d_EnumZBufferFormatsCallback, "
				"(void *) &d3d_UsedZBufferFormat)"
			);
		}
		{
			int n = sizeof desc;
			char* dst = (char*) desc;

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
		desc[1] = 0x1007;
		desc[26] = d3d_ZBufferMemoryCaps | 0x20000;
		desc[3] = d3_ScreenWidth;
		desc[2] = d3_ScreenHeight;
		{
			int n2 = sizeof(D3D_PIXEL_FORMAT);
			char* dst2 = (char*) &desc[18];

#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst2);
				const char* copy_src_ = (const char*) &d3d_UsedZBufferFormat.format;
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
				mov esi, offset d3d_UsedZBufferFormat + 8 ; esi = source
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
		d3d_LastResult =
			((int(__stdcall*)(void*, void*, void**, void*))(*(void***) object)[6])(object, desc, &d3d_ZBuffer, 0);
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
	)[8])(object, &d3d_UsedCard.guid, dd_BackBuffer, &d3d_Device, 0);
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
	d3d_LastResult = ((int(__stdcall*)(void*, void**, void*))(*(void***) object)[6])(object, &d3d_Viewport, 0);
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
	for (i = 0; i < 3; ++i) {
		d3d_PrecacheBuffer[i].x = (float) i;
		d3d_PrecacheBuffer[i].y = (float) i;
		d3d_PrecacheBuffer[i].z = 0.0f;
		d3d_PrecacheBuffer[i].rhw = 1.0f;
		d3d_PrecacheBuffer[i].color = 0xffffffff;
		d3d_PrecacheBuffer[i].u = (float) i;
		d3d_PrecacheBuffer[i].v = (float) i;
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

/* Inferred name: initializes or updates the native 12-byte render-option cache. */
/* ADDRESS: GOLD 0x00436560 */
/* ADDRESS: GOLDDE 0x00436560 */
void d3d_ApplyRenderOptions(D3D_RENDER_OPTIONS* options)
{
	int level;

	if (d3d_OptionsCached) {
		OPTION_STATE(
			7,
			d3d_UsedCard.info.zmode,
			0x203,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)")
		);
		if (d3d_AppliedOptions.fillmode != options->fillmode) {
			OPTION_STATE(
				8,
				options->fillmode,
				0x205,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FILLMODE, c->fillmode)")
			);
		}
		if (d3d_AppliedOptions.mipfilter != options->mipfilter) {
			level = d3d_UsedCard.info.mipfilter;
			if (options->mipfilter < level) {
				level = options->mipfilter;
			}
			OPTION_STAGE(
				0x12,
				level,
				0x20c,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MIPFILTER, mipfilter)")
			);
		}
		if (d3d_AppliedOptions.perspective != options->perspective) {
			if (d3d_UsedCard.info.perspective && options->perspective) {
				OPTION_STATE(
					4,
					1,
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
		if (d3d_AppliedOptions.linear != options->linear && d3d_UsedCard.info.linear) {
			if (options->linear) {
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
					1,
					0x220,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_POINT)")
				);
				OPTION_STAGE(
					0x11,
					1,
					0x221,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_POINT)")
				);
			}
		}
		if (d3d_AppliedOptions.antialias != options->antialias && d3d_UsedCard.info.antialias) {
			if (options->antialias) {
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
		if (options->dither != d3d_AppliedOptions.dither && d3d_UsedCard.info.dither) {
			OPTION_STATE(
				0x1a,
				options->dither,
				0x22e,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DITHERENABLE, c->dither)")
			);
		}
		if (options->subpixel != d3d_AppliedOptions.subpixel && d3d_UsedCard.info.subpixel) {
			OPTION_STATE(
				0x1f,
				options->subpixel,
				0x231,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SUBPIXEL, c->subpixel)")
			);
		}
		{
			int bytes = sizeof d3d_AppliedOptions;

#ifdef NOASM
			{
				char* copy_dst_ = (char*) &d3d_AppliedOptions;
				const char* copy_src_ = (const char*) options;
				int copy_len_ = bytes;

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
				mov edi, offset d3d_AppliedOptions ; edi = destination
				mov esi, options     ; esi = source
				mov ebx, bytes       ; ebx = byte count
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
	else {
		OPTION_STATE(
			7,
			d3d_UsedCard.info.zmode,
			0x238,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)")
		);
		OPTION_STATE(
			0x17,
			4,
			0x239,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL)")
		);
		OPTION_STATE(
			0x16,
			1,
			0x23a,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE)")
		);
		OPTION_STAGE(
			1,
			4,
			0x23b,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE)")
		);
		OPTION_STATE(
			8,
			options->fillmode,
			0x23c,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FILLMODE, c->fillmode)")
		);
		OPTION_STAGE(
			1,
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
		if (d3d_UsedCard.info.perspective && options->perspective) {
			OPTION_STATE(
				4,
				1,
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
		level = d3d_UsedCard.info.mipfilter;
		if (options->mipfilter < level) {
			level = options->mipfilter;
		}
		OPTION_STAGE(
			0x12,
			level,
			0x250,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MIPFILTER, mipfilter)")
		);
		if (d3d_UsedCard.info.linear && options->linear) {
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
				1,
				0x259,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_POINT)")
			);
			OPTION_STAGE(
				0x10,
				1,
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
		if (options->antialias && d3d_UsedCard.info.antialias) {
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
		if (options->dither && d3d_UsedCard.info.dither) {
			OPTION_STATE(
				0x1a,
				1,
				0x266,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DITHERENABLE, TRUE)")
			);
		}
		if (options->subpixel && d3d_UsedCard.info.subpixel) {
			OPTION_STATE(
				0x1f,
				options->subpixel,
				0x269,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SUBPIXEL, c->subpixel)")
			);
		}
		d3d_OptionsCached = 1;
		{
			int bytes = sizeof d3d_AppliedOptions;

#ifdef NOASM
			{
				char* copy_dst_ = (char*) &d3d_AppliedOptions;
				const char* copy_src_ = (const char*) options;
				int copy_len_ = bytes;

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
				mov edi, offset d3d_AppliedOptions ; edi = destination
				mov esi, options     ; esi = source
				mov ebx, bytes       ; ebx = byte count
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
}

/* Inferred name: updates the native viewport and cached projection transforms. */
/* ADDRESS: GOLD 0x00436de0 */
/* ADDRESS: GOLDDE 0x00436de0 */
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip)
{
	if (d3d_Device == 0 || d3d_Viewport == 0) {
		return;
	}
	if (width != d3d_ViewportWidth || height != d3d_ViewportHeight || x != d3d_ViewportX || y != d3d_ViewportY) {
		D3D_VIEWPORT2 viewport;

		{
			int bytes = sizeof viewport;
			char* dst = (char*) &viewport;

#ifdef NOASM
			{
				char* fill_dst_ = dst;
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
		viewport.size = sizeof viewport;
		viewport.x = x;
		viewport.y = y;
		viewport.width = width;
		viewport.height = height;
		viewport.clipX = -1.0f;
		viewport.clipY = height / width;
		viewport.clipWidth = 2.0f;
		viewport.clipHeight = viewport.clipY * 2.0f;
		viewport.minZ = 0.0f;
		viewport.maxZ = 1.0f;
		d3d_LastResult = ((D3D_SET_VIEWPORT2) (*(void***) d3d_Viewport)[17])(d3d_Viewport, &viewport);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x294,
				"d3d_Viewport->lpVtbl->SetViewport2(d3d_Viewport, &viewData)"
			);
		}
		d3d_ViewportWidth = width;
		d3d_ViewportHeight = height;
		d3d_ViewportX = x;
		d3d_ViewportY = y;
	}
	if (nearClip != d3d_ViewportNearClip || farClip != d3d_ViewportFarClip) {
		float matrix[4][4];

		{
			int bytes = sizeof matrix;
			char* dst = (char*) matrix;

#ifdef NOASM
			{
				char* fill_dst_ = dst;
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
		matrix[0][0] = matrix[1][1] = matrix[2][2] = matrix[3][3] = 1.0f;
		d3d_LastResult = ((D3D_SET_TRANSFORM) (*(void***) d3d_Device)[25])(d3d_Device, 1, matrix);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2a1,
				"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_WORLD, &mat)"
			);
		}
		d3d_LastResult = ((D3D_SET_TRANSFORM) (*(void***) d3d_Device)[25])(d3d_Device, 2, matrix);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2a2,
				"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_VIEW, &mat)"
			);
		}
		matrix[2][2] = nearClip / (farClip - nearClip) + 1.0f;
		matrix[2][3] = 1.0f;
		matrix[3][3] = nearClip;
		d3d_LastResult = ((D3D_SET_TRANSFORM) (*(void***) d3d_Device)[25])(d3d_Device, 3, matrix);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2a6,
				"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_PROJECTION, &mat)"
			);
		}
		d3d_ViewportNearClip = nearClip;
		d3d_ViewportFarClip = farClip;
	}
}

/* ADDRESS: GOLD 0x00437060 */
/* ADDRESS: GOLDDE 0x00437060 */
void d3_SetZEnable(unsigned char mode)
{
	if (d3d_Device != 0 && d3d_ZBuffer != 0 && d3d_UsedCard.info.wBuffer && mode != d3_WBufferEnabled) {
		d3d_UsedCard.info.zmode = (mode != 0) + 1;
		d3d_LastResult =
			((int(__stdcall*)(void*, int, int))(*(int**) d3d_Device)[0x58 / 4])(d3d_Device, 7, d3d_UsedCard.info.zmode);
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

/* ADDRESS: GOLD 0x004371d0 */
/* ADDRESS: GOLDDE 0x004371d0 */
void d3_BuildTextureMipMaps(void* tex, unsigned int* back)
{
	unsigned int ddsd_back[31];
	unsigned int ddsd2[31];
	unsigned int caps[4];
	void* tex2;
	unsigned char locked;
	locked = 0;
	if (tex == 0) {
		return;
	}
	caps[0] = 0x401000;
	if (((int(__stdcall*)(void*, unsigned int*, void**)) TEX_VTBL(tex)[12])(tex, caps, &tex2) != 0) {
		return;
	}
	if (back == 0) {
		{
			int back_local;
			char* x8;
			back_local = 0x7c;
			x8 = (char*) ddsd_back;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (x8);
				int fill_len_ = (int) (back_local);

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
		}
		ddsd_back[0] = 0x7c;
		d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(tex)[25])(tex, 0, ddsd_back, 1, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x30e,
				"tex->lpVtbl->Lock(tex, 0, &ddsd_back, DDLOCK_WAIT, NULL)"
			);
		}
		back = ddsd_back;
		locked = 1;
	}
	{
		int x8;
		char* xc;
		x8 = 0x7c;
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
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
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
	}
	ddsd2[0] = 0x7c;
	d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(tex2)[25])(tex2, 0, ddsd2, 1, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x316,
			"tex2->lpVtbl->Lock(tex2, 0, &ddsd2, DDLOCK_WAIT, NULL)"
		);
	}
	d3_ScaleSurface(ddsd2, back);
	d3_BuildTextureMipMaps(tex2, ddsd2);
	d3d_LastResult = ((int(__stdcall*)(void*, int)) TEX_VTBL(tex2)[32])(tex2, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x31b, "tex2->lpVtbl->Unlock(tex2, NULL)");
	}
	if (locked) {
		d3d_LastResult = ((int(__stdcall*)(void*, int)) TEX_VTBL(tex)[32])(tex, 0);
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
	unsigned char mipmap_limit_or_level,
	unsigned int width,
	unsigned int height
)
{
	unsigned int extent;
	int remaining_extent;
	int palette_index;
	int mipmap_level_count;
	int mipmap_level;
	unsigned char rgba[1024];
	unsigned char rgb[768];
	unsigned int sourceDesc[31];
	unsigned int nextDesc[31];
	unsigned int resizeDesc[31];
	/* Grouped so the main descriptor, caps and level text stay adjacent in the frame. */
	struct {
		unsigned int mainDesc[31];
		unsigned int attached_surface_caps[4];
		char mipmap_level_text[12];
	} mip;
	int* texture;
	int* palette;
	unsigned int key[2];
	int* loadt;

	key[0] = 0;
	key[1] = 0;
	loadt = NULL;
	if (d3d_HasMultitexture == 0) {
		mipmap_limit_or_level = 0;
	}
	if (*surface_output_or_tag_delta != 0) {
		int* old_surface = (int*) *surface_output_or_tag_delta;

		dd_ComResult = (**(int(__stdcall**)(int*))(*old_surface + 8))(old_surface);
		*surface_output_or_tag_delta = 0;
	}
	if (*texture_output_or_desc_size != 0) {
		int* old_texture = (int*) *texture_output_or_desc_size;

		dd_ComResult = (**(int(__stdcall**)(int*))(*old_texture + 8))(old_texture);
		*texture_output_or_desc_size = 0;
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
		n5 = (int) (sizeof(mip.mainDesc));
		dst_mainDesc = (char*) mip.mainDesc;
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
	mip.mainDesc[0] = 0x7c;
	mip.mainDesc[26] = 0x1000;
	memcpy(mip.mainDesc + 18, pixel_format_or_resize_desc, 32);
	mip.mainDesc[1] = 0x1007;
	extent = width >> (*(unsigned int*) &d3_TextureMipSkip & 0xff);
	if (extent > d3d_UsedCard.info.maxTextureWidth) {
		mip.mainDesc[3] = d3d_UsedCard.info.maxTextureWidth;
	}
	else {
		mip.mainDesc[3] = d3d_UsedCard.info.minTextureWidth;
		if (extent >= d3d_UsedCard.info.minTextureWidth) {
			mip.mainDesc[3] = extent;
		}
	}
	extent = height >> (*(unsigned int*) &d3_TextureMipSkip & 0xff);
	if (extent > d3d_UsedCard.info.maxTextureHeight) {
		mip.mainDesc[2] = d3d_UsedCard.info.maxTextureHeight;
	}
	else {
		mip.mainDesc[2] = d3d_UsedCard.info.minTextureHeight;
		if (extent >= d3d_UsedCard.info.minTextureHeight) {
			mip.mainDesc[2] = extent;
		}
	}
	if (pixel_format_or_resize_desc[1] & 0x20) {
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
		sourceDesc[0] = 0x7c;
		sourceDesc[1] = 0x1007;
		sourceDesc[2] = height;
		sourceDesc[26] = 0x840;
		sourceDesc[3] = width;
		sourceDesc[18] = 0x20;
		sourceDesc[19] = 0x60;
		sourceDesc[21] = 8;
		{
			int n;
			char* src;
			char* dst;
			n = (int) (sizeof(resizeDesc));
			src = (char*) sourceDesc;
			dst = (char*) resizeDesc;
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
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
			dd_DD,
			sourceDesc,
			&loadt,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x368,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &loadddsd, &loadt, NULL)")
			);
		}
		dd_SetSurfaceStringTag(loadt, ("loadt8"), 0);
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
			loadt,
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
		vfs_LoadBmpBuffer(bitmap_path, (char*) sourceDesc[9], (char*) rgb, 7);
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
		sourceDesc[2] = height;
		sourceDesc[3] = width;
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
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
			dd_DD,
			sourceDesc,
			&loadt,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x37c,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &loadddsd, &loadt, NULL)")
			);
		}
		dd_SetSurfaceStringTag(loadt, ("loadt24"), 0);
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
			loadt,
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
		vfs_LoadBmpBuffer(bitmap_path, (char*) sourceDesc[9], (char*) rgb, 9);
	}
	if (width != mip.mainDesc[2] || height != mip.mainDesc[2]) {
		resizeDesc[2] = mip.mainDesc[2];
		resizeDesc[3] = mip.mainDesc[3];
		resizeDesc[26] = 0x840;
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
			dd_DD,
			resizeDesc,
			&(*(int**) &height),
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x388,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &dest, &stretcht, NULL)")
			);
		}
		dd_SetSurfaceStringTag((*(int**) &height), ("stretcht"), 0);
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*(*(int**) &height) + 100))(
				(*(int**) &height),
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
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
		if (d3d_LastResult) {
			d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x38c, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
		}
		dd_ComResult = (**(int(__stdcall**)(int*))(*loadt + 8))(loadt);
		loadt = (*(int**) &height);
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
	d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
	if (d3d_LastResult) {
		d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x391, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
	}
	if (((mip.mainDesc[2] > mip.mainDesc[3] ? mip.mainDesc[2] : mip.mainDesc[3]) >> mipmap_limit_or_level) >=
		d3d_MinMipSize) {
		mipmap_level_count = mipmap_limit_or_level + 1;
	}
	else {
		remaining_extent = mip.mainDesc[2] > mip.mainDesc[3] ? mip.mainDesc[2] : mip.mainDesc[3];
		mipmap_level_count = 0;
		while (remaining_extent >= d3d_MinMipSize) {
			remaining_extent >>= 1;
			mipmap_level_count++;
		}
	}
	if (mipmap_level_count > 1) {
		mip.mainDesc[26] |= 0x400008;
		mip.mainDesc[1] |= 0x20000;
		mip.mainDesc[6] = mipmap_level_count;
	}
	mip.mainDesc[27] = 0x10;
	d3d_LastResult = (**(int(__stdcall**)(int*, void*, int*, unsigned int))(*(int*) dd_DD + 0x18))(
		dd_DD,
		&mip.mainDesc[0],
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
	/* The two text buffers belong to this block: their scope decides the frame slots. */
	{
		char error_message[512];
		char mipmap_surface_tag[512];

		if (*surface_output_or_tag_delta == 0) {
			sprintf(error_message, ("Could not load create surface for %s"), bitmap_path);
			ReportMessage(error_message);
			return;
		}
		texture = (int*) *surface_output_or_tag_delta;
		dd_SetSurfaceStringTag(texture, bitmap_path, 0);
		d3d_LastResult =
			(**(int(__stdcall**)(int*, const GUID*, int*)) *
			 texture)(texture, &IID_IDirect3DTexture2, texture_output_or_desc_size);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x3b0,
				("texture->lpVtbl->QueryInterface(texture, &IID_IDirect3DTexture2, (LPVOID *)surftext)")
			);
		}
		for (palette_index = 0; palette_index < 256; ++palette_index) {
			rgba[palette_index * 4 + 3] = 255;
			rgba[palette_index * 4] = rgb[palette_index * 3];
			rgba[palette_index * 4 + 1] = rgb[palette_index * 3 + 1];
			rgba[palette_index * 4 + 2] = rgb[palette_index * 3 + 2];
		}
		rgba[3] = 0;
		if ((unsigned int) pixel_format_or_resize_desc[3] <= 8 && (pixel_format_or_resize_desc[1] & 0x20)) {
			palette = NULL;
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, void*, void*, unsigned int))(*(int*) dd_DD + 0x14))(
					dd_DD,
					0x444,
					rgba,
					&palette,
					0
				);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3bd,
					("dd_DD->lpVtbl->CreatePalette(dd_DD, DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_ALPHA, adw, "
					 "&Palette, "
					 "NULL)")
				);
			}
			d3d_LastResult = (**(int(__stdcall**)(int*, int*))(*texture + 0x7c))(texture, palette);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3be,
					("texture->lpVtbl->SetPalette(texture, Palette)")
				);
			}
			dd_ComResult = (**(int(__stdcall**)(int*))(*palette + 8))(palette);
			palette = NULL;
		}
		else {
			key[0] = (((rgb[0] << 8) | rgb[1]) << 8) | rgb[2];
			key[1] = key[0];
		}
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*loadt + 0x74))(loadt, 8, &key[0]);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x3c7,
				("loadt->lpVtbl->SetColorKey(loadt, DDCKEY_SRCBLT, &ddk)")
			);
		}
		if (pixel_format_or_resize_desc[1] & 4) {
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, int*, unsigned int, unsigned int, unsigned int))(*texture + 0x14))(
					texture,
					0,
					loadt,
					0,
					0x1000000,
					0
				);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3ca,
					("texture->lpVtbl->Blt(texture, NULL, loadt, NULL, DDBLT_WAIT, NULL)")
				);
			}
		}
		else {
			d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*texture + 0x74))(texture, 8, &key[0]);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3cd,
					("texture->lpVtbl->SetColorKey(texture, DDCKEY_SRCBLT, &ddk)")
				);
			}
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
					loadt,
					0,
					sourceDesc,
					0x811,
					0
				);
			if ((d3d_LastResult) && (d3d_LogResultError(
										 ("D:\\develop\\Units\\d3\\d3_d3d.c"),
										 0x3ce,
										 ("loadt->lpVtbl->Lock(loadt, NULL, &loadddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK "
										  "| DDLOCK_READONLY, NULL)")
									 ),
									 d3d_LastResult)) {
				goto build_attached_mipmaps;
			}
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*texture + 100))(
					texture,
					0,
					&mip.mainDesc[0],
					0x821,
					0
				);
			if ((!d3d_LastResult) ||
				(d3d_LogResultError(
					 ("D:\\develop\\Units\\d3\\d3_d3d.c"),
					 0x3d1,
					 ("texture->lpVtbl->Lock(texture, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK | "
					  "DDLOCK_WRITEONLY, NULL)")
				 ),
				 !d3d_LastResult)) {
				d3_ConvertSurfaceFormat(&mip.mainDesc[0], 0, sourceDesc, rgba);
				d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*texture + 0x80))(texture, 0);
				if (d3d_LastResult) {
					d3d_LogResultError(
						("D:\\develop\\Units\\d3\\d3_d3d.c"),
						0x3d5,
						("texture->lpVtbl->Unlock(texture, NULL)")
					);
				}
			}
			d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
			if (d3d_LastResult) {
				d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x3d7, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
			}
		}
	build_attached_mipmaps:
		if (mipmap_level_count > 1) {
			mip.attached_surface_caps[0] = 0x401000;
			d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*))(*texture + 0x30))(
				texture,
				mip.attached_surface_caps,
				&texture
			);
			if ((!d3d_LastResult) || (d3d_LogResultError(
										  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
										  0x3e0,
										  ("texture->lpVtbl->GetAttachedSurface(texture, &ddscaps2, &texture)")
									  ),
									  !d3d_LastResult)) {
				(**(void(__stdcall**)(int*))(*texture + 8))(texture);
			}
			{
				for (mipmap_level = 1; mipmap_level < mipmap_level_count; mipmap_level++) {
					_itoa(mipmap_level, mip.mipmap_level_text, 10);
					strcpy(mipmap_surface_tag, bitmap_path);
					strcat(mipmap_surface_tag, "_");
					strcat(mipmap_surface_tag, mip.mipmap_level_text);
					dd_SetSurfaceStringTag(texture, mipmap_surface_tag, 0);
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
					nextDesc[3] = sourceDesc[3] >> mipmap_level;
					nextDesc[2] = sourceDesc[2] >> mipmap_level;
					nextDesc[26] = 0x840;
					d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
						dd_DD,
						nextDesc,
						&(*(int**) &height),
						0
					);
					if (d3d_LastResult) {
						d3d_LogResultError(
							("D:\\develop\\Units\\d3\\d3_d3d.c"),
							0x3f5,
							("dd_DD->lpVtbl->CreateSurface(dd_DD, &tempddsd, &tempt, NULL)")
						);
					}
					dd_SetSurfaceStringTag((*(int**) &height), ("tempt(mipmap)"), 0);
					d3d_LastResult =
						(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
							loadt,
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
							(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*(*(int**) &height) + 100))(
								(*(int**) &height),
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
							d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*(*(int**) &height) + 0x80))(
								(*(int**) &height),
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
						d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
						if (d3d_LastResult) {
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								0x401,
								("loadt->lpVtbl->Unlock(loadt, NULL)")
							);
						}
					}
					d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*(*(int**) &height) + 0x74))(
						(*(int**) &height),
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
					if ((mip.mainDesc + 18)[2]) {
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, int*, unsigned int, unsigned int, unsigned int))(*texture + 0x14))(
								texture,
								0,
								(*(int**) &height),
								0,
								0x1000000,
								0
							);
						if (d3d_LastResult) {
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								0x405,
								("texture->lpVtbl->Blt(texture, NULL, tempt, NULL, DDBLT_WAIT, NULL)")
							);
						}
					}
					else {
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, void*))(*texture + 0x74))(texture, 8, &key[0]);
						if (d3d_LastResult) {
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								0x408,
								("texture->lpVtbl->SetColorKey(texture, DDCKEY_SRCBLT, &ddk)")
							);
						}
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*texture + 100))(
								texture,
								0,
								&mip.mainDesc[0],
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
								(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*(*(int**) &height) + 100))(
									(*(int**) &height),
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
								d3_ConvertSurfaceFormat(&mip.mainDesc[0], 0, nextDesc, rgba);
								d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*(*(int**) &height) + 0x80))(
									(*(int**) &height),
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
							d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*texture + 0x80))(texture, 0);
							if (d3d_LastResult) {
								d3d_LogResultError(
									("D:\\develop\\Units\\d3\\d3_d3d.c"),
									0x412,
									("texture->lpVtbl->Unlock(texture, NULL)")
								);
							}
						}
					}
					dd_ComResult = (**(int(__stdcall**)(int*))(*(*(int**) &height) + 8))((*(int**) &height));
					(*(int**) &height) = NULL;
					if (mipmap_level < mipmap_level_count - 1) {
						mip.attached_surface_caps[0] = 0x401000;
						d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*))(*texture + 0x30))(
							texture,
							mip.attached_surface_caps,
							&texture
						);
						if ((!d3d_LastResult) ||
							(d3d_LogResultError(
								 ("D:\\develop\\Units\\d3\\d3_d3d.c"),
								 0x41e,
								 ("texture->lpVtbl->GetAttachedSurface(texture, &ddscaps2, &texture)")
							 ),
							 !d3d_LastResult)) {
							(**(void(__stdcall**)(int*))(*texture + 8))(texture);
						}
					}
				}
			}
		}
		dd_ComResult = (**(int(__stdcall**)(int*))(*loadt + 8))(loadt);
	}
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
		*(unsigned char*) &requestedLevels = 0;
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
	if (size > d3d_UsedCard.info.maxTextureWidth) {
		desc[2] = desc[3] = d3d_UsedCard.info.maxTextureWidth;
	}
	else if (size < d3d_UsedCard.info.minTextureWidth) {
		desc[3] = d3d_UsedCard.info.minTextureWidth;
		desc[2] = d3d_UsedCard.info.minTextureWidth;
	}
	else {
		desc[2] = desc[3] = size;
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
	d3d_LastResult = ((int(__stdcall*)(void*, const GUID*, void**))
						  TEX_VTBL(*surface)[0])(*surface, &IID_IDirect3DTexture2, texture);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4bb,
			"(*surf)->lpVtbl->QueryInterface(*surf, &IID_IDirect3DTexture2, (LPVOID *) surftext)"
		);
	}
}

/* ADDRESS: GOLD 0x004385a0 */
/* ADDRESS: GOLDDE 0x004385a0 */
void d3d_BeginScene(unsigned char fog, int color, unsigned char light)
{
	void* device;
	int result;
	int state;

	device = d3d_Device;
	result = ((D3D_BEGIN_METHOD) (*(int**) device)[9])(device);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x4cb, "d3d_Device->lpVtbl->BeginScene(d3d_Device)");
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[38])(device, 0, 0);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4cc,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, NULL)"
		);
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x18, 0xbf);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4cd,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAREF, 0xbf)"
		);
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x19, 5);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4ce,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_GREATER)"
		);
	}

	if (fog) {
		device = d3d_Device;
		result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x22, color);
		d3d_LastResult = result;
		if (result != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x4d1,
				"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGCOLOR, fogcol)"
			);
		}
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x1c, fog);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d2,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, fog)"
		);
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 7, light ? d3d_UsedCard.info.zmode : 0);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d4,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, zbuffer ? d3d_UsedCard.info.zmode "
			": D3DZB_FALSE)"
		);
	}

	state = light && !d3d_balpha;
	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0xe, state);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d5,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, zbuffer && !d3d_balpha)"
		);
	}

	d3d_BlendDisablesZWrite = light;
	d3d_AlternateBlend = fog;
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
			if (d3d_UsedCard.info.stippleOnly) {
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
					d3d_UsedCard.info.glow_destblend,
					0x50f,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, "
						   "d3d_UsedCard.info.glow_destblend)")
				);
				SET_BLEND_STATE(
					0x13,
					d3d_UsedCard.info.glow_srcblend,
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
				d3d_UsedCard.info.trans_destblend,
				0x517,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, "
					   "d3d_UsedCard.info.trans_destblend)")
			);
			SET_BLEND_STATE(
				0x13,
				d3d_UsedCard.info.trans_srcblend,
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
		if (d3d_UsedCard.info.stippleOnly) {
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

#else

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00436aa0 */
/* ADDRESS: GOLDDETL 0x0042ffc0 */
void d3_ResetRenderStates(unsigned char* flags)
{
	float m[16];
	int copy_size;
	float f;

	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8e, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1a, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8d, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9c, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9d, 1);
	f = 0.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9e, *(int*) &f);
	f = 0.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9f, *(int*) &f);
	f = 1.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0xa0, *(int*) &f);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x30, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8c, 3);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x19, 5);
	if ((flags != 0 && (*flags & 2) != 0) || d3_AnisotropicFilterEnabled != 0) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x10, 2);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x12, 2);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x11, 3);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x15, d3d_CapsMaxAnisotropy);
	}
	else {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x10, 2);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x12, 1);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x11, 2);
	}
	if (flags != 0) {
		d3_AnisotropicFilterEnabled = ((*flags >> 1) & 1);
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 4, 3);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 5, 2);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 6, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 1, 4);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 2, 2);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 3, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1b, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x14, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x13, 2);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0xf, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0xb, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x18, 0);
	d3_RenderAmbientOnly = 0;
	d3_AdditiveBlendActive = 0;
	d3_AlphaTestActive = 0;
	d3_ScenePassFogActive = 0;
	d3_SphereEnvMapActive = 0;
	m[0] = 0.5f;
	m[1] = 0.0f;
	m[2] = 0.0f;
	m[3] = 0.0f;
	m[4] = 0.0f;
	m[5] = 0.5f;
	m[6] = 0.0f;
	m[7] = 0.0f;
	m[8] = 0.0f;
	m[9] = 0.0f;
	m[10] = 1.0f;
	m[11] = 0.0f;
	m[12] = 0.5f;
	m[13] = 0.5f;
	m[14] = 0.0f;
	m[15] = 1.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x10, m);
	if (flags == 0) {
		return;
	}
	copy_size = 8;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (&d3_RenderQualityFlags);
		const char* copy_src_ = (const char*) (flags);
		int copy_len_ = (int) (copy_size);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
     * destination boundary, then dwords, then the tail. Inputs: edi
     * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
     * the compiler saves the ebx, esi and edi it sees used. Asm because the
     * original likely used an inline asm copy macro, and no MSVC 6 memcpy
     * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
    __asm {
        mov edi, offset d3_RenderQualityFlags ; edi = destination
        mov esi, flags                        ; esi = source
        mov ebx, copy_size                    ; ebx = byte count
        lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
        and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx                          ; bytes left after the head
        jle short L436aa0copy                 ; too short for the aligned path: do it all bytewise
        rep movsb                             ; copy one byte at a time
        mov ecx, ebx                          ; ecx = bytes after the head
        and ebx, 3                            ; ebx = tail bytes
        shr ecx, 2                            ; ecx = whole dwords
        rep movsd                             ; copy four bytes at a time
    L436aa0copy:
        add ecx, ebx                          ; ecx = remaining bytes
        rep movsb                             ; copy one byte at a time
    }
	/* clang-format on */
#endif
}
#pragma optimize("", on)

/* Sets the viewport and the perspective projection, skipping whichever of
 * the two did not change since the last call. */
/* ADDRESS: GOLDTL 0x00436df0 */
/* ADDRESS: GOLDDETL 0x00430310 */
void d3_SetViewportAndProjection(
	float fov,
	float aspect,
	float width,
	float height,
	float x,
	float y,
	float znear,
	float zfar
)
{
	struct D3D_DEV_CTX* dev;

	dev = (d3_Direct3DDevice8);
	if (dev == 0) {
		return;
	}
	if (width != d3_CachedViewportWidth || height != d3_CachedViewportHeight || x != d3_CachedViewportX ||
		y != d3_CachedViewportY) {
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->width = width;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->height = height;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->min_z = 0.0f;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->max_z = 1.0f;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->x = x;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->y = y;
		dev->vtbl->SetViewport(dev, d3_D3DViewport);
		d3_CachedViewportWidth = width;
		d3_CachedViewportHeight = height;
		d3_CachedViewportX = x;
		d3_CachedViewportY = y;
	}
	if (fov != d3_CachedProjFov || aspect != d3_CachedProjAspect || znear != d3_CachedProjZNear ||
		zfar != d3_CachedProjZFar) {
		D3DXMatrixPerspectiveFovLH(d3_ProjectionMatrix, fov, aspect, znear, zfar);
		((struct D3D_DEV_CTX*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 3, d3_ProjectionMatrix);
		d3_CachedProjZNear = znear;
		d3_CachedProjZFar = zfar;
		d3_CachedProjAspect = aspect;
		d3_CachedProjFov = fov;
	}
}

/* ADDRESS: GOLDTL 0x00436f70 */
/* ADDRESS: GOLDDETL 0x00430490 */
void d3_SetFogEnabled(char on)
{
	if (((void**) d3_Direct3DDevice8) != 0 && (d3d_CapsRasterCaps & 0x40000) != 0 &&
		on != (*(char*) &d3_WBufferEnabled)) {
		((Fn3) ((void**) *((void**) d3_Direct3DDevice8))[0xc8 / 4])(((void**) d3_Direct3DDevice8), 7, (on != 0) + 1);
		(*(char*) &d3_WBufferEnabled) = on;
	}
}

/* ADDRESS: GOLDTL 0x00436fb0 */
char d3_GetDefaultRenderResult(void)
{
	return 1;
}

/* ADDRESS: GOLDTL 0x00436fc0 */
void d3_ShutdownFinalNoop(void)
{
}

/* ADDRESS: GOLDTL 0x00436fd0 */
/* ADDRESS: GOLDDETL 0x004304d0 */
void d3_FilterTextureMipMaps(void* p)
{
	D3DXFilterTexture(p, 0, -1, -1);
}

/* Loads a texture file through the VFS into a managed Direct3D texture,
 * scaled down by the texture detail shift. */
/* ADDRESS: GOLDTL 0x00436ff0 */
/* ADDRESS: GOLDDETL 0x004304f0 */
void d3_LoadTextureFromFile(
	char* name,
	int format,
	struct D3DTexture8Com** tex,
	unsigned char mips,
	unsigned int width,
	unsigned int height
)
{
	char* buf;
	int size;
	int read;
	void* f;
	char msg[0x100];

	if (*tex != 0) {
		d3_LastReleaseRefCount = (*tex)->vtbl->Release(*tex);
		*tex = 0;
	}
	size = width * height * 4 + 0x1036;
	buf = m_alloc(size, "d3d:LoadTexture");
	f = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (f != 0) {
		read = vfs_ReadData(buf, size, 1, f);
		if (read >= size) {
			sprintf(msg, "Memory size estimate for \"%s\" is too small!", name);
			ReportMessage(msg);
		}
		CloseVfsStream(f);
	}
	D3DXCreateTextureFromFileInMemoryEx(
		d3_Direct3DDevice8,
		buf,
		read,
		width >> (unsigned char) (*(unsigned int*) &d3_TextureMipSkip),
		height >> (unsigned char) (*(unsigned int*) &d3_TextureMipSkip),
		mips,
		0,
		format,
		1,
		0xffffffff,
		0xffffffff,
		0xff000000,
		0,
		0,
		tex
	);
	m_FreeTracked(buf);
}

/* ADDRESS: GOLDTL 0x00437110 */
/* ADDRESS: GOLDDETL 0x00430610 */
int d3_CreateDeviceTexture(
	int edge_length,
	int format,
	int usage,
	void** texture_out,
	unsigned char additional_mip_levels
)
{
	if (*texture_out != 0) {
		(*(int*) &d3_LastReleaseRefCount) = ((D3_TEXTURE_RELEASE_FN) (*(void***) *texture_out)[2])(*texture_out);
		*texture_out = 0;
	}
	return D3DXCreateTexture(
		d3_Direct3DDevice8,
		edge_length,
		edge_length,
		additional_mip_levels + 1,
		usage,
		format,
		~usage & 1,
		texture_out
	);
}

/* ADDRESS: GOLDTL 0x00437160 */
/* ADDRESS: GOLDDETL 0x00430660 */
void d3_BeginScenePass(unsigned char fog, int color, char light)
{
	((D3_SCENE_METHOD_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->unk_00[34])((d3_Direct3DDevice8));
	((D3_TEXTURE_SET_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->before_texture_stage_state[10])((d3_Direct3DDevice8), 0, 0);
	d3_SetScaledMaterial(1.0f, (float*) &(*(char*) &d3_SceneAmbientColor), 0, 0);
	d3_CachedMaterialAlpha = 1.0f;
	d3_CachedMaterialColor = 0;
	d3_CachedMaterialFlags = 0;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1c, fog);
	if (fog) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x22, color);
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		->vtbl->SetRenderState((d3_Direct3DDevice8), 7, light ? ((*(char*) &d3_WBufferEnabled) != 0) + 1 : 0);
	if (light) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState((d3_Direct3DDevice8), 0xe, light && d3_RenderAmbientOnly == 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState((d3_Direct3DDevice8), 0x2f, d3_RenderAmbientOnly ? 0x10 : 0);
	}
	d3_ScenePassFogActive = fog;
	d3_LightingEnabled = light;
}

/* ADDRESS: GOLDTL 0x00437270 */
/* ADDRESS: GOLDDETL 0x00430770 */
void d3_EndScenePass(void)
{
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xc8 / 4])(((void**) d3_Direct3DDevice8), 0x1c, 0);
	(*(char*) &d3_ScenePassFogActive) = 0;
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(((void**) d3_Direct3DDevice8), 0, 0);
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x154 / 4])(((void**) d3_Direct3DDevice8), 0, 0);
	((Fn4) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x14c / 4])(((void**) d3_Direct3DDevice8), 0, 0, 0);
	((Fn1) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x8c / 4])(((void**) d3_Direct3DDevice8));
}

/* ADDRESS: GOLDTL 0x004372d0 */
/* ADDRESS: GOLDDETL 0x004307d0 */
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
)
{
	float f;
	unsigned char b;

	f = (float) alpha * (1.0f / 255.0f);
	if (alpha < 0xff || (flags & 1) != 0) {
		if (d3_RenderAmbientOnly == 0) {
			if (d3_LightingEnabled) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x2f, 0x10);
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xe, 0);
			}
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1b, 1);
			d3_RenderAmbientOnly = 1;
		}
		if ((flags & 1) != 0 && d3_AdditiveBlendActive == 0) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 2);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 2);
			if (d3_ScenePassFogActive) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1c, 0);
			}
			d3_AdditiveBlendActive = 1;
		}
		else if ((flags & 1) == 0) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 6);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 5);
			if (d3_ScenePassFogActive) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1c, 1);
			}
			d3_AdditiveBlendActive = 0;
		}
	}
	else if (d3_RenderAmbientOnly != 0) {
		if (d3_LightingEnabled) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x2f, 0);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xe, 1);
		}
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1b, 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 1);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 2);
		d3_RenderAmbientOnly = 0;
		d3_AdditiveBlendActive = 0;
	}
	if (f != d3_CachedMaterialAlpha || color != d3_CachedMaterialColor) {
		d3_SetScaledMaterial((float) alpha * (1.0f / 255.0f), (float*) &d3_SceneAmbientColor, color, flags & 1);
		d3_CachedMaterialAlpha = f;
		d3_CachedMaterialFlags = flags;
		d3_CachedMaterialColor = color;
	}
	if (test != d3_AlphaTestActive) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xf, test);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 4, test ? 4 : 3);
		d3_AlphaTestActive = test;
	}
	if (test) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState(d3_Direct3DDevice8, 0x18, d3_RenderAmbientOnly ? 0 : 0xbf);
	}
	if (cull != d3_CullDisabled) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState(d3_Direct3DDevice8, 0x16, cull ? 1 : (d3_ReflectionPassActive ? 2 : 3));
		d3_CullDisabled = cull;
	}
	b = (flags >> 1) & 1;
	if (b != d3_SphereEnvMapActive) {
		d3_SphereEnvMapActive = b;
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 0xb, b ? 0x30000 : 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 0x18, d3_SphereEnvMapActive ? 2 : 0);
	}
}

/* Writes the Direct3D display options to the registry. */
/* ADDRESS: GOLDTL 0x004375e0 */
void d3_SaveDisplayOptions(unsigned char flags, int fill, const char* key)
{
	int h;
	char mode[0x100];

	h = io_OpenRegistryKey(key, 2);
	if (h == -1) {
		return;
	}
	io_WriteRegistryDword(h, "d3d_beautiful", (flags >> 1) & 1);
	switch (fill) {
	case 1:
		strcpy(mode, "D3DFILL_POINT");
		break;
	case 2:
		strcpy(mode, "D3DFILL_WIREFRAME");
		break;
	case 3:
		strcpy(mode, "D3DFILL_SOLID");
		break;
	default:
		strcpy(mode, "");
		break;
	}
	io_WriteRegistryString(h, (int) "d3d_fillmode", mode);
	io_WriteRegistryDword(h, "d3_mirrors", flags & 1);
	io_WriteRegistryDword(h, "d3d_shadows", (flags >> 2) & 7);
	io_WriteRegistryDword(h, "d3d_registry_version", 3);
	io_CloseRegistryKey(h);
}

/* Reads the Direct3D display options from the registry over the defaults. */
/* ADDRESS: GOLDTL 0x00437710 */
char d3_LoadDisplayConfigFromRegistry(D3_DISPLAY_CONFIG* cfg, const char* key, D3_DISPLAY_CONFIG* def)
{
	int v;
	int n;
	int h;
	char mode[0x100];

	if (cfg != def) {
		n = sizeof(D3_DISPLAY_CONFIG);
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C fill/copy probes did not emit the prelude
		 * (archived docs/msvc6-allocator.md Finding 19).
		 */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (cfg);
			const char* copy_src_ = (const char*) (def);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, cfg         ; edi = destination
			mov esi, def         ; esi = source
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
	h = io_OpenRegistryKey(key, 1);
	if (h != -1) {
		v = io_ReadRegistryDword(h, (int) "d3d_registry_version");
		if (v != 3) {
			io_CloseRegistryKey(h);
		}
		else {
			if (io_TryReadRegistryDword(h, (int) "d3d_beautiful", &v) != 0) {
				cfg->beautiful = v;
			}
			if (io_ReadRegistryString(h, "d3d_fillmode", mode) != 0) {
				if (_strcmpi(mode, "D3DFILL_POINT") == 0) {
					cfg->fill = 1;
				}
				else if (_strcmpi(mode, "D3DFILL_WIREFRAME") == 0) {
					cfg->fill = 2;
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				else if (_strcmpi(mode, "D3DFILL_SOLID") == 0) {
					cfg->fill = 3;
				}
				else {
					cfg->fill = 3;
				}
			}
			if (io_TryReadRegistryDword(h, (int) "d3_mirrors", &v) != 0) {
				cfg->mirrors = v;
			}
			if (io_TryReadRegistryDword(h, (int) "d3d_shadows", &v) != 0) {
				cfg->shadows = v;
			}
			io_CloseRegistryKey(h);
			return 1;
		}
	}
	return 0;
}
#endif
