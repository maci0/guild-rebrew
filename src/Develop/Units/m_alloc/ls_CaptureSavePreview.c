#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

/* SIZE 0x5c */
typedef struct {
	int pad0;
	int w;
	int h;
	int pad1[7];
	int fmt;
	int pad2[12];
} TexDesc;

/* SIZE 0x10 */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} Rect;

typedef struct {
	char pad0[0x10];
	int pitch;
	char pad1[8];
	unsigned short* bits;
	char pad2[4];
	void* surf;
} Tex;

#include "Develop/DieGildeAddOn/game/game_data.h"

Tex* d2_CreateSurface(TexDesc*, int);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, Tex* dst);
long __stdcall D3DXLoadSurfaceFromSurface(void*, void*, Rect*, void*, void*, Rect*, int, unsigned int);
void d2_LockSurface(Tex*);
void d2_UnlockSurface(Tex*);
void d2_ReleaseSurface(Tex*);

/* ADDRESS: GOLDTL 0x005e3d20 */
/* ADDRESS: GOLDDETL 0x005c5270 */
void ls_CaptureSavePreview(void)
{
	Rect src;
	Rect dst;
	TexDesc d;
	Tex* small;
	Tex* big;
	int x;
	int y;
	int k;

	memset(&d, 0, sizeof(d));
	d.w = 0xa0;
	d.h = 0x78;
	d.fmt = 0x17;
	small = d2_CreateSurface(&d, 0);
	memset(&d, 0, sizeof(d));
	d.w = d2_ViewportWidth;
	d.h = d2_ScreenHeight;
	d.fmt = d3_RenderPixelFormat;
	big = d2_CreateSurface(&d, 0);
	src.left = 0;
	src.top = 0x40;
	src.right = d2_ViewportWidth - 0xa0;
	src.bottom = d2_ScreenHeight - 0x40;
	dst.left = 0;
	dst.right = 0xa0;
	dst.top = 0;
	dst.bottom = 0x78;
	d2_BlitSurfaceToSurface(0, 0, d2_ViewportWidth, d2_ScreenHeight, d2_ScreenSurface, 0, 0, big);
	D3DXLoadSurfaceFromSurface(small->surf, 0, &dst, big->surf, 0, &src, 4, 0xff000000);
	d2_LockSurface(small);
	k = 0;
	for (y = 0; y < 0x78; y++) {
		for (x = 0; x < 0xa0; x++) {
			ls_SavePreviewPixels[k++] = small->bits[small->pitch * y + x];
		}
	}
	d2_UnlockSurface(small);
	d2_ReleaseSurface(small);
	d2_ReleaseSurface(big);
}
