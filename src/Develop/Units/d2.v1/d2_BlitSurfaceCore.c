#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include <string.h>
extern void * d3_Direct3DDevice8; extern int tp_d2_QuadVertexBuffer; extern int d2_RenderToSurface;
int __cdecl d2_BuildQuadVertices(int a1, int a2, int a3, int a4, void* out);
void __cdecl d3_SetRenderMaterialState(int a1, int a2, int a3, int a4, int a5);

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

int __cdecl d2_LockSurface(BlitSurf* s);
int __cdecl d2_UnlockSurface(BlitSurf* s);
int __cdecl d2_BlitSurfaceCore(int x, int y, int w, int h, char* src, int sx, int sy, char* dst);
int __cdecl d2_BlitSurface(int x, int y, int w, int h, BlitSurf* src, int sx, int sy, BlitSurf* dst, int unused);

/* ADDRESS: GOLDTL 0x00476120 */
/* ADDRESS: GOLDDE 0x004684d0 */
int __cdecl d2_BlitSurfaceCore(int left, int top, int width, int height, char* src,
						  int sx, int sy, char* dest)
{
	int area[6];
	int params[2];
	int frame[42];
	void* target;
	int surface_src;
	int surface_dest;
	int locked;

	if ((*(unsigned char*) dest & 0x10) != 0 && *(void**) &d2_RenderToSurface != 0) {
		if (d2_BuildQuadVertices(left, top, width, height, frame) == 0) {
			return 0;
		}
		locked = *(int*) (src + 0x20);
		target = (void*) locked;
		if ((*(int (__stdcall**) (int, int, int, int*, int))
			 (*(char**) *(void**) &tp_d2_QuadVertexBuffer + 0x2c))(*&tp_d2_QuadVertexBuffer, 0, 0x18,
													&locked, 0x2000) < 0) {
			return 0;
		}
		target = (void*) locked;
		memcpy(target, frame, 0xa8);
		(*(int (__stdcall**) (int)) (*(char**) *(void**) &tp_d2_QuadVertexBuffer + 0x30))
			(*&tp_d2_QuadVertexBuffer);
		(*(int (__stdcall**) (int, int, int, int))
		 (*(char**) *&d3_Direct3DDevice8 + 0x14c))(*(int*) &d3_Direct3DDevice8, 0,
												*&tp_d2_QuadVertexBuffer, 0x1c);
		(*(int (__stdcall**) (int, int))
		 (*(char**) *&d3_Direct3DDevice8 + 0x130))(*(int*) &d3_Direct3DDevice8, 0x144);
		d3_SetRenderMaterialState(0xfe, 0, 0, 1, 1);
		(*(int (__stdcall**) (int, int, int))
		 (*(char**) *&d3_Direct3DDevice8 + 0xc8))(*(int*) &d3_Direct3DDevice8, 7, 0);
		area[0] = 0;
		area[1] = 0;
		area[2] = *(int*) (dest + 0x54);
		area[3] = *(int*) (dest + 0x58);
		area[4] = 0;
		area[5] = 0x3f800000;
		if ((*(int (__stdcall**) (int, int, void*))
			 (*(char**) *(void**) &d2_RenderToSurface + 0x14))(*&d2_RenderToSurface,
													*(int*) (dest + 0x24), area) >= 0) {
			(*(int (__stdcall**) (int, int, int))
			 (*(char**) *&d3_Direct3DDevice8 + 0xc8))(*(int*) &d3_Direct3DDevice8, 7, 0);
			(*(int (__stdcall**) (int, int, int, int, int, int, int))
			 (*(char**) *&d3_Direct3DDevice8 + 0x90))(*(int*) &d3_Direct3DDevice8, 0, 0, 1, 0xff,
												   0x3f800000, 0);
			(*(int (__stdcall**) (int, int, int))
			 (*(char**) *&d3_Direct3DDevice8 + 0xf4))(*(int*) &d3_Direct3DDevice8, 0,
													*(int*) (src + 0x20));
			(*(int (__stdcall**) (int, int, int, int))
			 (*(char**) *&d3_Direct3DDevice8 + 0x118))(*(int*) &d3_Direct3DDevice8, 4, 0, 2);
			(*(int (__stdcall**) (int))
			 (*(char**) *(void**) &d2_RenderToSurface + 0x18))(*&d2_RenderToSurface);
		}
		(*(int (__stdcall**) (int, int, int))
		 (*(char**) *&d3_Direct3DDevice8 + 0xc8))(*(int*) &d3_Direct3DDevice8, 7, 1);
		return 1;
	}

	area[0] = left;
	area[1] = top;
	area[2] = left + width;
	area[3] = top + height;
	params[0] = sx;
	params[1] = sy;
	if (*(int*) (dest + 0x20) != 0 && *(int*) (dest + 0x24) == 0) {
		if ((*(int (__stdcall**) (int, int, int*))
			 (*(char**) *(int*) (dest + 0x20) + 0x3c))(*(int*) (dest + 0x20), 0,
													   &surface_dest) != 0) {
			return 0;
		}
		*(int*) (dest + 0x24) = surface_dest;
	} else {
		surface_dest = *(int*) (dest + 0x24);
	}
	if (*(int*) (src + 0x20) != 0 && *(int*) (src + 0x24) == 0) {
		if ((*(int (__stdcall**) (int, int, int*))
			 (*(char**) *(int*) (src + 0x20) + 0x3c))(*(int*) (src + 0x20), 0,
													  &surface_src) != 0) {
			return 0;
		}
		*(int*) (src + 0x24) = surface_src;
	} else {
		surface_src = *(int*) (src + 0x24);
	}
	(*(int (__stdcall**) (int, int, int*, int, int, int*))
	 (*(char**) *&d3_Direct3DDevice8 + 0x70))(*(int*) &d3_Direct3DDevice8, surface_src,
											area, 1, surface_dest, params);
	return 1;
}
