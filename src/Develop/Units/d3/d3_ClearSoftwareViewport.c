#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include <windows.h>
#include <string.h>

/* ADDRESS: GOLD 0x0041e100 */
int d3_ClearSoftwareViewport(void)
{
	unsigned char flag;
	int mode;
	unsigned char* dest;
	unsigned char* p;
	unsigned char* q;
	unsigned int bytes;
	unsigned int rem;
	unsigned int count;
	int* rect;
	int x;
	int y;
	int right;
	int bottom;
	int width;
	int stride;
	int pitch;
	int row;
	int surface;

	flag = *(unsigned char*) 0x631222;
	if (flag) {
		return;
	}

	mode = *(int*) 0x14635ac;
	if ((unsigned int) mode > 4) {
		goto done;
	}

	switch (mode) {
	case 0:
	case 1:
		dest = *(unsigned char**) 0x1463584;
		if (!dest) {
			return;
		}
		p = dest;
		q = p + *(unsigned int*) 0x146358c;
		while (p < q) {
			*p++ = 0;
		}
		*(unsigned char*) 0x631222 = 1;
		return;

	case 2:
		rect = *(int**) 0x1463584;
		if (!rect) {
			return;
		}
		x = rect[0];
		y = rect[1];
		right = rect[2];
		bottom = rect[3];
		stride = *(int*) 0x1463568;
		pitch = *(int*) 0x1464fac;
		width = right - x;
		p = *(unsigned char**) 0x1463584 + x * stride + y * pitch;
		if (y >= bottom) {
			goto done;
		}
		row = y;
		do {
			q = p;
			dest = p + width * stride;
			while (q < dest) {
				*q++ = 0;
			}
			p += pitch;
			row++;
		} while (row < bottom);
		*(unsigned char*) 0x631222 = 1;
		return;

	case 3:
		rect = *(int**) 0x1463584;
		if (!rect) {
			return;
		}
		x = rect[0];
		y = rect[1];
		right = rect[2];
		bottom = rect[3];
		stride = *(int*) 0x1463568;
		pitch = *(int*) 0x1464fac;
		width = right - x;
		if (*(int*) 0x14635a0) {
			p = *(unsigned char**) 0x14635a0 + x * stride - y * pitch;
			if (y >= bottom) {
				goto done;
			}
			row = y;
			do {
				q = p;
				dest = p + width * stride;
				while (q < dest) {
					*q++ = 0;
				}
				p -= pitch;
				row++;
			} while (row < bottom);
			*(unsigned char*) 0x631222 = 1;
			return;
		}
		p = *(unsigned char**) 0x1463584 + x * stride + y * pitch;
		if (y >= bottom) {
			goto done;
		}
		row = y;
		do {
			q = p;
			dest = p + width * stride;
			while (q < dest) {
				*q++ = 0;
			}
			p += pitch;
			row++;
		} while (row < bottom);
		*(unsigned char*) 0x631222 = 1;
		return;

	case 4:
		surface = *(int*) 0x631208;
		if (!surface) {
			return;
		}
		rect = *(int**) 0x1463584;
		if (!rect) {
			return;
		}
		x = rect[0];
		y = rect[1];
		right = rect[2];
		bottom = rect[3];
		stride = *(int*) 0x1463568;
		pitch = *(int*) 0x1464fac;
		width = right - x;
		p = *(unsigned char**) 0x1463584 + x * stride + y * pitch;
		if (y >= bottom) {
			goto done;
		}
		row = y;
		do {
			q = p;
			dest = p + width * stride;
			while (q < dest) {
				*q++ = 0;
			}
			p += width * stride - pitch;
			row++;
		} while (row < bottom);
		*(unsigned char*) 0x631222 = 1;
		return;
	}

done:
	*(unsigned char*) 0x631222 = 1;
	return;
}

typedef int (__stdcall* DD_PRESENT_BLT)(void*, RECT*, void*, RECT*, unsigned int, void*);
typedef int (__stdcall* DD_PRESENT_FLIP)(void*, void*, unsigned int);

/* Inferred name: presents software, windowed DirectDraw or flipping buffers. */
/* ADDRESS: GOLD 0x0041e390 */
void dd_PresentDrawingBuffer(void)
{
	volatile unsigned int flipFlags;
	void* buffer;
	void* primary;
	int result;
	int flip;
	int mode;
	POINT origin;
	RECT destination;
	RECT source;
	int n;
	HDC dc;
	HDC memoryDC;
	HGDIOBJ oldBitmap;

	flip = 1;
	flipFlags = flip;
	if (*(unsigned char*) 0x631221 == 0) {
		flipFlags = 9;
		flip = flipFlags;
	}
	mode = *(int*) 0x14635ac;
	*(unsigned char*) 0x631222 = 0;
	*(unsigned char*) 0x631223 = 0;
	switch (mode) {
	case 4:
		buffer = dd_LockPrimarySurface(*(void**) 0x631208);
		if (buffer == 0) {
			return;
		}
		n = *(int*) 0x146358c;
		memcpy((unsigned char*) buffer, *(unsigned char**) 0x1463584, n);
		d3_UnlockSurface(*(void**) 0x631208);
		do {
			primary = *(void**) 0x631210;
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
		buffer = dd_LockPrimarySurface(*(void**) 0x631208);
		if (buffer == 0) {
			goto case3_flip;
		}
		n = *(int*) 0x146358c;
		memcpy((unsigned char*) buffer, *(unsigned char**) 0x1463584, n);
		d3_UnlockSurface(*(void**) 0x631208);
		GetClientRect(*(HWND*) 0x1463574, &destination);
		origin.y = 0;
		origin.x = 0;
		ClientToScreen(*(HWND*) 0x1463574, &origin);
		OffsetRect(&destination, origin.x, origin.y);
		do {
			primary = *(void**) 0x631210;
			result =
				((DD_PRESENT_BLT) (*(void***) primary)[5])(primary, &destination, *(void**) 0x631208, 0, 0x1000000, 0);
			if (result == 0) {
				return;
			}
			if (result != (int) 0x887601c2) {
				return;
			}
		} while (dd_RestoreAllSurfacesIfActive());
		return;
	case 3:
	case3_flip:
		do {
			primary = *(void**) 0x631210;
			result = ((DD_PRESENT_FLIP) (*(void***) primary)[11])(primary, 0, flip);
			if (result == 0) {
				*(int*) 0x63120c = !*(int*) 0x63120c;
				return;
			}
			if (result != (int) 0x887601c2) {
				return;
			}
		} while (dd_RestoreAllSurfacesIfActive());
		return;
	case 1:
		GetClientRect(*(HWND*) 0x1463574, &destination);
		origin.y = 0;
		origin.x = 0;
		ClientToScreen(*(HWND*) 0x1463574, &origin);
		OffsetRect(&destination, origin.x, origin.y);
		source.bottom = *(int*) 0x1463594;
		source.right = *(int*) 0x1463598;
		source.top = 0;
		source.left = 0;
		primary = *(void**) 0x631210;
		((DD_PRESENT_BLT) (*(void***) primary)[5])(primary, &destination, *(void**) 0x631208, &source, 0x1000200, 0);
		return;
	case 0: {
		dc = GetDC(*(HWND*) 0x1463574);
		memoryDC = CreateCompatibleDC(dc);
		oldBitmap = SelectObject(memoryDC, *(HGDIOBJ*) 0x14650e0);
		BitBlt(dc, 0, 0, *(int*) 0x1463598, *(int*) 0x1463594, memoryDC, 0, 0, 0xcc0020);
		ReleaseDC(*(HWND*) 0x1463574, dc);
		SelectObject(memoryDC, oldBitmap);
		DeleteDC(memoryDC);
	}
		return;
	}
}
