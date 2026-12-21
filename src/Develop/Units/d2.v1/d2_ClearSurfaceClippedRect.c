#include <string.h>

extern int d2_LockSurface(char* s);
extern int d3_UnlockSurfaceHandle(void* obj);

typedef struct tagRECT {
	int left;
	int top;
	int right;
	int bottom;
} RECT;

typedef struct tagDDBLTFX {
	int dwSize;
	int dwDDFX;
	int dwROP;
	int dwDDROP;
	int dwRotationAngle;
	int dwZBufferOpCode;
	int dwZBufferLow;
	int dwZBufferHigh;
	int dwZBufferBaseDest;
	int dwZDestConstBitDepth;
	int dwZDestConst;
	int dwZSrcConstBitDepth;
	int dwZSrcConst;
	int dwAlphaEdgeBlendBitDepth;
	int dwAlphaEdgeBlend;
	int dwReserved;
	int dwAlphaDestConstBitDepth;
	int dwAlphaDestConst;
	int dwAlphaSrcConstBitDepth;
	int dwAlphaSrcConst;
	int dwFillColor;
	int ddckDestColorkeyLow;
	int ddckDestColorkeyHigh;
	int ddckSrcColorkeyLow;
	int ddckSrcColorkeyHigh;
} DDBLTFX;

typedef int(__stdcall* BLTPROC)(void* self, RECT* dest, void* src, RECT* srcRect, unsigned long flags, DDBLTFX* fx);
/* ADDRESS: GOLD 0x004797c0 */
/* ADDRESS: GOLDDE 0x004797d0 */
int d2_ClearSurfaceClippedRect(int x, int y, int width, int height, char* surface)
{
	DDBLTFX fx;
	RECT rc;
	int handle;

	if (surface == 0) {
		return 0;
	}

	handle = *(int*) (surface + 0x34);
	if (handle != 0) {
		d3_UnlockSurfaceHandle(surface);
	}

	if (*(int*) (surface + 0x20) == 0) {
		memset(*(void**) (surface + 0x1c), 0, *(int*) (surface + 0xc) * *(int*) (surface + 8));
	}
	else {
		if (x < *(int*) (surface + 0x24)) {
			x = *(int*) (surface + 0x24);
		}
		rc.left = x;
		rc.top = y;
		rc.right = rc.left + width;
		rc.bottom = y + height;
		if (rc.right > *(int*) (surface + 4) - 1) {
			rc.right = *(int*) (surface + 4);
		}
		if (rc.bottom > *(int*) (surface + 8) - 1) {
			rc.bottom = *(int*) (surface + 8);
		}
		if (rc.left < *(int*) (surface + 4) && y < *(int*) (surface + 8)) {
			memset(&fx, 0, sizeof(fx));
			fx.dwFillColor = 0;
			fx.dwSize = sizeof(fx);
			(*(BLTPROC*) (*(int*) (*(int*) (surface + 0x20)) +
						  0x14))(*(void**) (surface + 0x20), &rc, 0, 0, 0x1000400, &fx);
		}
	}

	if (handle != 0) {
		d2_LockSurface(surface);
		return 1;
	}
	d3_UnlockSurfaceHandle(surface);
	return 1;
}
