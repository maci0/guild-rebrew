typedef void* D3DX_FONT_PTR;

#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern void* d3_OverlayFont;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;

/* ADDRESS: GOLDTL 0x0041b510 */
void d3_DrawOverlayText(int viewportX, int viewportY, int text, int red, int green, int blue)
{
	int text_rect[4];
	unsigned int argb_color;
	D3DX_FONT_PTR obj;
	void** vtbl;

	if (d3_OverlayFont == 0) {
		return;
	}
	text_rect[0] = viewportX;
	text_rect[1] = viewportY;
	text_rect[2] = d3_ScreenWidth - 1;
	text_rect[3] = d3_ScreenHeight - 1;
	obj = d3_Direct3DDevice8;
	vtbl = (void**) ((D3D_DEVICE_VIEW*) obj)->vtbl;
	((void(__stdcall*)(D3DX_FONT_PTR)) vtbl[0x88 / 4])(obj);
	argb_color = (unsigned int) (unsigned char) red | 0xffffff00;
	argb_color <<= 8;
	argb_color |= (unsigned int) (green & 0xff);
	argb_color <<= 8;
	argb_color |= (unsigned int) (blue & 0xff);
	obj = d3_OverlayFont;
	vtbl = *(void***) obj;
	((void(__stdcall*)(D3DX_FONT_PTR, int, int, int*, int, unsigned int))
		 vtbl[0x18 / 4])(obj, text, -1, text_rect, 0x20, argb_color);
	obj = d3_Direct3DDevice8;
	vtbl = (void**) ((D3D_DEVICE_VIEW*) obj)->vtbl;
	((void(__stdcall*)(D3DX_FONT_PTR)) vtbl[0x8c / 4])(obj);
}
