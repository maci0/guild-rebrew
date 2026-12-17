typedef int(__stdcall* Fn1)(void* self);
typedef int(__stdcall* Fn3)(void* self, int a, int b);
typedef int(__stdcall* Fn4)(void* self, int a, int b, int c);

/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
extern unsigned char d3_ScenePassFogActive;

/* ADDRESS: GOLDTL 0x00437270 */
/* ADDRESS: GOLDDETL 0x00430770 */
void d3_EndScenePass(void)
{
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xc8 / 4])(((void**) d3_Direct3DDevice8), 0x1c, 0);
	(*(char*) &d3_ScenePassFogActive) = 0;
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(((void**) d3_Direct3DDevice8), 0, 0);
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x154 / 4])(((void**) d3_Direct3DDevice8), 0, 0);
	((Fn4) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x14c / 4])(((void**) d3_Direct3DDevice8), 0, 0, 0);
	((Fn1) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x8c / 4])(((void**) d3_Direct3DDevice8));
}
