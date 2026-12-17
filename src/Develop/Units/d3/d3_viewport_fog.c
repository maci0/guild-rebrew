/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
struct D3D_DEV_CTX;

struct D3D_DEV_CTX_VTBL {
	char pad0[0x94];
	long(__stdcall* SetTransform)(struct D3D_DEV_CTX*, int, const float*);
	char pad98[0xa0 - 0x98];
	long(__stdcall* SetViewport)(struct D3D_DEV_CTX*, const void*);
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

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern float d3_ProjectionMatrix[16];
extern float d3_CachedViewportWidth;
extern float d3_CachedViewportHeight;
extern float d3_CachedViewportX;
extern float d3_CachedViewportY;
extern float d3_CachedProjZNear;
extern float d3_CachedProjZFar;
extern float d3_CachedProjFov;
extern float d3_CachedProjAspect;

float* __stdcall D3DXMatrixPerspectiveFovLH(float*, float, float, float, float);
typedef int(__stdcall* Fn3)(void* self, int a, int b);

extern int d3d_CapsRasterCaps;
extern unsigned char d3_WBufferEnabled;

/* Sets the viewport and the perspective projection, skipping whichever of
 * the two did not change since the last call. */
/* ADDRESS: GOLDTL 0x00436df0 */
/* ADDRESS: GOLDDETL 0x00430310 */
void d3_SetViewportAndProjection(
	float fov,
	float aspect,
	float width,
	float height,
	float x,
	float y,
	float znear,
	float zfar
)
{
	struct D3D_DEV_CTX* dev;

	dev = (d3_Direct3DDevice8);
	if (dev == 0) {
		return;
	}
	if (width != d3_CachedViewportWidth || height != d3_CachedViewportHeight || x != d3_CachedViewportX ||
		y != d3_CachedViewportY) {
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->width = width;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->height = height;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->min_z = 0.0f;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->max_z = 1.0f;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->x = x;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->y = y;
		dev->vtbl->SetViewport(dev, d3_D3DViewport);
		d3_CachedViewportWidth = width;
		d3_CachedViewportHeight = height;
		d3_CachedViewportX = x;
		d3_CachedViewportY = y;
	}
	if (fov != d3_CachedProjFov || aspect != d3_CachedProjAspect || znear != d3_CachedProjZNear ||
		zfar != d3_CachedProjZFar) {
		D3DXMatrixPerspectiveFovLH(d3_ProjectionMatrix, fov, aspect, znear, zfar);
		((struct D3D_DEV_CTX*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 3, d3_ProjectionMatrix);
		d3_CachedProjZNear = znear;
		d3_CachedProjZFar = zfar;
		d3_CachedProjAspect = aspect;
		d3_CachedProjFov = fov;
	}
}

/* ADDRESS: GOLDTL 0x00436f70 */
/* ADDRESS: GOLDDETL 0x00430490 */
void d3_SetFogEnabled(char on)
{
	if (((void**) d3_Direct3DDevice8) != 0 && (d3d_CapsRasterCaps & 0x40000) != 0 &&
		on != (*(char*) &d3_WBufferEnabled)) {
		((Fn3) ((void**) *((void**) d3_Direct3DDevice8))[0xc8 / 4])(((void**) d3_Direct3DDevice8), 7, (on != 0) + 1);
		(*(char*) &d3_WBufferEnabled) = on;
	}
}
