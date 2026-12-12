/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#pragma optimize("y", off)
#include <stdlib.h>
#include <string.h>
typedef int (*INDEXFN)(int count, int ptr);
typedef int (__stdcall *VTBLFN)(void *self, int a, int b, int c, int d,
	void *rec, int *out);

extern char d3_ShowDisplaySetupDialog(int a, int b);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4186b0: addresses read from its body (D18) */
#define ADDR_6B5DDC 0x65f0fc
#else
#define ADDR_6B5DDC 0x6b5ddc
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x4186b0: paired native operands (D18) */
#define ADDR_6B5DD0 0x65f0f0
#define ADDR_14CE72C 0x147362c
#define ADDR_14CE730 0x1473630
#define ADDR_14CE740 0x1473640
#define ADDR_14CE7E0 0x14736e0
#define ADDR_14CE824 0x1473724
#define ADDR_14CE828 0x1473728
#define ADDR_14CE82C 0x147372c
#define ADDR_14CE830 0x1473730
#define ADDR_14CE834 0x1473734
#define ADDR_14CE838 0x1473738
#define ADDR_14CE83C 0x147373c
#define ADDR_14CE840 0x1473740
#define ADDR_14CE844 0x1473744
#define ADDR_14CE848 0x1473748
#define ADDR_14CE84C 0x147374c
#define ADDR_14CE850 0x1473750
#define ADDR_14CE860 0x1473760
#else
#define ADDR_6B5DD0 0x6b5dd0
#define ADDR_14CE72C 0x14ce72c
#define ADDR_14CE730 0x14ce730
#define ADDR_14CE740 0x14ce740
#define ADDR_14CE7E0 0x14ce7e0
#define ADDR_14CE824 0x14ce824
#define ADDR_14CE828 0x14ce828
#define ADDR_14CE82C 0x14ce82c
#define ADDR_14CE830 0x14ce830
#define ADDR_14CE834 0x14ce834
#define ADDR_14CE838 0x14ce838
#define ADDR_14CE83C 0x14ce83c
#define ADDR_14CE840 0x14ce840
#define ADDR_14CE844 0x14ce844
#define ADDR_14CE848 0x14ce848
#define ADDR_14CE84C 0x14ce84c
#define ADDR_14CE850 0x14ce850
#define ADDR_14CE860 0x14ce860
#endif
/* ADDRESS: GOLDTL 0x0041a970 */
/* ADDRESS: GOLDDE 0x004186b0 */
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
	unsigned char *rec;
	int *entry;
	char *csrc;
	int ccnt;

	ready = *(int *) ADDR_6B5DDC;
	*(int *) ADDR_14CE730 = hwnd;
	if (ready == 0 || d3_DisplayAdapterCount <= 0)
		goto done;
	slot = -1;
	d3_WindowedModeFlag = (indexCallback != 0);
	found = d3_LoadSavedDisplayConfig((unsigned int *) &slot, pos);
	while (!found) {
		if (!d3_ShowDisplaySetupDialog(0, hwnd))
			break;
		found = d3_LoadSavedDisplayConfig((unsigned int *) &slot, pos);
	}
	if (slot < 0) {
		slot = 0;
		entry = *(int **) (*(int *) ADDR_6B5DD0 + 0x504);
		pos[0] = entry[0];
		pos[1] = entry[1];
		pos[2] = entry[2];
		pos[3] = entry[3];
	}
	if (indexCallback) {
		index = indexCallback(*(int *) (*(int *) ADDR_6B5DD0 + slot * 0x508 + 0x500),
			*(int *) (*(int *) ADDR_6B5DD0 + slot * 0x508 + 0x504));
		if (index < 0 || (rec = (unsigned char *) (*(int *) ADDR_6B5DD0 + slot * 0x508),
			index >= *(int *) (rec + 0x500)))
			return 0;
	} else {
		rec = (unsigned char *) (*(int *) ADDR_6B5DD0 + slot * 0x508);
		best = 0x40000000;
		entry = *(int **) (rec + 0x504);
		for (i = 0; i < *(unsigned int *) (rec + 0x500); i++, entry += 4) {
			dist = abs(pos[3] - entry[3])
				+ 4 * (abs(pos[1] - entry[1]) + abs(pos[0] - entry[0]));
			if (dist < best) {
				best = dist;
				index = i;
				if (dist == 0)
					break;
			}
		}
	}
	entry = (int *) (*(int *) (rec + 0x504) + index * 0x10);
	pos[0] = entry[0];
	pos[1] = entry[1];
	pos[2] = entry[2];
	pos[3] = entry[3];
	*(int *) ADDR_14CE828 = pos[3];
	*(int *) &d3d_PresentParams = pos[0];
	*(int *) ADDR_14CE824 = pos[1];
	*(int *) ADDR_14CE844 = pos[2];
	*(int *) ADDR_14CE840 = pos[2] != 0;
	*(int *) ADDR_14CE82C = triple_buffer + 1;
	*(int *) ADDR_14CE83C = windowed;
	*(int *) ADDR_14CE848 = 0;
	*(int *) ADDR_14CE850 = 0;
	*(int *) ADDR_14CE84C = 0;
	*(int *) ADDR_14CE838 = hwnd;
	*(int *) ADDR_14CE830 = 0;
	*(int *) ADDR_14CE834 = 1;
	ok = *(unsigned int *) (rec + 0x4cc) >= 8
		&& (*(unsigned int *) (rec + 0x4c8) & 8)
		&& (*(unsigned int *) (rec + 0x4c8) & 0x10);
	*(int *) &d3_Direct3DDevice8 = 0;
	if (ok) {
		(*(VTBLFN *) (*(int *) (*(int *) ADDR_6B5DDC) + 0x3c))(
			(void *) *(int *) ADDR_6B5DDC, slot, 1, hwnd, 0x50,
			(void *) &d3d_PresentParams, (int *) &d3_Direct3DDevice8);
		if (*(int *) &d3_Direct3DDevice8)
			goto success;
		if (triple_buffer) {
			(*(VTBLFN *) (*(int *) (*(int *) ADDR_6B5DDC) + 0x3c))(
				(void *) *(int *) ADDR_6B5DDC, slot, 1, hwnd, 0x50,
				(void *) &d3d_PresentParams, (int *) &d3_Direct3DDevice8);
			if (*(int *) &d3_Direct3DDevice8)
				goto success;
		}
		*(int *) ADDR_14CE82C = triple_buffer + 1;
		(*(VTBLFN *) (*(int *) (*(int *) ADDR_6B5DDC) + 0x3c))(
			(void *) *(int *) ADDR_6B5DDC, slot, 1, hwnd, 0x40,
			(void *) &d3d_PresentParams, (int *) &d3_Direct3DDevice8);
		if (*(int *) &d3_Direct3DDevice8)
			goto success;
		if (triple_buffer) {
			(*(VTBLFN *) (*(int *) (*(int *) ADDR_6B5DDC) + 0x3c))(
				(void *) *(int *) ADDR_6B5DDC, slot, 1, hwnd, 0x40,
				(void *) &d3d_PresentParams, (int *) &d3_Direct3DDevice8);
			if (*(int *) &d3_Direct3DDevice8)
				goto success;
		}
	}
	*(int *) ADDR_14CE82C = triple_buffer + 1;
	(*(VTBLFN *) (*(int *) (*(int *) ADDR_6B5DDC) + 0x3c))(
		(void *) *(int *) ADDR_6B5DDC, slot, 1, hwnd, 0x20,
		(void *) &d3d_PresentParams, (int *) &d3_Direct3DDevice8);
	if (*(int *) &d3_Direct3DDevice8)
		goto success;
	if (!triple_buffer)
		goto done;
	(*(VTBLFN *) (*(int *) (*(int *) ADDR_6B5DDC) + 0x3c))(
		(void *) *(int *) ADDR_6B5DDC, slot, 1, hwnd, 0x20,
		(void *) &d3d_PresentParams, (int *) &d3_Direct3DDevice8);
	if (!*(int *) &d3_Direct3DDevice8)
		goto done;
success:
	ccnt = 0xd4;
	csrc = (char *) (*(int *) ADDR_6B5DD0 + slot * 0x508 + 0x42c);
	/* Reviewed original operand-homed copy (inline fill/copy block). */
	__asm {
		mov edi, ADDR_14CE740
		mov esi, csrc
		mov ebx, ccnt
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep movsb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep movsd
	L1:
		add ecx, ebx
		rep movsb
	}
	if (*(unsigned int *) ADDR_14CE7E0 < 8)
		*(int *) ADDR_14CE7E0 = 8;
	ccnt = 0x10;
	csrc = (char *) pos;
	/* Reviewed original operand-homed copy (inline fill/copy block). */
	__asm {
		mov edi, ADDR_14CE860
		mov esi, csrc
		mov ebx, ccnt
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L2
		rep movsb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep movsd
	L2:
		add ecx, ebx
		rep movsb
	}
	*(int *) ADDR_14CE72C = 1;
	d3_RestoreDeviceResources();
done:
	return *(int *) &d3_Direct3DDevice8 != 0;
}
