typedef void* D3DX_FONT_PTR;

#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern void* d3_OverlayFont;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;

/* ADDRESS: GOLDTL 0x0041b510 */
void __cdecl d3_DrawOverlayText(int viewportX, int viewportY, int a3, int a4, int a5, int a6)
{
	int vp[4];
	unsigned int packed;
	D3DX_FONT_PTR obj;
	void** vtbl;

	if (d3_OverlayFont == 0) {
		return;
	}
	vp[0] = viewportX;
	vp[1] = viewportY;
	vp[2] = d3_ScreenWidth - 1;
	vp[3] = d3_ScreenHeight - 1;
	obj = d3_Direct3DDevice8;
	vtbl = (void**) ((D3D_DEVICE_VIEW*) obj)->vtbl;
	((void (__stdcall*) (D3DX_FONT_PTR)) vtbl[0x88 / 4])(obj);
	packed = (unsigned int) (unsigned char) a4 | 0xffffff00;
	packed <<= 8;
	packed |= (unsigned int) (a5 & 0xff);
	packed <<= 8;
	packed |= (unsigned int) (a6 & 0xff);
	obj = d3_OverlayFont;
	vtbl = *(void***) obj;
	((void (__stdcall*) (D3DX_FONT_PTR, int, int, int*, int, unsigned int)) vtbl[0x18 / 4])(obj, a3, -1, vp, 0x20, packed);
	obj = d3_Direct3DDevice8;
	vtbl = (void**) ((D3D_DEVICE_VIEW*) obj)->vtbl;
	((void (__stdcall*) (D3DX_FONT_PTR)) vtbl[0x8c / 4])(obj);
}
