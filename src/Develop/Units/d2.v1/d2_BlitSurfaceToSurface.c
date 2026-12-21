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
} BlitSurf;

int d2_LockSurface(BlitSurf* s);
int d2_UnlockSurface(BlitSurf* s);
int d2_BlitSurfaceCore(int src_x, int src_y, int width, int height, BlitSurf* src, int dst_x, int dst_y, BlitSurf* dst);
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

/* ADDRESS: GOLDTL 0x00476620 */
/* ADDRESS: GOLDDETL 0x004689d0 */
/* ADDRESS: GOLDDE 0x00479480 */
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst)
{
	d2_BlitSurface(src_x, src_y, width, height, (BlitSurf*) src, dst_x, dst_y, (BlitSurf*) dst, 0);
}
