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
int d2_BlitSurfaceCore(int src_x, int src_y, int width, int height, BlitSurf* src, int dst_x, int dst_y, BlitSurf* dst);
#endif
int d2_BlitSurface(
	int src_x,
	int src_y,
	int width,
	int height,
	BlitSurf* src,
	int dst_x,
	int dst_y,
	BlitSurf* dst,
	int flags
);

/* ADDRESS: GOLD 0x00479140 */
/* ADDRESS: GOLDTL 0x004763e0 */
/* ADDRESS: GOLDDETL 0x00468790 */
int d2_BlitSurface(
	int src_x,
	int src_y,
	int width,
	int height,
	BlitSurf* src,
	int dst_x,
	int dst_y,
	BlitSurf* dst,
	int flags
)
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

	if (dst_y < dst->top) {
		src_y += dst->top - dst_y;
		height -= dst->top - dst_y;
		dst_y = dst->top;
	}
	if (dst_x < dst->left) {
		src_x += dst->left - dst_x;
		width -= dst->left - dst_x;
		dst_x = dst->left;
	}
	if (src_y < src->top) {
		height -= src->top - src_y;
		src_y = src->top;
	}
	if (src_x < src->left) {
		width -= src->left - src_x;
		src_x = src->left;
	}
	if (dst_y + height > dst->bottom) {
		height = dst->bottom - dst_y;
	}
	if (src_y + height > src->bottom) {
		height = src->bottom - src_y;
	}
	if (dst_x + width > dst->right) {
		width = dst->right - dst_x;
	}
	if (src_x + width > src->right) {
		width = src->right - src_x;
	}
	if (height <= 0 || width <= 0) {
		return 0;
	}
#if defined(REBREW_GOLD)
	sbase = src->pitch * src_y + (src->bpp >> 3) * src_x;
	srcLocked = src->locked;
	dbase = dst->pitch * dst_y + (dst->bpp >> 3) * dst_x;
	dstLocked = dst->locked;
	if (dst->a != 0 && src->a != 0 && dst->flag == 0 && src->flag == 0) {
		if (dstLocked) {
			d3_UnlockSurfaceHandle(dst);
		}
		if (src->locked) {
			d3_UnlockSurfaceHandle(src);
		}

		source.top = src_y;
		source.bottom = src_y + height;
		source.left = src_x;
		source.right = src_x + width;
		destination.right = dst_x + width;
		destination.bottom = dst_y + height;
		destination.left = dst_x;
		destination.top = dst_y;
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
		for (src_y = 0; src_y < height; src_y++) {
			memcpy(
				dst->bits + dst->pitch * src_y + dbase,
				src->bits + src->pitch * src_y + sbase,
				(src->bpp >> 3) * width
			);
		}
		goto restore_locks;
	}
	d2_LockSurface((char*) dst);
	d2_LockSurface((char*) src);
	for (src_y = 0; src_y < height; src_y++) {
		memcpy(dst->bits + dst->pitch * src_y + dbase, src->bits + src->pitch * src_y + sbase, (src->bpp >> 3) * width);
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
	sbase = src->pitch * src_y + (src->bpp >> 3) * src_x;
	dbase = dst->pitch * dst_y + (dst->bpp >> 3) * dst_x;
	if (((dst->a != 0 && src->a != 0) || (dst->b != 0 && src->b != 0)) && dst->flag == 0 && src->flag == 0) {
		if (d2_BlitSurfaceCore(src_x, src_y, width, height, src, dst_x, dst_y, dst) == 0) {
			return 0;
		}
	}
	else if (d2_LockSurface(dst) != 0 && d2_LockSurface(src) != 0) {
		sbase = src->pitch * src_y + (src->bpp >> 3) * src_x;
		dbase = dst->pitch * dst_y + (dst->bpp >> shift) * dst_x;
		for (src_y = 0; src_y < height; src_y++) {
			memcpy(
				dst->bits + dst->pitch * src_y + dbase,
				src->pitch * src_y + sbase + src->bits,
				(src->bpp >> 3) * width
			);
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
