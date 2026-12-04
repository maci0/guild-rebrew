#include "Develop/Units/d8_vesa/d3d_device_view.h"
struct D3D_DEV_CTX;

struct D3D_DEV_CTX_VTBL {
	char pad0[0x94];
	long (__stdcall* SetTransform)(struct D3D_DEV_CTX*, int, const float*);
	char pad98[0xa0 - 0x98];
	long (__stdcall* SetViewport)(struct D3D_DEV_CTX*, const void*);
};

struct D3D_DEV_CTX {
	struct D3D_DEV_CTX_VTBL* vtbl;
};

struct D3D_VIEWPORT8 {
	unsigned long x;
	unsigned long y;
	unsigned long width;
	unsigned long height;
	float min_z;
	float max_z;
};

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_1052c00[16];
extern float g_67a28c;
extern float g_67a290;
extern float g_67a294;
extern float g_67a298;
extern float g_67a29c;
extern float g_67a2a0;
extern float g_67a2a4;
extern float g_67a2a8;

float* __stdcall D3DXMatrixPerspectiveFovLH(float*, float, float, float, float);
typedef int(__stdcall* Fn3)(void* self, int a, int b);

extern int g_14ce764;
extern unsigned char g_6b7ff9;

/* Sets the viewport and the perspective projection, skipping whichever of
 * the two did not change since the last call. */
/* ADDRESS: GOLDTL 0x00436df0 */
/* ADDRESS: GOLDDE 0x00430310 */
void __cdecl d3_SetViewportAndProjection(float fov, float aspect, float width, float height, float x, float y, float znear, float zfar)
{
	struct D3D_DEV_CTX* dev;

	dev = (d3_Direct3DDevice8);
	if (dev == 0) {
		return;
	}
	if (width != g_67a28c || height != g_67a290 || x != g_67a294 || y != g_67a298) {
		((struct D3D_VIEWPORT8*) g_1052be0)->width = width;
		((struct D3D_VIEWPORT8*) g_1052be0)->height = height;
		((struct D3D_VIEWPORT8*) g_1052be0)->min_z = 0.0f;
		((struct D3D_VIEWPORT8*) g_1052be0)->max_z = 1.0f;
		((struct D3D_VIEWPORT8*) g_1052be0)->x = x;
		((struct D3D_VIEWPORT8*) g_1052be0)->y = y;
		dev->vtbl->SetViewport(dev, g_1052be0);
		g_67a28c = width;
		g_67a290 = height;
		g_67a294 = x;
		g_67a298 = y;
	}
	if (fov != g_67a2a4 || aspect != g_67a2a8 || znear != g_67a29c || zfar != g_67a2a0) {
		D3DXMatrixPerspectiveFovLH(g_1052c00, fov, aspect, znear, zfar);
		((struct D3D_DEV_CTX*)d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 3, g_1052c00);
		g_67a29c = znear;
		g_67a2a0 = zfar;
		g_67a2a8 = aspect;
		g_67a2a4 = fov;
	}
}

/* ADDRESS: GOLDTL 0x00436f70 */
/* ADDRESS: GOLDDE 0x00430490 */
void __cdecl d3_SetFogEnabled(char on)
{
	if (((void**)d3_Direct3DDevice8) != 0 && (g_14ce764 & 0x40000) != 0 && on != (*(char *)&g_6b7ff9)) {
		((Fn3) ((void**) *((void**)d3_Direct3DDevice8))[0xc8 / 4])(((void**)d3_Direct3DDevice8), 7, (on != 0) + 1);
		(*(char *)&g_6b7ff9) = on;
	}
}
