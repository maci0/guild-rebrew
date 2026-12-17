#include "Develop/Units/d8_vesa/d3d_device_view.h"

#include <string.h>
extern int tp_d2_QuadVertexBuffer;
extern int d2_RenderToSurface;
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
int d2_BlitSurfaceCore(int src_x, int src_y, int width, int height, char* src, int dst_x, int dst_y, char* dst);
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

/* ADDRESS: GOLDTL 0x00476120 */
/* ADDRESS: GOLDDETL 0x004684d0 */
int d2_BlitSurfaceCore(int src_x, int src_y, int width, int height, char* src, int dst_x, int dst_y, char* dest)
{
	int area[6];
	int params[2];
	int frame[42];
	int surface_src;
	int surface_dest;
	int locked;
	int v;

	if ((*(unsigned char*) dest & 0x10) != 0 && *(void**) &d2_RenderToSurface != 0) {
		if (d2_BuildQuadVertices(src_x, src_y, width, height, frame) == 0) {
			return 0;
		}
		*(int*) &frame[41] = *(int*) (src + 0x20);
		if ((*(int(__stdcall**)(int, int, int, int*, int))(*(char**) *(void**) &tp_d2_QuadVertexBuffer + 0x2c))(
				*&tp_d2_QuadVertexBuffer,
				0,
				0x18,
				&locked,
				0x2000
			) < 0) {
			return 0;
		}
		memcpy((void*) locked, frame, 0xa8);
		frame[40] = 0;
		(*(int(__stdcall**)(int))(*(char**) *(void**) &tp_d2_QuadVertexBuffer + 0x30))(*&tp_d2_QuadVertexBuffer);
		(*(int(__stdcall**)(int, int, int, int))(*(char**) *&d3_Direct3DDevice8 + 0x14c))(
			*(int*) &d3_Direct3DDevice8,
			0,
			*&tp_d2_QuadVertexBuffer,
			0x1c
		);
		(*(int(__stdcall**)(int, int))(*(char**) *&d3_Direct3DDevice8 + 0x130))(*(int*) &d3_Direct3DDevice8, 0x144);
		v = frame[40];
		d3_SetRenderMaterialState(0xfe, v, v, 1, 1);
		(*(int(__stdcall**)(int, int, int))(*(char**) *&d3_Direct3DDevice8 + 0xc8))(*(int*) &d3_Direct3DDevice8, 7, v);
		area[2] = *(int*) (dest + 0x54);
		area[3] = *(int*) (dest + 0x58);
		area[0] = v;
		area[1] = v;
		area[5] = 0x3f800000;
		area[4] = v;
		if ((*(int(__stdcall**)(int, int, void*))(*(char**) *(void**) &d2_RenderToSurface + 0x14))(
				*&d2_RenderToSurface,
				*(int*) (dest + 0x24),
				area
			) >= 0) {
			(*(int(__stdcall**)(int, int, int))(*(char**) *&d3_Direct3DDevice8 + 0xc8))(
				*(int*) &d3_Direct3DDevice8,
				7,
				v
			);
			(*(int(__stdcall**)(int, int, int, int, int, int, int))(*(char**) *&d3_Direct3DDevice8 + 0x90))(
				*(int*) &d3_Direct3DDevice8,
				v,
				v,
				1,
				0xff,
				0x3f800000,
				v
			);
			(*(int(__stdcall**)(int, int, int))(*(char**) *&d3_Direct3DDevice8 + 0xf4))(
				*(int*) &d3_Direct3DDevice8,
				v,
				*(int*) (src + 0x20)
			);
			(*(int(__stdcall**)(int, int, int, int))(*(char**) *&d3_Direct3DDevice8 + 0x118))(
				*(int*) &d3_Direct3DDevice8,
				4,
				v,
				2
			);
			(*(int(__stdcall**)(int))(*(char**) *(void**) &d2_RenderToSurface + 0x18))(*&d2_RenderToSurface);
		}
		(*(int(__stdcall**)(int, int, int))(*(char**) *&d3_Direct3DDevice8 + 0xc8))(*(int*) &d3_Direct3DDevice8, 7, 1);
		return 1;
	}

	params[0] = dst_x;
	area[1] = src_y;
	params[1] = dst_y;
	area[3] = src_y + height;
	area[0] = src_x;
	area[2] = src_x + width;
	if (*(int*) (dest + 0x20) != 0 && *(int*) (dest + 0x24) == 0) {
		if ((*(int(__stdcall**)(int, int, int*))(*(char**) *(int*) (dest + 0x20) + 0x3c))(
				*(int*) (dest + 0x20),
				0,
				&surface_dest
			) != 0) {
			return 0;
		}
		*(int*) (dest + 0x24) = surface_dest;
	}
	else {
		surface_dest = *(int*) (dest + 0x24);
	}
	if (*(int*) (src + 0x20) != 0 && *(int*) (src + 0x24) == 0) {
		if ((*(int(__stdcall**)(int, int, int*))(*(char**) *(int*) (src + 0x20) + 0x3c))(
				*(int*) (src + 0x20),
				0,
				&surface_src
			) != 0) {
			return 0;
		}
		*(int*) (src + 0x24) = surface_src;
	}
	else {
		surface_src = *(int*) (src + 0x24);
	}
	(*(int(__stdcall**)(int, int, int*, int, int, int*))(*(char**) *&d3_Direct3DDevice8 + 0x70))(
		*(int*) &d3_Direct3DDevice8,
		surface_src,
		area,
		1,
		surface_dest,
		params
	);
	return 1;
}
