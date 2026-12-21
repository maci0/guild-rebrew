#include <string.h>

#if defined(REBREW_GOLD)
typedef struct Target Target;
typedef struct BlitTargetVtable {
	void* entries[5];
	int(__stdcall* Blt)(Target* dst, int* dst_rect, Target* source, int* src_rect, unsigned long flags, void* effects);
} BlitTargetVtable;

struct Target {
	BlitTargetVtable* vtable;
};
#else
typedef struct Com Com;
typedef struct ComVtbl {
	char pad0[0x3c];
	int(__stdcall* m3c)(Com* self, int a, int* out);
} ComVtbl;
/* SIZE 0x40 */

struct Com {
	ComVtbl* v;
};
/* SIZE 0x4 */

typedef struct Target {
	char pad0[0x20];
	Com* com;
	int handle;
	char pad28[0x34 - 0x28];
	int w;
	int h;
	int locked;
	char pad40[4];
	int x44;
} Target;
/* SIZE 0x48 */

typedef struct Desc {
	char pad0[0x20];
	char* src;
	char pad24[0x40 - 0x24];
	int one;
	char pad44[0x5c - 0x44];
} Desc;
/* SIZE 0x5c */

char* d2_CreateSurface(Desc* d, int kind);
int d2_BlitSurfaceCore(int src_x, int src_y, int width, int height, void* src, int dst_x, int dst_y, void* dst);
void d2_ReleaseSurface(char* img);
void d2_LockSurface(Target* t);
void d2_UnlockSurface(Target* t);
#endif

/* ADDRESS: GOLD 0x00479600 */
/* ADDRESS: GOLDDE 0x00479610 */
int d2_BlitSurfaceToTexture(int x, int y, int w, int h, Target* t, int sx, int sy, char* src)
{
#if defined(REBREW_GOLD)
	int source[4];
	int destination[4];
	Target* surface;
#else
	Desc d;
	int handle;
	int locked;
	char* img;
#endif

	if (y < 0) {
		h += y;
		y = 0;
	}
	if (x < 0) {
		w += x;
		x = 0;
	}
	if (sx < 0) {
		x -= sx;
		w += sx;
		sx = 0;
	}
	if (sy < 0) {
		y -= sy;
		h += sy;
		sy = 0;
	}
#if defined(REBREW_GOLD)
	if (h == 0 || w == 0) {
		return 0;
	}
	if (t != 0) {
		source[0] = x;
		source[1] = y;
		source[3] = y + h;
		source[2] = x + w;
		destination[0] = sx;
		destination[1] = sy;
		destination[3] = sy + h;
		destination[2] = sx + w;
		surface = *(Target**) (src + 0x20);
		surface->vtable->Blt(surface, destination, t, source, 0x1000000UL, 0);
	}
#else
	if (y + h > t->h) {
		h = t->h - y;
	}
	if (x + w > t->w) {
		w = t->w - x;
	}
	if (h == 0 || w == 0) {
		return 0;
	}
	locked = t->locked;
	if (t->com != 0 && t->x44 == 0) {
		if (t->handle == 0) {
			if (t->com->v->m3c(t->com, 0, &handle) != 0) {
				return 0;
			}
			t->handle = handle;
		}
		else {
			handle = t->handle;
		}
		memset(&d, 0, sizeof(d));
		d.one = 1;
		d.src = src;
		img = d2_CreateSurface(&d, 4);
		if (d2_BlitSurfaceCore(x, y, w, h, t, sx, sy, img) == 0) {
			return 0;
		}
		d2_ReleaseSurface(img);
	}
	if (locked != 0) {
		d2_LockSurface(t);
	}
	else {
		d2_UnlockSurface(t);
	}
#endif
	return 1;
}
