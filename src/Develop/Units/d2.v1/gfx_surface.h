/* Drawing surfaces of GFX.C, used by the shape files too. Inferred file name. */
#ifndef GFX_SURFACE_H
#define GFX_SURFACE_H

typedef struct GFX_HANDLE GFX_HANDLE;

#ifndef REBREW_GOLD
/* D3DSURFACE_DESC */
typedef struct GFX_LEVEL_DESC {
	int format;
	int type;
	int usage;
	int pool;
	int size;
	int multi_sample_type;
	int width;
	int height;
} GFX_LEVEL_DESC;
/* SIZE 0x20 */

/* D3DLOCKED_RECT */
typedef struct GFX_LOCKED_RECT {
	int pitch;
	char* bits;
} GFX_LOCKED_RECT;

/* IDirect3DSurface8 view */
typedef struct GFX_LEVEL GFX_LEVEL;
typedef struct GFX_LEVEL_VTBL {
	void* slots0[2];
	int(__stdcall* Release)(GFX_LEVEL* self);
	void* slots3[5];
	int(__stdcall* GetDesc)(GFX_LEVEL* self, GFX_LEVEL_DESC* desc);
	int(__stdcall* LockRect)(GFX_LEVEL* self, GFX_LOCKED_RECT* locked, void* rect, int flags);
	int(__stdcall* UnlockRect)(GFX_LEVEL* self);
} GFX_LEVEL_VTBL;
struct GFX_LEVEL {
	GFX_LEVEL_VTBL* vtbl;
};

/* IDirect3DTexture8 view */
typedef struct GFX_HANDLE_VTBL {
	void* slots0[2];
	int(__stdcall* Release)(GFX_HANDLE* self);
	void* slots3[11];
	int(__stdcall* GetLevelDesc)(GFX_HANDLE* self, int level, GFX_LEVEL_DESC* desc);
	int(__stdcall* GetSurfaceLevel)(GFX_HANDLE* self, int level, GFX_LEVEL** surface);
	int(__stdcall* LockRect)(GFX_HANDLE* self, int level, GFX_LOCKED_RECT* locked, void* rect, int flags);
	int(__stdcall* UnlockRect)(GFX_HANDLE* self, int level);
} GFX_HANDLE_VTBL;

struct GFX_HANDLE {
	GFX_HANDLE_VTBL* vtbl;
};
#endif

/* Pixels in memory, a DirectDraw surface (Gold) or a Direct3D 8 texture (T&L). Inferred names. */
typedef struct GFX_SURFACE {
	int flags; /* second argument of gfx_CreateSurface */
	int width;
	int height;
	int pitch_bytes;
	int pitch; /* in pixels */
	unsigned char bpp;
	char pad15[7];
	char* bits;
	GFX_HANDLE* handle;
#ifndef REBREW_GOLD
	GFX_LEVEL* level; /* level 0 of the texture */
	int format;
#endif
	int clip_left;
	int clip_top;
	int clip_right;
	int clip_bottom;
	int locked;
	int borrowed; /* the handle belongs to the caller */
	int memory_only;
#ifndef REBREW_GOLD
	int refs; /* number of shapes that use it */
	int bytes;
	int valid;
	int texture_width;
	int texture_height;
#endif
} GFX_SURFACE;
/* SIZE 0x40 (Gold), 0x5c (T&L) */

GFX_SURFACE* gfx_CreateSurface(GFX_SURFACE* src, int flags);
int gfx_LockSurface(GFX_SURFACE* surface);
int gfx_UnlockSurface(GFX_SURFACE* surface);

#endif
