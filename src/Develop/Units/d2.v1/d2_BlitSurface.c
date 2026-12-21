#include <string.h>

int d2_BuildQuadVertices(int x, int y, int w, int h, void* out);
void d3_SetRenderMaterialState(int alpha, int flags, int color, int test, int cull);

typedef struct BlitSurf BlitSurf;
typedef struct BlitSurf {
	char pad0[0xc];
	int pitch;
	int f10;
	unsigned char bpp;
	char pad15[3];
	int f18;
	char* bits;
#if defined(REBREW_GOLD)
	struct BlitDirectDrawSurface* a;
	int left;
	int top;
	int right;
	int bottom;
	int locked;
	int f38;
	int flag;
#else
	void* a;
	void* b;
	char pad28[4];
	int left;
	int top;
	int right;
	int bottom;
	int locked;
	char pad40[4];
	int flag;
#endif
} BlitSurf;

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_d3d.h"

typedef struct BlitRect {
	int left;
	int top;
	int right;
	int bottom;
} BlitRect;

typedef struct BlitDirectDrawSurface BlitDirectDrawSurface;
typedef struct BlitDirectDrawVtable {
	void* entries[5];
	int(__stdcall* Blt)(
		BlitDirectDrawSurface* dst,
		BlitRect* area,
		BlitDirectDrawSurface* src,
		BlitRect* source,
		unsigned long flags,
		void* effects
	);
} BlitDirectDrawVtable;

struct BlitDirectDrawSurface {
	BlitDirectDrawVtable* vtable;
};

int d2_LockSurface(char* s);
int d3_UnlockSurfaceHandle(void* s);
#else
int d2_LockSurface(BlitSurf* s);
int d2_UnlockSurface(BlitSurf* s);
int d2_BlitSurfaceCore(int x, int y, int w, int h, BlitSurf* src, int sx, int sy, BlitSurf* dst);
#endif
int d2_BlitSurface(int x, int y, int w, int h, BlitSurf* src, int sx, int sy, BlitSurf* dst, int flags);

/* ADDRESS: GOLD 0x00479140 */
/* ADDRESS: GOLDTL 0x004763e0 */
/* ADDRESS: GOLDDETL 0x00468790 */
/* ADDRESS: GOLDDE 0x00479150 */
int d2_BlitSurface(int x, int y, int w, int h, BlitSurf* src, int sx, int sy, BlitSurf* dst, int flags)
{
#if defined(REBREW_GOLD)
	BlitRect destination;
	BlitRect source;
	unsigned long blit_flags;
#else
	unsigned char shift = 3;
#endif
	int dstLocked;
	int srcLocked;
	int sbase;
	int dbase;

	if (sy < dst->top) {
		y += dst->top - sy;
		h -= dst->top - sy;
		sy = dst->top;
	}
	if (sx < dst->left) {
		x += dst->left - sx;
		w -= dst->left - sx;
		sx = dst->left;
	}
	if (y < src->top) {
		h -= src->top - y;
		y = src->top;
	}
	if (x < src->left) {
		w -= src->left - x;
		x = src->left;
	}
	if (sy + h > dst->bottom) {
		h = dst->bottom - sy;
	}
	if (y + h > src->bottom) {
		h = src->bottom - y;
	}
	if (sx + w > dst->right) {
		w = dst->right - sx;
	}
	if (x + w > src->right) {
		w = src->right - x;
	}
	if (h <= 0 || w <= 0) {
		return 0;
	}
#if defined(REBREW_GOLD)
	sbase = src->pitch * y + (src->bpp >> 3) * x;
	dbase = dst->pitch * sy + (dst->bpp >> 3) * sx;
	dstLocked = dst->locked;
	if ((srcLocked = src->locked, dst->a != 0) && src->a != 0 && dst->flag == 0 && src->flag == 0) {
		if (dstLocked) {
			d3_UnlockSurfaceHandle(dst);
		}
		if (src->locked) {
			d3_UnlockSurfaceHandle(src);
		}

		source.top = y;
		source.bottom = y + h;
		source.left = x;
		source.right = x + w;
		destination.right = sx + w;
		destination.bottom = sy + h;
		destination.left = sx;
		destination.top = sy;
		blit_flags = 0x1000000UL;
		if (flags & 1) {
			blit_flags = 0x1008000UL;
		}
		if (dst->a->vtable->Blt(dst->a, &destination, src->a, &source, blit_flags, 0) != 0) {
			return 0;
		}
		if (d3d_LastResult != (int) 0x80004001) {
			goto restore_locks;
		}
		dst->flag = 1;
		src->flag = 1;
		d2_LockSurface((char*) dst);
		d2_LockSurface((char*) src);
		for (y = 0; y < h; y++) {
			memcpy(dst->bits + dst->pitch * y + dbase, src->bits + src->pitch * y + sbase, (src->bpp >> 3) * w);
		}
		goto restore_locks;
	}
	d2_LockSurface((char*) dst);
	d2_LockSurface((char*) src);
	for (y = 0; y < h; y++) {
		memcpy(dst->bits + dst->pitch * y + dbase, src->bits + src->pitch * y + sbase, (src->bpp >> 3) * w);
	}
restore_locks:
	if (dstLocked) {
		d2_LockSurface((char*) dst);
	}
	else {
		d3_UnlockSurfaceHandle(dst);
	}
	if (srcLocked) {
		d2_LockSurface((char*) src);
	}
	else {
		d3_UnlockSurfaceHandle(src);
	}
#else
	dstLocked = dst->locked;
	srcLocked = src->locked;
	sbase = src->pitch * y + (src->bpp >> 3) * x;
	dbase = dst->pitch * sy + (dst->bpp >> 3) * sx;
	if (((dst->a != 0 && src->a != 0) || (dst->b != 0 && src->b != 0)) && dst->flag == 0 && src->flag == 0) {
		if (d2_BlitSurfaceCore(x, y, w, h, src, sx, sy, dst) == 0) {
			return 0;
		}
	}
	else if (d2_LockSurface(dst) != 0 && d2_LockSurface(src) != 0) {
		sbase = src->pitch * y + (src->bpp >> 3) * x;
		dbase = dst->pitch * sy + (dst->bpp >> shift) * sx;
		for (y = 0; y < h; y++) {
			memcpy(dst->bits + dst->pitch * y + dbase, src->pitch * y + sbase + src->bits, (src->bpp >> 3) * w);
		}
	}
	if (dstLocked) {
		d2_LockSurface(dst);
	}
	else {
		d2_UnlockSurface(dst);
	}
	if (srcLocked) {
		d2_LockSurface(src);
	}
	else {
		d2_UnlockSurface(src);
	}
#endif
	return 1;
}
