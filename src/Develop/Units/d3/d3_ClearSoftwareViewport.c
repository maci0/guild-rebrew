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
		return 0;
	}

	mode = *(int*) 0x14635ac;
	if (mode > 4) {
		goto done;
	}

	switch (mode) {
	case 0:
	case 1:
		dest = *(unsigned char**) 0x1463584;
		if (!dest) {
			return 0;
		}
		p = dest;
		bytes = *(unsigned int*) 0x146358c;
		rem = bytes & 3;
		bytes -= rem;
		if (bytes > 0) {
			count = bytes >> 2;
			do {
				*p++ = 0;
				*p++ = 0;
				*p++ = 0;
				*p++ = 0;
			} while (--count);
		}
		count = rem;
		if (count > 0) {
			do {
				*p++ = 0;
			} while (--count);
		}
		goto done;

	case 2:
		rect = *(int**) 0x1463584;
		if (!rect) {
			return 0;
		}
		x = rect[0];
		y = rect[1];
		right = rect[2];
		bottom = rect[3];
		stride = *(int*) 0x1463568;
		pitch = *(int*) 0x1464fac;
		width = right - x;
		p = *(unsigned char**) 0x1463584 + y * pitch + x * stride;
		if (y >= bottom) {
			goto done;
		}
		row = y;
		do {
			q = p;
			count = (unsigned int) width;
			if (count > 0) {
				do {
					*q++ = 0;
				} while (--count);
			}
			p = q + pitch - width * stride;
			row++;
		} while (row < bottom);
		goto done;

	case 3:
		rect = *(int**) 0x1463584;
		if (!rect) {
			return 0;
		}
		x = rect[0];
		y = rect[1];
		right = rect[2];
		bottom = rect[3];
		stride = *(int*) 0x1463568;
		pitch = *(int*) 0x1464fac;
		width = right - x;
		p = *(unsigned char**) 0x1463584 + y * pitch + x * stride;
		if (y >= bottom) {
			goto done;
		}
		row = y;
		do {
			q = p;
			count = (unsigned int) width;
			if (count > 0) {
				do {
					*q++ = 0;
				} while (--count);
			}
			p = q + pitch - width * stride;
			row++;
		} while (row < bottom);
		goto done;

	case 4:
		surface = *(int*) 0x631208;
		if (!surface) {
			return 0;
		}
		rect = *(int**) 0x1463584;
		if (!rect) {
			return 0;
		}
		x = rect[0];
		y = rect[1];
		right = rect[2];
		bottom = rect[3];
		stride = *(int*) 0x1463568;
		pitch = *(int*) 0x1464fac;
		width = right - x;
		p = *(unsigned char**) 0x1463584 + y * pitch + x * stride;
		if (y >= bottom) {
			goto done;
		}
		row = y;
		do {
			q = p;
			count = (unsigned int) width;
			if (count > 0) {
				do {
					*q++ = 0;
				} while (--count);
			}
			p = q - pitch + width * stride;
			row++;
		} while (row < bottom);
		goto done;
	}

done:
	*(unsigned char*) 0x631222 = 1;
	return 0;
}

typedef int (__stdcall* DD_PRESENT_BLT)(void*, RECT*, void*, RECT*, unsigned int, void*);
typedef int (__stdcall* DD_PRESENT_FLIP)(void*, void*, unsigned int);

/* Inferred name: presents software, windowed DirectDraw or flipping buffers. */
/* ADDRESS: GOLD 0x0041e390 */
void dd_PresentDrawingBuffer(void)
{
	unsigned int flipFlags;
	unsigned int pad;
	void* buffer;
	void* primary;
	int result;
	RECT destination;
	RECT source;
	POINT origin;
	size_t n;

	flipFlags = *(unsigned char*) 0x631221 ? 1 : 9;
	pad = 0;
	*(unsigned char*) 0x631222 = 0;
	*(unsigned char*) 0x631223 = 0;
	switch (*(int*) 0x14635ac) {
	case 4:
		buffer = dd_LockPrimarySurface(*(void**) 0x631208);
		if (buffer == 0) {
			break;
		}
		n = *(unsigned int*) 0x146358c;
		if (n > 3) {
			memcpy(buffer, *(void**) 0x1463584, n & ~3u);
			memcpy((char*) buffer + (n & ~3u), (char*) *(void**) 0x1463584 + (n & ~3u), n & 3);
		}
		else {
			memcpy(buffer, *(void**) 0x1463584, n);
		}
		d3_UnlockSurface(*(void**) 0x631208);
		do {
			primary = *(void**) 0x631210;
			result = ((DD_PRESENT_FLIP) (*(void***) primary)[11])(primary, 0, flipFlags);
			if (result == 0) {
				*(int*) 0x63120c = *(int*) 0x63120c == 0;
				return;
			}
			if (result != (int) 0x887601c2) {
				return;
			}
		} while (dd_RestoreAllSurfacesIfActive());
		return;
	case 3:
		do {
			primary = *(void**) 0x631210;
			result = ((DD_PRESENT_FLIP) (*(void***) primary)[11])(primary, 0, flipFlags);
			if (result == 0) {
				*(int*) 0x63120c = *(int*) 0x63120c == 0;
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
			break;
		}
		n = *(unsigned int*) 0x146358c;
		if (n > 3) {
			memcpy(buffer, *(void**) 0x1463584, n & ~3u);
			memcpy((char*) buffer + (n & ~3u), (char*) *(void**) 0x1463584 + (n & ~3u), n & 3);
		}
		else {
			memcpy(buffer, *(void**) 0x1463584, n);
		}
		d3_UnlockSurface(*(void**) 0x631208);
		GetClientRect(*(HWND*) 0x1463574, &destination);
		origin.x = origin.y = 0;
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
	case 1:
		GetClientRect(*(HWND*) 0x1463574, &destination);
		origin.x = origin.y = 0;
		ClientToScreen(*(HWND*) 0x1463574, &origin);
		OffsetRect(&destination, origin.x, origin.y);
		source.left = source.top = 0;
		source.right = *(int*) 0x1463598;
		source.bottom = *(int*) 0x1463594;
		primary = *(void**) 0x631210;
		((DD_PRESENT_BLT) (*(void***) primary)[5])(primary, &destination, *(void**) 0x631208, &source, 0x1000200, 0);
		return;
	case 0: {
		HDC dc;
		HDC memoryDC;
		HGDIOBJ oldBitmap;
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
	{
		do {
			primary = *(void**) 0x631210;
			result = ((DD_PRESENT_FLIP) (*(void***) primary)[11])(primary, 0, flipFlags);
			if (result == 0) {
				*(int*) 0x63120c = *(int*) 0x63120c == 0;
				return;
			}
			if (result != (int) 0x887601c2) {
				return;
			}
		} while (dd_RestoreAllSurfacesIfActive());
	}
}
