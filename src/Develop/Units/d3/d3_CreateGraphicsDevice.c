/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#pragma optimize("y", off)
#include "Develop/Units/d3/display_adapter_info.h"

#include <stdlib.h>
#include <string.h>
typedef int (*INDEXFN)(int count, int ptr);
typedef int(__stdcall* VTBLFN)(void* self, int a, int b, int c, int d, void* rec, int* out);

extern char d3_ShowDisplaySetupDialog(int a, int b);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4186b0: addresses read from its body (D18) */
#define DIRECT3D_INTERFACE_VA 0x65f0fc
#else
#define DIRECT3D_INTERFACE_VA 0x6b5ddc
#endif
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x4186b0: paired native operands (D18) */
#define DISPLAY_ADAPTER_TABLE_VA 0x65f0f0
#define DEVICE_TYPE_VA 0x147362c
#define PRESENT_WINDOW_HANDLE_VA 0x1473630
#define SELECTED_DEVICE_CAPS_VA 0x1473640
#define CAPS_MAX_ACTIVE_LIGHTS_VA ((int) &d3d_CapsMaxActiveLights)
#define PRESENT_BACK_BUFFER_HEIGHT_VA 0x1473724
#define PRESENT_BACK_BUFFER_FORMAT_VA 0x1473728
#define PRESENT_BACK_BUFFER_COUNT_VA 0x147372c
#define PRESENT_MULTISAMPLE_TYPE_VA 0x1473730
#define PRESENT_SWAP_EFFECT_VA 0x1473734
#define PRESENT_DEVICE_WINDOW_VA 0x1473738
#define PRESENT_WINDOWED_VA 0x147373c
#define PRESENT_AUTO_DEPTH_STENCIL_ENABLED_VA 0x1473740
#define PRESENT_AUTO_DEPTH_STENCIL_FORMAT_VA 0x1473744
#define PRESENT_FLAGS_VA 0x1473748
#define PRESENT_REFRESH_RATE_VA 0x147374c
#define PRESENT_INTERVAL_VA 0x1473750
#define SELECTED_DISPLAY_MODE_VA 0x1473760
#else
#define DISPLAY_ADAPTER_TABLE_VA 0x6b5dd0
#define DEVICE_TYPE_VA 0x14ce72c
#define PRESENT_WINDOW_HANDLE_VA 0x14ce730
#define SELECTED_DEVICE_CAPS_VA 0x14ce740
#define CAPS_MAX_ACTIVE_LIGHTS_VA ((int) &d3d_CapsMaxActiveLights)
#define PRESENT_BACK_BUFFER_HEIGHT_VA 0x14ce824
#define PRESENT_BACK_BUFFER_FORMAT_VA 0x14ce828
#define PRESENT_BACK_BUFFER_COUNT_VA 0x14ce82c
#define PRESENT_MULTISAMPLE_TYPE_VA 0x14ce830
#define PRESENT_SWAP_EFFECT_VA 0x14ce834
#define PRESENT_DEVICE_WINDOW_VA 0x14ce838
#define PRESENT_WINDOWED_VA 0x14ce83c
#define PRESENT_AUTO_DEPTH_STENCIL_ENABLED_VA 0x14ce840
#define PRESENT_AUTO_DEPTH_STENCIL_FORMAT_VA 0x14ce844
#define PRESENT_FLAGS_VA 0x14ce848
#define PRESENT_REFRESH_RATE_VA 0x14ce84c
#define PRESENT_INTERVAL_VA 0x14ce850
#define SELECTED_DISPLAY_MODE_VA 0x14ce860
#endif
/* ADDRESS: GOLDTL 0x0041a970 */
/* ADDRESS: GOLDDETL 0x004186b0 */
char d3_CreateGraphicsDevice(int hwnd, INDEXFN indexCallback, unsigned char windowed, unsigned char triple_buffer)
{
	int ready;
	int slot;
	int best;
	int index;
	int pos[4];
	unsigned int i;
	int dist;
	signed char found;
	char ok;
	unsigned char* rec;
	int* entry;
	char* csrc;
	int ccnt;

	ready = *(int*) DIRECT3D_INTERFACE_VA;
	*(int*) PRESENT_WINDOW_HANDLE_VA = hwnd;
	if (ready == 0 || d3_DisplayAdapterCount <= 0) {
		goto done;
	}
	slot = -1;
	d3_WindowedModeFlag = (indexCallback != 0);
	found = d3_LoadSavedDisplayConfig((unsigned int*) &slot, pos);
	while (!found) {
		if (!d3_ShowDisplaySetupDialog(0, hwnd)) {
			break;
		}
		found = d3_LoadSavedDisplayConfig((unsigned int*) &slot, pos);
	}
	if (slot < 0) {
		slot = 0;
		entry = *(int**) (*(int*) DISPLAY_ADAPTER_TABLE_VA + 0x504);
		pos[0] = entry[0];
		pos[1] = entry[1];
		pos[2] = entry[2];
		pos[3] = entry[3];
	}
	if (indexCallback) {
		index = indexCallback(
			*(int*) (*(int*) DISPLAY_ADAPTER_TABLE_VA + slot * 0x508 + 0x500),
			*(int*) (*(int*) DISPLAY_ADAPTER_TABLE_VA + slot * 0x508 + 0x504)
		);
		if (index < 0 || (rec = (unsigned char*) (*(int*) DISPLAY_ADAPTER_TABLE_VA + slot * 0x508),
						  index >= *(int*) (rec + 0x500))) {
			return 0;
		}
	}
	else {
		rec = (unsigned char*) (*(int*) DISPLAY_ADAPTER_TABLE_VA + slot * 0x508);
		best = 0x40000000;
		entry = *(int**) (rec + 0x504);
		for (i = 0; i < *(unsigned int*) (rec + 0x500); i++, entry += 4) {
			dist = abs(pos[3] - entry[3]) + 4 * (abs(pos[1] - entry[1]) + abs(pos[0] - entry[0]));
			if (dist < best) {
				best = dist;
				index = i;
				if (dist == 0) {
					break;
				}
			}
		}
	}
	entry = (int*) (*(int*) (rec + 0x504) + index * 0x10);
	pos[0] = entry[0];
	pos[1] = entry[1];
	pos[3] = entry[3];
	pos[2] = entry[2];
	*(int*) PRESENT_BACK_BUFFER_HEIGHT_VA = pos[1];
	*(int*) &d3d_PresentParams = pos[0];
	*(int*) PRESENT_BACK_BUFFER_FORMAT_VA = pos[3];
	*(int*) PRESENT_BACK_BUFFER_COUNT_VA = triple_buffer + 1;
	*(int*) PRESENT_AUTO_DEPTH_STENCIL_ENABLED_VA = pos[2] != 0;
	*(int*) PRESENT_AUTO_DEPTH_STENCIL_FORMAT_VA = pos[2];
	*(int*) PRESENT_WINDOWED_VA = windowed;
	*(int*) PRESENT_FLAGS_VA = 0;
	*(int*) PRESENT_INTERVAL_VA = 0;
	*(int*) PRESENT_REFRESH_RATE_VA = 0;
	*(int*) PRESENT_DEVICE_WINDOW_VA = hwnd;
	*(int*) PRESENT_MULTISAMPLE_TYPE_VA = 0;
	*(int*) PRESENT_SWAP_EFFECT_VA = 1;
	ok = *(unsigned int*) (rec + 0x4cc) >= 8 && (*(unsigned int*) (rec + 0x4c8) & 8) &&
		 (*(unsigned int*) (rec + 0x4c8) & 0x10);
	*(int*) &d3_Direct3DDevice8 = 0;
	if (ok) {
		(*(VTBLFN*) (*(int*) (*(int*) DIRECT3D_INTERFACE_VA) + 0x3c))(
			(void*) *(int*) DIRECT3D_INTERFACE_VA,
			slot,
			1,
			hwnd,
			0x50,
			(void*) &d3d_PresentParams,
			(int*) &d3_Direct3DDevice8
		);
		if (*(int*) &d3_Direct3DDevice8) {
			goto success;
		}
		if (triple_buffer) {
			(*(VTBLFN*) (*(int*) (*(int*) DIRECT3D_INTERFACE_VA) + 0x3c))(
				(void*) *(int*) DIRECT3D_INTERFACE_VA,
				slot,
				1,
				hwnd,
				0x50,
				(void*) &d3d_PresentParams,
				(int*) &d3_Direct3DDevice8
			);
			if (*(int*) &d3_Direct3DDevice8) {
				goto success;
			}
		}
		*(int*) PRESENT_BACK_BUFFER_COUNT_VA = triple_buffer + 1;
		(*(VTBLFN*) (*(int*) (*(int*) DIRECT3D_INTERFACE_VA) + 0x3c))(
			(void*) *(int*) DIRECT3D_INTERFACE_VA,
			slot,
			1,
			hwnd,
			0x40,
			(void*) &d3d_PresentParams,
			(int*) &d3_Direct3DDevice8
		);
		if (*(int*) &d3_Direct3DDevice8) {
			goto success;
		}
		if (triple_buffer) {
			(*(VTBLFN*) (*(int*) (*(int*) DIRECT3D_INTERFACE_VA) + 0x3c))(
				(void*) *(int*) DIRECT3D_INTERFACE_VA,
				slot,
				1,
				hwnd,
				0x40,
				(void*) &d3d_PresentParams,
				(int*) &d3_Direct3DDevice8
			);
			if (*(int*) &d3_Direct3DDevice8) {
				goto success;
			}
		}
	}
	*(int*) PRESENT_BACK_BUFFER_COUNT_VA = triple_buffer + 1;
	(*(VTBLFN*) (*(int*) (*(int*) DIRECT3D_INTERFACE_VA) + 0x3c))(
		(void*) *(int*) DIRECT3D_INTERFACE_VA,
		slot,
		1,
		hwnd,
		0x20,
		(void*) &d3d_PresentParams,
		(int*) &d3_Direct3DDevice8
	);
	if (*(int*) &d3_Direct3DDevice8) {
		goto success;
	}
	if (!triple_buffer) {
		goto done;
	}
	(*(VTBLFN*) (*(int*) (*(int*) DIRECT3D_INTERFACE_VA) + 0x3c))(
		(void*) *(int*) DIRECT3D_INTERFACE_VA,
		slot,
		1,
		hwnd,
		0x20,
		(void*) &d3d_PresentParams,
		(int*) &d3_Direct3DDevice8
	);
	if (!*(int*) &d3_Direct3DDevice8) {
		goto done;
	}
success:
	ccnt = 0xd4;
	csrc = (char*) (*(int*) DISPLAY_ADAPTER_TABLE_VA + slot * 0x508 + 0x42c);
	/* Reviewed original operand-homed copy (inline fill/copy block). */
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (SELECTED_DEVICE_CAPS_VA);
		const char* copy_src_ = (const char*) (csrc);
		int copy_len_ = (int) (ccnt);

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
		mov edi, SELECTED_DEVICE_CAPS_VA ; edi = destination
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
	if (*(unsigned int*) CAPS_MAX_ACTIVE_LIGHTS_VA < 8) {
		*(int*) CAPS_MAX_ACTIVE_LIGHTS_VA = 8;
	}
	ccnt = 0x10;
	csrc = (char*) pos;
	/* Reviewed original operand-homed copy (inline fill/copy block). */
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (SELECTED_DISPLAY_MODE_VA);
		const char* copy_src_ = (const char*) (csrc);
		int copy_len_ = (int) (ccnt);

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
		mov edi, SELECTED_DISPLAY_MODE_VA ; edi = destination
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
	*(int*) DEVICE_TYPE_VA = 1;
	d3_RestoreDeviceResources();
done:
	return *(int*) &d3_Direct3DDevice8 != 0;
}
