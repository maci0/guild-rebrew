#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/display_adapter_info.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"

#include <stdlib.h>
#include <string.h>

extern int d3d_DeviceType;
extern int d3d_PresentWindow;
extern int d3d_DeviceCaps[53];
extern DISPLAY_ADAPTER_INFO* d3_DisplayAdapterTable;

typedef int (*INDEXFN)(int count, int modes);
typedef int(__stdcall*
				CREATE_DEVICE_FN)(void* self, int adapter, int type, int window, int flags, void* present, int* out);

char d3_ShowDisplaySetupDialog(int a, int b);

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

#define PRESENT ((PRESENT_PARAMETERS_VIEW*) d3d_PresentParams)
#define ADAPTER_CAPS(n) ((DEVICE_CAPS_VIEW*) (d3_DisplayAdapterTable[n].pad428 + 4))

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
			if (!d3_ShowDisplaySetupDialog(0, hwnd)) {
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
		PRESENT->autoDepthStencilFormat = mode.f_8;
		PRESENT->enableAutoDepthStencil = mode.f_8 != 0;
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
				d3d_PresentParams,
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
					d3d_PresentParams,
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
				d3d_PresentParams,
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
					d3d_PresentParams,
					(int*) &d3_Direct3DDevice8
				);
				if (d3_Direct3DDevice8 != 0) {
					goto success;
				}
			}
		}
		PRESENT->bufferCount = triple_buffer + 1;
		(*(CREATE_DEVICE_FN*) (*(int*) d3_Direct3D8 +
							   0x3c))(d3_Direct3D8, slot, 1, hwnd, 0x20, d3d_PresentParams, (int*) &d3_Direct3DDevice8);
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
				d3d_PresentParams,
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
			char* copy_dst_ = (char*) d3d_DeviceCaps;
			const char* copy_src_ = csrc;
			int copy_len_ = ccnt;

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
		if (d3d_CapsMaxActiveLights < 8) {
			d3d_CapsMaxActiveLights = 8;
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
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
		 * the compiler saves the ebx, esi and edi it sees used. Asm because the
		 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
		 * spelling emits this sequence (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset d3_ScreenWidth ; edi = destination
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
		d3d_DeviceType = 1;
		d3_RestoreDeviceResources();
	}
done:
	return d3_Direct3DDevice8 != 0;
}
