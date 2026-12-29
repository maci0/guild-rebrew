/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/d3_object.h"
/* Display adapter and mode records enumerated by d3_EnumerateDisplayAdapters. */
typedef struct {
	int width;
	int height;
	int depth_stencil_format; /* D3DFORMAT; reuses D3DDISPLAYMODE.RefreshRate slot */
	int format;               /* D3DFORMAT */
} DISPLAY_MODE_INFO;
/* SIZE 0x10 */

typedef struct {
	char pad0[0x418];
	unsigned long guid[4];
	char pad428[0x500 - 0x428];
	unsigned int mode_count;
	DISPLAY_MODE_INFO* modes;
} DISPLAY_ADAPTER_INFO;
/* SIZE 0x508 */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
/* clang-format on */

#define VTBL(off) (*(int*) (*(int*) d3_Direct3D8 + (off)))
#define MODES ((int*) (*(int*) (((char*) d3_DisplayAdapterTable) + i * 0x508 + 0x504)))
#define MODECOUNT (*(unsigned int*) (((char*) d3_DisplayAdapterTable) + i * 0x508 + 0x500))
#define MODEAT(k) ((unsigned int*) ((char*) MODES + (k) * 0x10))
#define PRESENT ((PRESENT_PARAMETERS_VIEW*) d8_vesa_Globals.d3d_PresentParams)
#define ADAPTER_CAPS(n) ((DEVICE_CAPS_VIEW*) (d3_DisplayAdapterTable[n].pad428 + 4))

/* SIZE 0x10 */
typedef struct {
	unsigned long d1;
	unsigned short d2;
	unsigned short d3;
	unsigned char d4[8];
} Guid;

/* SIZE 0x14 */
typedef struct DD_LINE_VERTEX {
	float x;
	float y;
	float z;
	float rhw;
	int color;
} DD_LINE_VERTEX;

typedef struct Vb Vb;

typedef struct {
	void* m0[11];
	int(__stdcall* Lock)(Vb* self, unsigned int offset, unsigned int size, void* data, unsigned int flags);
	long(__stdcall* Unlock)(Vb* self);
} VbVtbl;

struct Vb {
	VbVtbl* vtbl;
};

typedef struct Font Font;

/* SIZE 0x2c */
typedef struct {
	void* m[10];
	long(__stdcall* OnResetDevice)(Font* self);
} FontVtbl;

/* SIZE 0x4 */
struct Font {
	FontVtbl* vtbl;
};

typedef struct Device Device;

typedef struct {
	void* m0[14];
	int(__stdcall* Reset)(Device* self, void* present);
	void* m15[8];
	long(__stdcall* CreateVertexBuffer)(
		Device* self,
		unsigned int len,
		unsigned int usage,
		unsigned int fvf,
		int pool,
		void** out
	);
	void* m24[10];
	long(__stdcall* BeginScene)(Device* self);
	long(__stdcall* EndScene)(Device* self);
	void* m36[14];
	long(__stdcall* SetRenderState)(Device* self, int state, unsigned int value);
	void* m51[19];
	long(__stdcall* DrawPrimitive)(Device* self, int type, unsigned int start, unsigned int count);
	void* m71[5];
	long(__stdcall* SetVertexShader)(Device* self, unsigned int handle);
	void* m77[6];
	long(__stdcall* SetStreamSource)(Device* self, unsigned int stream, Vb* vb, unsigned int stride);
} DeviceVtbl;

struct Device {
	DeviceVtbl* vtbl;
};

struct D3DComObject;

/* SIZE 0xc */
struct D3DComObjectVtbl {
	long(__stdcall* QueryInterface)(struct D3DComObject*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct D3DComObject*);
	unsigned long(__stdcall* Release)(struct D3DComObject*);
};

/* SIZE 0x4 */
struct D3DComObject {
	struct D3DComObjectVtbl* vtbl;
};

typedef int(__stdcall* ADAPTERCOUNTFN)(void*);

typedef int(__stdcall* ADAPTERIDENTFN)(void*, unsigned int, unsigned int, void*);

typedef int(__stdcall* MODECOUNTFN)(void*, unsigned int);

typedef int(__stdcall* ENUMMODEFN)(void*, unsigned int, unsigned int, void*);

typedef int(__stdcall* DISPLAYMODEFN)(void*, unsigned int, void*);

typedef int(__stdcall* CHECKTYPEFN)(void*, unsigned int, unsigned int, unsigned int, unsigned int, int);

typedef int(__stdcall* CHECKFORMATFN)(
	void*,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int
);

typedef int(__stdcall* CHECKDSMATCHFN)(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

typedef int(__stdcall* GETCAPSFN)(void*, unsigned int, unsigned int, void*);

typedef void(__stdcall* D3_FONT_LOST_FN)(void*);

typedef int(__stdcall* D3_COM_RELEASE_FN)(void*);

typedef void(__stdcall* D3_PRESENT_FN)(void*, int, int, int, int);

typedef int (*INDEXFN)(int count, int modes);

typedef int(__stdcall*
				CREATE_DEVICE_FN)(void* self, int adapter, int type, int window, int flags, void* present, int* out);

typedef struct {
	int width;
	int height;
	int format;
	int bufferCount;
	int multiSampleType;
	int swapEffect;
	int deviceWindow;
	int windowed;
	int enableAutoDepthStencil;
	int autoDepthStencilFormat;
	int flags;
	int refreshRate;
	int presentationInterval;
} PRESENT_PARAMETERS_VIEW;

typedef struct {
	int unbekannt_000[39];
	unsigned int vertexProcessingCaps;
	unsigned int maxActiveLights;
	int unbekannt_0a4[12];
} DEVICE_CAPS_VIEW;

extern DISPLAY_ADAPTER_INFO* d3_DisplayAdapterTable;
extern HWND d3_DisplaySetupModeCombo;
extern int d3d_PresentWindow;
extern D3D_DEVICE_CAPS d3d_DeviceCaps;
void* __stdcall Direct3DCreate8(unsigned int version);
long __stdcall D3DXCreateFont(Device* dev, HFONT font, Font** out);
int cfg_GetString(int, const char*, char*);
int d3_CompareDisplayModes(unsigned int* a, unsigned int* b);
char d3_ShowDisplaySetupDialog(int unused, HWND owner);
BOOL CALLBACK d3_DisplaySetupDlgProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
const char* d3_GetFormatName(int index);
char* dd_Guid2String(Guid* guid, char* out);
char dd_String2Guid(const char* str, Guid* out_guid);

int d3_DisplaySetupLastAdapter = -1;
int dd_LineVertexCount = -1;
float d3_GammaContrast[3] = {1.0f, 1.0f, 1.0f};
float d3_GammaExponent[3] = {1.0f, 1.0f, 1.0f};
const char d3_FormatNameTable[12][12] = {
	"R8G8B8",
	"A8R8G8B8",
	"X8R8G8B8",
	"R5G6B5",
	"X1R5G5B5",
	"A1R5G5B5",
	"A4R4G4B4",
	"R3G3B2",
	"",
	"A8R3G3B2",
	"X4R4G4B4",
	"A2B10G10R10"
};
const int d3_FormatBitsPerPixel[12] = {24, 32, 32, 16, 16, 16, 16, 8, 0, 16, 16, 32};
DISPLAY_ADAPTER_INFO* d3_DisplayAdapterTable = 0;
HWND d3_DisplaySetupModeCombo = 0;
char d3_DisplaySetupAdapterCombo[4] = {0};
void* d3_Direct3D8 = 0;
/* Belongs to d8_vesa.c. */
void* d3_Direct3DDevice8 = 0;
void* d3_OverlayFont = 0;
unsigned int d3_DisplayAdapterCount = 0;
unsigned char d3_WindowedModeFlag = 0;
void* dd_LineVertexData = 0;
void* d3_LineVertexBuffer = 0;
float d3_GammaBrightness[3] = {0};
D8_VESA_GLOBALS d8_vesa_Globals;
D8_VESA_STORAGE d8_vesa_Storage;
int d3d_PresentWindow;
D3D_DEVICE_CAPS d3d_DeviceCaps;

/* ADDRESS: GOLDTL 0x0041a2a0 */
/* ADDRESS: GOLDDETL 0x00417fe0 */
void d3_ClearDisplayAdapterList(void)
{
	while (*&d3_DisplayAdapterCount > 0) {
		d3_RemoveDisplayAdapter(0);
	}
}

/* ADDRESS: GOLDTL 0x0041a2c0 */
/* ADDRESS: GOLDDETL 0x00418000 */
void d3_RemoveDisplayAdapter(int idx)
{
	m_free_debug(d3_DisplayAdapterTable[idx].modes);
	d3_DisplayAdapterTable[idx].modes = 0;
	if (--d3_DisplayAdapterCount != 0) {
		m_free_debug(d3_DisplayAdapterTable[idx].modes);
		d3_DisplayAdapterTable[idx].modes = 0;
		memmove(
			&d3_DisplayAdapterTable[idx],
			&d3_DisplayAdapterTable[idx + 1],
			d3_DisplayAdapterCount * sizeof(DISPLAY_ADAPTER_INFO) - idx * sizeof(DISPLAY_ADAPTER_INFO)
		);
		return;
	}
	m_free_debug(d3_DisplayAdapterTable);
	d3_DisplayAdapterTable = 0;
}

/* ADDRESS: GOLDTL 0x0041a380 */
/* ADDRESS: GOLDDETL 0x004180c0 */
int d3_EnumerateDisplayAdapters(unsigned int minWidth, unsigned int minHeight, unsigned char windowed)
{
	DISPLAY_MODE_INFO cur;
	unsigned char reliable;
	unsigned int i;
	unsigned int m;
	unsigned int i2;
	unsigned int j;
	unsigned int fmt;
	int r;

	if (d3_Direct3D8 == 0) {
		r = (int) Direct3DCreate8(0xdc);
		d3_Direct3D8 = (void*) r;
		if (r == 0) {
			goto done;
		}
	}
	while (d3_DisplayAdapterCount > 0) {
		d3_RemoveDisplayAdapter(0);
	}
	d3_DisplayAdapterCount = ((ADAPTERCOUNTFN) VTBL(0x10))((void*) d3_Direct3D8);
	d3_DisplayAdapterTable = m_alloc(d3_DisplayAdapterCount * 0x508, "dd:AdapterInfo");
	i = 0;
	if (i < d3_DisplayAdapterCount) {
		do {
			((ADAPTERIDENTFN) VTBL(0x14))((void*) d3_Direct3D8, i, 2, (((char*) d3_DisplayAdapterTable) + i * 0x508));
			((GETCAPSFN)
				 VTBL(0x34))((void*) d3_Direct3D8, i, 1, (((char*) d3_DisplayAdapterTable) + i * 0x508 + 0x42c));
			((DISPLAYMODEFN) VTBL(0x20))((void*) d3_Direct3D8, i, &cur);
			reliable = (~(*(unsigned int*) (((char*) d3_DisplayAdapterTable) + i * 0x508 + 0x450) >> 15) & 1);
			MODECOUNT = ((MODECOUNTFN) VTBL(0x18))((void*) d3_Direct3D8, i);
			*(int*) (((char*) d3_DisplayAdapterTable) + i * 0x508 + 0x504) =
				(int) m_alloc(MODECOUNT * 0x10, "dd:ModeInfo");
			m = 0;
			while (m < MODECOUNT) {
				((ENUMMODEFN) VTBL(0x1c))((void*) d3_Direct3D8, i, m, (void*) MODEAT(m));
				m++;
			}
			for (i2 = 0; i2 < MODECOUNT; i2++) {
				for (j = i2 + 1; j < MODECOUNT; j++) {
					if (MODEAT(i2)[3] == MODEAT(j)[3] && MODEAT(i2)[0] == MODEAT(j)[0] &&
						MODEAT(i2)[1] == MODEAT(j)[1]) {
						--MODECOUNT;
						memmove((void*) MODEAT(j), (void*) (MODEAT(j) + 4), (MODECOUNT - j) * 0x10);
						j--;
					}
				}
				if (MODEAT(i2)[0] >= minWidth && MODEAT(i2)[1] >= minHeight &&
					(fmt = MODEAT(i2)[3], ((CHECKTYPEFN) VTBL(0x24))((void*) d3_Direct3D8, i, 1, fmt, fmt, windowed)) >=
						0 &&
					(!windowed || MODEAT(i2)[3] == cur.format)) {
					MODEAT(i2)[2] = 0;
					if (reliable) {
						if (((CHECKFORMATFN) VTBL(0x28))((void*) d3_Direct3D8, i, 1, MODEAT(i2)[3], 2, 1, 0x47) >= 0 &&
							((CHECKDSMATCHFN)
								 VTBL(0x30))((void*) d3_Direct3D8, i, 1, MODEAT(i2)[3], MODEAT(i2)[3], 0x47) >= 0) {
							MODEAT(i2)[2] = 0x47;
						}
						else if (
							((CHECKFORMATFN) VTBL(0x28))((void*) d3_Direct3D8, i, 1, MODEAT(i2)[3], 2, 1, 0x4d) >= 0 &&
							((CHECKDSMATCHFN)
								 VTBL(0x30))((void*) d3_Direct3D8, i, 1, MODEAT(i2)[3], MODEAT(i2)[3], 0x4d) >= 0
						) {
							MODEAT(i2)[2] = 0x4d;
						}
						else if (
							((CHECKFORMATFN) VTBL(0x28))((void*) d3_Direct3D8, i, 1, MODEAT(i2)[3], 2, 1, 0x50) >= 0
						) {
							goto set50;
						}
						else if (
							((CHECKDSMATCHFN)
								 VTBL(0x30))((void*) d3_Direct3D8, i, 1, MODEAT(i2)[3], MODEAT(i2)[3], 0x50) < 0
						) {
						set50:
							MODEAT(i2)[2] = 0x50;
						}
						else {
							--MODECOUNT;
							memmove((void*) MODEAT(i2), (void*) (MODEAT(i2) + 4), (MODECOUNT - i2) * 0x10);
							i2--;
						}
					}
				}
				else {
					--MODECOUNT;
					memmove((void*) MODEAT(i2), (void*) (MODEAT(i2) + 4), (MODECOUNT - i2) * 0x10);
					i2--;
				}
			}
			qsort((void*) MODES, MODECOUNT, 0x10, (int (*)(const void*, const void*)) d3_CompareDisplayModes);
			i++;
		} while (i < d3_DisplayAdapterCount);
	}
	for (i = 0; i < d3_DisplayAdapterCount; i++) {
		if ((windowed && !(*(unsigned int*) (((char*) d3_DisplayAdapterTable) + i * 0x508 + 0x438) & 0x80000)) ||
			*(unsigned int*) (((char*) d3_DisplayAdapterTable) + i * 0x508 + 0x500) <= 0) {
			d3_RemoveDisplayAdapter(i);
			i--;
		}
	}
done:
	return (int) d3_DisplayAdapterCount;
}

/* ADDRESS: GOLDTL 0x0041a8d0 */
/* ADDRESS: GOLDDETL 0x00418610 */
int d3_CompareDisplayModes(unsigned int* a, unsigned int* b)
{
	unsigned int x;
	unsigned int y;

	if (a[0] < b[0]) {
		return -1;
	}
	if (a[0] > b[0]) {
		return 1;
	}
	if (a[1] < b[1]) {
		return -1;
	}
	if (a[1] > b[1]) {
		return 1;
	}
	x = d3_GetFormatBpp(b[3]);
	y = d3_GetFormatBpp(a[3]);
	if (y < x) {
		return -1;
	}
	x = d3_GetFormatBpp(b[3]);
	y = d3_GetFormatBpp(a[3]);
	if (x < y) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0041a950 */
/* ADDRESS: GOLDDETL 0x00418690 */
int d3_GetFormatBpp(int format)
{
	if (format < 0x14 || format > 0x1f) {
		return 0;
	}
	return d3_FormatBitsPerPixel[format - 0x14];
}

/* Creates the Direct3D device on the configured adapter in the closest display mode. */
/* ADDRESS: GOLDTL 0x0041a970 */
/* ADDRESS: GOLDDETL 0x004186b0 */
char d3_CreateGraphicsDevice(int hwnd, INDEXFN indexCallback, unsigned char windowed, unsigned char triple_buffer)
{
	DISPLAY_MODE_INFO mode;
	int slot;
	int best;
	int index;
	unsigned int i;
	int dist;
	char hardware;
	char* csrc;
	int ccnt;

	d3d_PresentWindow = hwnd;
	if (d3_Direct3D8 != 0 && d3_DisplayAdapterCount > 0) {
		slot = -1;
		d3_WindowedModeFlag = indexCallback != 0;
		while (!d3_LoadSavedDisplayConfig((unsigned int*) &slot, (int*) &mode)) {
			if (!d3_ShowDisplaySetupDialog(0, (HWND) hwnd)) {
				break;
			}
		}
		if (slot < 0) {
			slot = 0;
			mode = d3_DisplayAdapterTable[0].modes[0];
		}
		if (indexCallback) {
			index = indexCallback(d3_DisplayAdapterTable[slot].mode_count, (int) d3_DisplayAdapterTable[slot].modes);
			if (index < 0 || index >= (int) d3_DisplayAdapterTable[slot].mode_count) {
				return 0;
			}
			mode = d3_DisplayAdapterTable[slot].modes[index];
		}
		else {
			best = 0x40000000;
			for (i = 0; i < d3_DisplayAdapterTable[slot].mode_count; i++) {
				dist = abs(mode.format - d3_DisplayAdapterTable[slot].modes[i].format) +
					   4 * (abs(mode.height - d3_DisplayAdapterTable[slot].modes[i].height) +
							abs(mode.width - d3_DisplayAdapterTable[slot].modes[i].width));
				if (dist < best) {
					best = dist;
					index = i;
					if (dist == 0) {
						break;
					}
				}
			}
			mode = d3_DisplayAdapterTable[slot].modes[index];
		}
		PRESENT->bufferCount = triple_buffer + 1;
		PRESENT->format = mode.format;
		PRESENT->width = mode.width;
		PRESENT->height = mode.height;
		PRESENT->autoDepthStencilFormat = mode.depth_stencil_format;
		PRESENT->enableAutoDepthStencil = mode.depth_stencil_format != 0;
		PRESENT->flags = 0;
		PRESENT->presentationInterval = 0;
		PRESENT->refreshRate = 0;
		PRESENT->deviceWindow = hwnd;
		PRESENT->multiSampleType = 0;
		PRESENT->swapEffect = 1;
		PRESENT->windowed = windowed;
		hardware = ADAPTER_CAPS(slot)->maxActiveLights >= 8 && (ADAPTER_CAPS(slot)->vertexProcessingCaps & 8) &&
				   (ADAPTER_CAPS(slot)->vertexProcessingCaps & 0x10);
		d3_Direct3DDevice8 = 0;
		if (hardware) {
			(*(CREATE_DEVICE_FN*) (*(int*) d3_Direct3D8 + 0x3c))(
				d3_Direct3D8,
				slot,
				1,
				hwnd,
				0x50,
				d8_vesa_Globals.d3d_PresentParams,
				(int*) &d3_Direct3DDevice8
			);
			if (d3_Direct3DDevice8 != 0) {
				goto success;
			}
			if (triple_buffer) {
				(*(CREATE_DEVICE_FN*) (*(int*) d3_Direct3D8 + 0x3c))(
					d3_Direct3D8,
					slot,
					1,
					hwnd,
					0x50,
					d8_vesa_Globals.d3d_PresentParams,
					(int*) &d3_Direct3DDevice8
				);
				if (d3_Direct3DDevice8 != 0) {
					goto success;
				}
			}
			PRESENT->bufferCount = triple_buffer + 1;
			(*(CREATE_DEVICE_FN*) (*(int*) d3_Direct3D8 + 0x3c))(
				d3_Direct3D8,
				slot,
				1,
				hwnd,
				0x40,
				d8_vesa_Globals.d3d_PresentParams,
				(int*) &d3_Direct3DDevice8
			);
			if (d3_Direct3DDevice8 != 0) {
				goto success;
			}
			if (triple_buffer) {
				(*(CREATE_DEVICE_FN*) (*(int*) d3_Direct3D8 + 0x3c))(
					d3_Direct3D8,
					slot,
					1,
					hwnd,
					0x40,
					d8_vesa_Globals.d3d_PresentParams,
					(int*) &d3_Direct3DDevice8
				);
				if (d3_Direct3DDevice8 != 0) {
					goto success;
				}
			}
		}
		PRESENT->bufferCount = triple_buffer + 1;
		(*(CREATE_DEVICE_FN*) (*(int*) d3_Direct3D8 + 0x3c))(
			d3_Direct3D8,
			slot,
			1,
			hwnd,
			0x20,
			d8_vesa_Globals.d3d_PresentParams,
			(int*) &d3_Direct3DDevice8
		);
		if (d3_Direct3DDevice8 != 0) {
			goto success;
		}
		if (triple_buffer) {
			(*(CREATE_DEVICE_FN*) (*(int*) d3_Direct3D8 + 0x3c))(
				d3_Direct3D8,
				slot,
				1,
				hwnd,
				0x20,
				d8_vesa_Globals.d3d_PresentParams,
				(int*) &d3_Direct3DDevice8
			);
			if (d3_Direct3DDevice8 != 0) {
				goto success;
			}
		}
		goto done;
	success:
		ccnt = 0xd4;
		csrc = (char*) ADAPTER_CAPS(slot);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) &d3d_DeviceCaps;
			const char* copy_src_ = csrc;
			int copy_len_ = ccnt;

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
		 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves
		 * the ebx, esi and edi it sees used. Asm because the original likely used an inline asm
		 * copy macro, and no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset d3d_DeviceCaps ; edi = destination
			mov esi, csrc                    ; esi = source
			mov ebx, ccnt                    ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
#endif
		if (d3d_DeviceCaps.MaxActiveLights < 8) {
			d3d_DeviceCaps.MaxActiveLights = 8;
		}
		ccnt = 0x10;
		csrc = (char*) &mode;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) &d3_ScreenWidth;
			const char* copy_src_ = csrc;
			int copy_len_ = ccnt;

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
		 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves
		 * the ebx, esi and edi it sees used. Asm because the original likely used an inline asm
		 * copy macro, and no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset d8_vesa_Globals + 0x40 ; edi = destination
			mov esi, csrc                     ; esi = source
			mov ebx, ccnt                     ; ebx = byte count
			lea ecx, [edi+edi*2]              ; ecx = 3 * destination
			and ecx, 3                        ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                      ; bytes left after the head
			jle short L2                      ; too short for the aligned path: do it all bytewise
			rep movsb                         ; copy one byte at a time
			mov ecx, ebx                      ; ecx = bytes after the head
			and ebx, 3                        ; ebx = tail bytes
			shr ecx, 2                        ; ecx = whole dwords
			rep movsd                         ; copy four bytes at a time
		L2:
			add ecx, ebx                      ; ecx = remaining bytes
			rep movsb                         ; copy one byte at a time
		}
		/* clang-format on */
#endif
		d8_vesa_Storage.d3d_DeviceType = 1;
		d3_RestoreDeviceResources();
	}
done:
	return d3_Direct3DDevice8 != 0;
}

/* ADDRESS: GOLDTL 0x0041ad80 */
/* ADDRESS: GOLDDETL 0x00418ac0 */
char d3_ShowDisplaySetupDialog(int unused, HWND owner)
{
	HINSTANCE library;

	if (*&d3_DisplayAdapterCount > 0) {
		library = LoadLibraryA("d8_resource.dll");
		if (library != 0) {
			DialogBoxParamA(library, (const char*) 0x65, owner, d3_DisplaySetupDlgProc, 0);
			FreeLibrary(library);
			return 1;
		}
	}
	return 0;
}

/* Fills the adapter list on WM_INITDIALOG, the mode list when the adapter
 * changes, and saves both choices on WM_CLOSE. */
/* ADDRESS: GOLDTL 0x0041adc0 */
/* ADDRESS: GOLDDETL 0x00418b00 */
BOOL CALLBACK d3_DisplaySetupDlgProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	unsigned int i;
	char buf[0x100];
	char text[0x200];
	int r;
	int h;
	int v;
	char* row;

	switch (msg) {
	case 0x111:
		switch (wparam & 0xffff) {
		case 0x66:
			h = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x147, 0, 0);
			if (h == d3_DisplaySetupLastAdapter) {
				return 1;
			}
			d3_DisplaySetupLastAdapter = h;
			SendMessageA(d3_DisplaySetupModeCombo, 0x14b, 0, 0);
			for (i = 0; i < d3_DisplayAdapterTable[h].mode_count; i++) {
				sprintf(
					text,
					"%i x %i x %i (%s)",
					d3_DisplayAdapterTable[h].modes[i].width,
					d3_DisplayAdapterTable[h].modes[i].height,
					d3_GetFormatBpp(d3_DisplayAdapterTable[h].modes[i].format),
					d3_GetFormatName(d3_DisplayAdapterTable[h].modes[i].format)
				);
				v = (int) SendMessageA(d3_DisplaySetupModeCombo, 0x143, 0, (LPARAM) text);
				SendMessageA(d3_DisplaySetupModeCombo, 0x151, v, (LPARAM) &d3_DisplayAdapterTable[h].modes[i]);
			}
			SendMessageA(d3_DisplaySetupModeCombo, 0x14e, 0, 0);
			return 1;
		case 1:
			PostMessageA(hwnd, 0x10, 0, 0);
			return 1;
		}
	/* default sits here in the reference: it is emitted as the shared
	 * return-0 block between the wparam dispatch and the 0x66 body. */
	default:
		return 0;
	case 0x110:
		*(HWND*) d3_DisplaySetupAdapterCombo = GetDlgItem(hwnd, 0x66);
		d3_DisplaySetupModeCombo = GetDlgItem(hwnd, 0x67);
		SetWindowTextA(hwnd, *(char**) ((char*) txt_TextTable.txt_TextEntries + 0xe1fc));
		SetDlgItemTextA(hwnd, 0x68, *(char**) ((char*) txt_TextTable.txt_TextEntries + 0xe200));
		SetDlgItemTextA(hwnd, 0x69, *(char**) ((char*) txt_TextTable.txt_TextEntries + 0xe208));
		while (ShowCursor(1) < 1) {
		}
		SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x14b, 0, 0);
		for (i = 0; i < d3_DisplayAdapterCount; i++) {
			row = (*(char**) &d3_DisplayAdapterTable + i * 0x508);
			v = *(unsigned short*) (row + 0x400);
			sprintf(
				text,
				"%s (%s %i.%i.%i.%i)",
				row + 0x200,
				row,
				*(unsigned short*) (row + 0x406),
				*(unsigned short*) (row + 0x404),
				*(unsigned short*) (row + 0x402),
				v
			);
			v = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x143, 0, (LPARAM) text);
			r = (int) (*(char**) &d3_DisplayAdapterTable + i * 0x508 + 0x418);
			SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x151, v, (LPARAM) r);
		}
		SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x14e, 0, 0);
		if (d3_WindowedModeFlag != 0) {
			EnableWindow(d3_DisplaySetupModeCombo, 0);
			if (d3_DisplayAdapterCount <= 1) {
				PostMessageA(hwnd, 0x10, 0, 0);
			}
		}
		BringWindowToTop(hwnd);
		return 1;
	case 0x10:
		h = cfg_OpenConfig("d8_vesa", 2);
		if (h != 0) {
			if ((r = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x147, 0, 0)) >= 0 &&
				(r = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x150, r, 0)) != 0 &&
				(r = (int) dd_Guid2String((Guid*) r, buf)) != 0) {
				cfg_SetString(h, (int) "d8_Guid", (char*) r);
			}
			if ((r = (int) SendMessageA(d3_DisplaySetupModeCombo, 0x147, 0, 0)) >= 0 &&
				(r = (int) SendMessageA(d3_DisplaySetupModeCombo, 0x150, r, 0)) != 0 &&
				(r = (int) d3_FormatDisplayMode((int*) r, buf)) != 0) {
				cfg_SetString(h, (int) "d8_Mode", (char*) r);
			}
			cfg_CloseConfig(h);
		}
		while (ShowCursor(0) > 0) {
		}
		EndDialog(hwnd, 0);
		return 1;
	}
}

/* ADDRESS: GOLDTL 0x0041b1c0 */
/* ADDRESS: GOLDDETL 0x00418f00 */
const char* d3_GetFormatName(int index)
{
	if (index >= 0x14 && index <= 0x1f) {
		return d3_FormatNameTable[index - 0x14];
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0041b1e0 */
/* ADDRESS: GOLDDETL 0x00418f20 */
char* dd_Guid2String(Guid* guid, char* out)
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

/* ADDRESS: GOLDTL 0x0041b250 */
/* ADDRESS: GOLDDETL 0x00418f90 */
char* d3_FormatDisplayMode(int* mode, char* buf)
{
	char* result;

	result = 0;
	if (mode != 0 && buf != 0) {
		sprintf(buf, "%ux%ux%ux%u", mode[0], mode[1], mode[3], mode[2]);
		result = buf;
	}
	return result;
}

/* Reads the saved display adapter and mode from the registry; returns 1
 * when both are still available. */
/* ADDRESS: GOLDTL 0x0041b290 */
/* ADDRESS: GOLDDETL 0x00418fd0 */
char d3_LoadSavedDisplayConfig(unsigned int* adapter, int* mode)
{
	int h;
	unsigned int i;
	char found;
	Guid guid;
	char buf[0x100];

	*mode = 0;
	found = 0;
	*adapter = 0xffffffff;
	h = cfg_OpenConfig("d8_vesa", 1);
	if (h != -1) {
		if (cfg_GetString(h, "d8_Guid", buf) && dd_String2Guid(buf, &guid)) {
			for (i = 0; i < d3_DisplayAdapterCount; i++) {
				if (memcmp(&guid, d3_DisplayAdapterTable[i].guid, sizeof(guid)) == 0) {
					*adapter = i;
					if (cfg_GetString(h, "d8_Mode", buf) && d3_ParseDisplayMode(buf, mode)) {
						found = 1;
					}
				}
			}
		}
		cfg_CloseConfig(h);
	}
	return found;
}

/* ADDRESS: GOLDTL 0x0041b3a0 */
/* ADDRESS: GOLDDETL 0x004190e0 */
char dd_String2Guid(const char* str, Guid* out_guid)
{
	int d1;
	int d2;
	int d3;
	int b[8];
	int n;
	char ok;

	ok = 0;
	if (str != 0 && *str != 0 && out_guid != 0) {
		n = sscanf(
			str,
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
		out_guid->d1 = d1;
		out_guid->d2 = d2;
		out_guid->d3 = d3;
		out_guid->d4[0] = b[0];
		out_guid->d4[1] = b[1];
		out_guid->d4[2] = b[2];
		out_guid->d4[3] = b[3];
		out_guid->d4[4] = b[4];
		out_guid->d4[5] = b[5];
		ok = n == 11;
		out_guid->d4[6] = b[6];
		out_guid->d4[7] = b[7];
	}
	return ok;
}

/* ADDRESS: GOLDTL 0x0041b470 */
/* ADDRESS: GOLDDETL 0x004191b0 */
char d3_ParseDisplayMode(char* str, int* mode)
{
	char ok;

	ok = 0;
	if (str != 0 && *str != 0 && mode != 0) {
		mode[2] = 0;
		ok = sscanf(str, "%ux%ux%ux%u", mode, mode + 1, mode + 3, mode + 2) == 4;
	}
	return ok;
}

/* Releases the Direct3D sprite, device and interface objects. */
/* ADDRESS: GOLDTL 0x0041b4b0 */
/* ADDRESS: GOLDDETL 0x004191f0 */
void d3_ReleaseGraphicsInterfaces(void)
{
	d3_InvalidateDeviceResources();
	if ((*(struct D3DComObject**) &d3_OverlayFont) != 0) {
		d8_vesa_Storage.d3_LastReleaseRefCount =
			(*(struct D3DComObject**) &d3_OverlayFont)->vtbl->Release((*(struct D3DComObject**) &d3_OverlayFont));
		(*(struct D3DComObject**) &d3_OverlayFont) = 0;
	}
	if ((*(struct D3DComObject**) &d3_Direct3DDevice8) != 0) {
		d8_vesa_Storage.d3_LastReleaseRefCount = (*(struct D3DComObject**) &d3_Direct3DDevice8)
													 ->vtbl->Release((*(struct D3DComObject**) &d3_Direct3DDevice8));
		(*(struct D3DComObject**) &d3_Direct3DDevice8) = 0;
	}
	if ((*(struct D3DComObject**) &d3_Direct3D8) != 0) {
		d8_vesa_Storage.d3_LastReleaseRefCount =
			(*(struct D3DComObject**) &d3_Direct3D8)->vtbl->Release((*(struct D3DComObject**) &d3_Direct3D8));
		(*(struct D3DComObject**) &d3_Direct3D8) = 0;
	}
}

/* ADDRESS: GOLDTL 0x0041b510 */
void d3_DrawOverlayText(int viewportX, int viewportY, int text, int red, int green, int blue)
{
	int text_rect[4];
	unsigned int argb_color;
	void* obj;
	void** vtbl;

	if (d3_OverlayFont == 0) {
		return;
	}
	text_rect[0] = viewportX;
	text_rect[1] = viewportY;
	text_rect[2] = d8_vesa_Globals.d3_ScreenWidth - 1;
	text_rect[3] = d8_vesa_Globals.d3_ScreenHeight - 1;
	obj = d3_Direct3DDevice8;
	vtbl = (void**) ((D3D_DEVICE_VIEW*) obj)->vtbl;
	((void(__stdcall*)(void*)) vtbl[0x88 / 4])(obj);
	argb_color = (unsigned int) (unsigned char) red | 0xffffff00;
	argb_color <<= 8;
	argb_color |= (unsigned int) (green & 0xff);
	argb_color <<= 8;
	argb_color |= (unsigned int) (blue & 0xff);
	obj = d3_OverlayFont;
	vtbl = *(void***) obj;
	((void(__stdcall*)(void*, int, int, int*, int, unsigned int))
		 vtbl[0x18 / 4])(obj, text, -1, text_rect, 0x20, argb_color);
	obj = d3_Direct3DDevice8;
	vtbl = (void**) ((D3D_DEVICE_VIEW*) obj)->vtbl;
	((void(__stdcall*)(void*)) vtbl[0x8c / 4])(obj);
}

/* ADDRESS: GOLDTL 0x0041b5b0 */
/* ADDRESS: GOLDDETL 0x00419250 */
void dd_BeginLines(void)
{
	if (dd_LineVertexCount != -1) {
		err_Inform("Missing dd_EndLines!");
	}
	dd_LineVertexCount = 0;
	((Vb*) d3_LineVertexBuffer)->vtbl->Lock(d3_LineVertexBuffer, 0, 0, &dd_LineVertexData, 0x2000);
}

/* dd_Line: queues a screen-space line as two vertices. */
/* ADDRESS: GOLDTL 0x0041b5f0 */
/* ADDRESS: GOLDDETL 0x00419290 */
void dd_Line(int x1, int y1, int x2, int y2, int color)
{
	if (dd_LineVertexCount == -1) {
		err_Inform("dd_Line called w/o dd_BeginLines!");
	}
	if (dd_LineVertexCount < 0x40) {
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].x = x1;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].y = y1;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].z = 0.0f;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].rhw = 1.0f;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].color = color;
		dd_LineVertexCount++;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].x = x2;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].y = y2;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].z = 0.0f;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].rhw = 1.0f;
		(*(DD_LINE_VERTEX**) &dd_LineVertexData)[dd_LineVertexCount].color = color;
		dd_LineVertexCount++;
	}
	else {
		err_Inform("Too many lines in dd_Line(): Increase dd_MAX_LINES in d8_vesa.c!");
	}
}

/* ADDRESS: GOLDTL 0x0041b700 */
/* ADDRESS: GOLDDETL 0x004193a0 */
void dd_EndLines(void)
{
	if (dd_LineVertexCount == -1) {
		err_Inform("dd_EndLines called w/o dd_BeginLines!");
	}
	if (dd_LineVertexCount >= 0) {
		((Vb*) d3_LineVertexBuffer)->vtbl->Unlock((d3_LineVertexBuffer));
		if (dd_LineVertexCount > 0 &&
			(*(Device**) &d3_Direct3DDevice8)->vtbl->BeginScene((*(Device**) &d3_Direct3DDevice8)) >= 0) {
			(*(Device**) &d3_Direct3DDevice8)->vtbl->SetVertexShader((*(Device**) &d3_Direct3DDevice8), 0x44);
			(*(Device**) &d3_Direct3DDevice8)
				->vtbl->SetStreamSource((*(Device**) &d3_Direct3DDevice8), 0, (d3_LineVertexBuffer), 0x14);
			(*(Device**) &d3_Direct3DDevice8)->vtbl->SetRenderState((*(Device**) &d3_Direct3DDevice8), 7, 0);
			(*(Device**) &d3_Direct3DDevice8)
				->vtbl->DrawPrimitive((*(Device**) &d3_Direct3DDevice8), 2, 0, dd_LineVertexCount / 2);
			(*(Device**) &d3_Direct3DDevice8)->vtbl->EndScene((*(Device**) &d3_Direct3DDevice8));
		}
	}
	dd_LineVertexCount = -1;
}

/* ADDRESS: GOLDTL 0x0041b7c0 */
/* ADDRESS: GOLDDETL 0x00419460 */
void d3_InvalidateDeviceResources(void)
{
	void* p;

	p = *(void**) &d3_OverlayFont;
	if (p != 0) {
		((D3_FONT_LOST_FN) ((int*) *(int*) p)[9])(p);
	}
	p = *(void**) &d3_LineVertexBuffer;
	if (p != 0) {
		*(int*) &d8_vesa_Storage.d3_LastReleaseRefCount = ((D3_COM_RELEASE_FN) ((int*) *(int*) p)[2])(p);
		*(int*) &d3_LineVertexBuffer = 0;
	}
}

/* ADDRESS: GOLDTL 0x0041b7f0 */
/* ADDRESS: GOLDDETL 0x00419490 */
char d3_ResetGraphicsDevice(void)
{
	int hr;

	hr = 0x80004005;
	if (d3_Direct3DDevice8 != 0) {
		hr = ((Device*) d3_Direct3DDevice8)
				 ->vtbl->Reset((Device*) d3_Direct3DDevice8, d8_vesa_Globals.d3d_PresentParams);
	}
	return hr == 0;
}

/* ADDRESS: GOLDTL 0x0041b820 */
/* ADDRESS: GOLDDETL 0x004194c0 */
void d3_SetGammaParams(float* brightness, float* contrast, float* gamma)
{
	int i;

	for (i = 0; i < 3; i++) {
		d3_GammaBrightness[i] = brightness[i];
		d3_GammaContrast[i] = contrast[i];
		d3_GammaExponent[i] = gamma[i];
	}
	d3_ApplyGammaRamp();
}

/* ADDRESS: GOLDTL 0x0041b870 */
/* ADDRESS: GOLDDETL 0x00419510 */
int d3_ApplyGammaRamp(void)
{
	unsigned short table[3][256];
	int i;
	float m;
	double lo, mid, hi, st;
	D3D_DEVICE_VIEW* obj;

	lo = 1.0 / d3_GammaExponent[0];
	mid = 1.0 / d3_GammaExponent[1];
	hi = 1.0 / d3_GammaExponent[2];

	for (i = 0; i < 0x100; i++) {
		m = i * 0.0039215689f;

		st = __min(1.0, __max(0.0, pow(d3_GammaContrast[0] * m, hi) + d3_GammaBrightness[0]));

		table[2][i] = (st * 65535.0);

		st = __min(1.0, __max(0.0, pow(d3_GammaContrast[1] * m, mid) + d3_GammaBrightness[1]));

		table[1][i] = (st * 65535.0);

		st = __min(1.0, __max(0.0, pow(d3_GammaContrast[2] * m, lo) + d3_GammaBrightness[2]));

		table[0][i] = (st * 65535.0);
	}

	obj = d3_Direct3DDevice8;
	return ((int(__stdcall*)(void*, int, void*)) obj->vtbl->vtable_slots[0x12])(obj, 0, table);
}

/* ADDRESS: GOLDTL 0x0041ba40 */
/* ADDRESS: GOLDDETL 0x004196e0 */
int d3_RestoreDeviceResources(void)
{
	if ((*(Font**) &d3_OverlayFont) == 0) {
		D3DXCreateFont(((Device*) d3_Direct3DDevice8), (HFONT) GetStockObject(0xc), &(*(Font**) &d3_OverlayFont));
	}
	if ((*(Font**) &d3_OverlayFont) != 0) {
		(*(Font**) &d3_OverlayFont)->vtbl->OnResetDevice((*(Font**) &d3_OverlayFont));
	}
	((Device*) d3_Direct3DDevice8)
		->vtbl->CreateVertexBuffer((Device*) d3_Direct3DDevice8, 0x500, 0x208, 0x44, 0, &d3_LineVertexBuffer);
	return d3_ApplyGammaRamp();
}

/* ADDRESS: GOLDTL 0x0041baa0 */
/* ADDRESS: GOLDDETL 0x00419740 */
int d3_TestCooperativeLevel(void)
{
	int hr = 0x80004005;

	if (d3_Direct3DDevice8 != 0) {
		hr = (*(int(__stdcall**)(int))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xc))(
			(int) d3_Direct3DDevice8
		);
	}
	return hr;
}

/* ADDRESS: GOLDTL 0x0041bac0 */
/* ADDRESS: GOLDDETL 0x00419760 */
unsigned int dd_Colword(unsigned int r, unsigned int g, unsigned int b)
{
	unsigned int c;

	c = 0xffffffff;
	if (d8_vesa_Globals.d3_RenderPixelFormat == 0x17) {
		c = (((r & 0xf8) << 5 | (g & 0xfc)) << 3) | ((unsigned char) b >> 3);
	}
	else if (d8_vesa_Globals.d3_RenderPixelFormat == 0x18) {
		c = (((r & 0xf8) << 5 | (g & 0xf8)) << 2) | ((unsigned char) b >> 3);
	}
	else if (d8_vesa_Globals.d3_RenderPixelFormat == 0x15) {
		c = (((((unsigned char) b << 8) | (unsigned char) g) << 8 | (r & 0xff)) << 8) | 0xff;
	}
	else if (d8_vesa_Globals.d3_RenderPixelFormat == 0x16) {
		c = ((((unsigned char) b << 8) | (unsigned char) g) << 8 | (r & 0xff)) << 8;
	}
	return c;
}

/* Splits a pixel in the render surface format into 8-bit channels:
 * 0x17 RGB565, 0x18 X1R5G5B5, 0x15/0x16 32-bit with the channels in the top
 * three bytes. Other formats leave the outputs unchanged. The 16-bit unpack is
 * an inline assembly block in the original (pushaw/popaw and 16-bit register
 * math have no C form; MSVC 6 inline pusha/popa assemble to the
 * 16-bit pushaw/popaw). NOASM builds a pure C version
 * with the same results. */
/* ADDRESS: GOLDTL 0x0041bb70 */
/* ADDRESS: GOLDDETL 0x00419810 */
void dd_UnColword(int pixel, unsigned char* out1, unsigned char* out2, unsigned char* out3)
{
#ifdef NOASM
	int format = d3_RenderPixelFormat;
	unsigned short bits;

	if (format == 0x17) {
		bits = (unsigned short) pixel;
		*out2 = (unsigned char) (((bits & 0x7e0) >> 5) << 2);
		*out3 = (unsigned char) ((bits & 0x1f) << 3);
		*out1 = (unsigned char) (((bits & 0xf800) >> 11) << 3);
	}
	else if (format == 0x18) {
		bits = (unsigned short) pixel;
		*out1 = (unsigned char) (((bits & 0x7c00) >> 10) << 3);
		*out2 = (unsigned char) (((bits & 0x3e0) >> 5) << 3);
		*out3 = (unsigned char) ((bits & 0x1f) << 3);
	}
	else if (format == 0x15 || format == 0x16) {
		*out3 = (unsigned char) ((unsigned int) pixel >> 24);
		*out2 = (unsigned char) ((unsigned int) pixel >> 16);
		*out1 = (unsigned char) ((unsigned int) pixel >> 8);
	}
#else
	int format = d8_vesa_Globals.d3_RenderPixelFormat;

	if (format == 0x17) {
		int bits;
		unsigned char red;
		unsigned char green;
		unsigned char blue;

		bits = pixel;
		red = 0;
		green = 0;
		blue = 0;
		/* Splits the RGB565 pixel in bits into 5-bit red, 6-bit green and 5-bit blue. Outputs: red,
		 * green, blue (unscaled). pusha/popa (assembled as 16-bit pushaw/popaw) save and restore
		 * ax, bx and the other word registers around the eax/ebx scratch use. Asm because the
		 * original was: the 16-bit register math and pushaw/popaw have no C spelling. */
		/* clang-format off */
		__asm {
			pusha                  ; save the word registers (pushaw)
			xor ebx, ebx           ; clear the pixel register
			xor eax, eax           ; clear the channel register
			mov bx, word ptr bits  ; bx = 16-bit RGB565 pixel
			mov ax, bx
			and ax, 0f800h         ; isolate the 5 red bits (15..11)
			shr ax, 11             ; move red down to bit 0
			mov red, al
			mov ax, bx
			and ax, 07e0h          ; isolate the 6 green bits (10..5)
			shr ax, 5              ; move green down to bit 0
			mov green, al
			mov ax, bx
			and ax, 001fh          ; isolate the 5 blue bits (4..0)
			mov blue, al
			popa                   ; restore the word registers (popaw)
		}
		/* clang-format on */
		*out1 = red << 3;
		*out2 = green << 2;
		*out3 = blue << 3;
	}
	else if (format == 0x18) {
		int bits;
		unsigned char red;
		unsigned char green;
		unsigned char blue;

		bits = pixel;
		red = 0;
		green = 0;
		blue = 0;
		/* Splits the X1R5G5B5 pixel in bits into three 5-bit channels. Outputs: red, green, blue
		 * (unscaled). Registers and the reason for asm as in the RGB565 block above. */
		/* clang-format off */
		__asm {
			pusha                  ; save the word registers (pushaw)
			xor ebx, ebx           ; clear the pixel register
			xor eax, eax           ; clear the channel register
			mov bx, word ptr bits  ; bx = 16-bit X1R5G5B5 pixel
			mov ax, bx
			and ax, 7c00h          ; isolate the 5 red bits (14..10)
			shr ax, 10             ; move red down to bit 0
			mov red, al
			mov ax, bx
			and ax, 03e0h          ; isolate the 5 green bits (9..5)
			shr ax, 5              ; move green down to bit 0
			mov green, al
			mov ax, bx
			and ax, 001fh          ; isolate the 5 blue bits (4..0)
			mov blue, al
			popa                   ; restore the word registers (popaw)
		}
		/* clang-format on */
		*out1 = red << 3;
		*out2 = green << 3;
		*out3 = blue << 3;
	}
	else if (format == 0x15 || format == 0x16) {
		*out3 = (unsigned char) ((unsigned int) pixel >> 24);
		*out2 = (unsigned char) ((unsigned int) pixel >> 16);
		*out1 = (unsigned char) ((unsigned int) pixel >> 8);
	}
#endif
}

/* ADDRESS: GOLDTL 0x0041bcb0 */
/* ADDRESS: GOLDDETL 0x00419950 */
void d3_PresentFrame(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	((D3_PRESENT_FN) ((int*) *(int*) obj)[0xf])(obj, 0, 0, d3d_PresentWindow, 0);
}
