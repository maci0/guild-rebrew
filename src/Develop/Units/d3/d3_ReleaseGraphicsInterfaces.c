/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
struct D3DComObject;

/* SIZE 0xc */
struct D3DComObjectVtbl {
	long(__stdcall* QueryInterface)(struct D3DComObject*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct D3DComObject*);
	unsigned long(__stdcall* Release)(struct D3DComObject*);
};

/* SIZE 0x4 */
struct D3DComObject {
	struct D3DComObjectVtbl* vtbl;
};

extern void* d3_OverlayFont;
extern void* d3_Direct3D8;
extern unsigned long d3_LastReleaseRefCount;

/* Releases the Direct3D sprite, device and interface objects. */
/* ADDRESS: GOLDTL 0x0041b4b0 */
/* ADDRESS: GOLDDETL 0x004191f0 */
void d3_ReleaseGraphicsInterfaces(void)
{
	d3_InvalidateDeviceResources();
	if ((*(struct D3DComObject**) &d3_OverlayFont) != 0) {
		d3_LastReleaseRefCount =
			(*(struct D3DComObject**) &d3_OverlayFont)->vtbl->Release((*(struct D3DComObject**) &d3_OverlayFont));
		(*(struct D3DComObject**) &d3_OverlayFont) = 0;
	}
	if ((*(struct D3DComObject**) &d3_Direct3DDevice8) != 0) {
		d3_LastReleaseRefCount = (*(struct D3DComObject**) &d3_Direct3DDevice8)
									 ->vtbl->Release((*(struct D3DComObject**) &d3_Direct3DDevice8));
		(*(struct D3DComObject**) &d3_Direct3DDevice8) = 0;
	}
	if ((*(struct D3DComObject**) &d3_Direct3D8) != 0) {
		d3_LastReleaseRefCount =
			(*(struct D3DComObject**) &d3_Direct3D8)->vtbl->Release((*(struct D3DComObject**) &d3_Direct3D8));
		(*(struct D3DComObject**) &d3_Direct3D8) = 0;
	}
}
