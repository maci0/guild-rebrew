#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
struct unk_41b4b0;

// SIZE 0xc
struct unkvtbl_41b4b0 {
	long (__stdcall* QueryInterface)(struct unk_41b4b0*, void*, void**);
	unsigned long (__stdcall* AddRef)(struct unk_41b4b0*);
	unsigned long (__stdcall* Release)(struct unk_41b4b0*);
};

// SIZE 0x4
struct unk_41b4b0 {
	struct unkvtbl_41b4b0* vtbl;
};

extern void* d3_OverlayFont;
extern void* d3_Direct3D8;
extern unsigned long d3_LastReleaseRefCount;


/* Releases the Direct3D sprite, device and interface objects. */
/* ADDRESS: GOLDTL 0x0041b4b0 */
/* ADDRESS: GOLDDE 0x004191f0 */
void __cdecl d3_ReleaseGraphicsInterfaces(void)
{
	d3_InvalidateDeviceResources();
	if ((*(struct unk_41b4b0**)&d3_OverlayFont) != 0) {
		d3_LastReleaseRefCount = (*(struct unk_41b4b0**)&d3_OverlayFont)->vtbl->Release((*(struct unk_41b4b0**)&d3_OverlayFont));
		(*(struct unk_41b4b0**)&d3_OverlayFont) = 0;
	}
	if ((*(struct unk_41b4b0**)&d3_Direct3DDevice8) != 0) {
		d3_LastReleaseRefCount = (*(struct unk_41b4b0**)&d3_Direct3DDevice8)->vtbl->Release((*(struct unk_41b4b0**)&d3_Direct3DDevice8));
		(*(struct unk_41b4b0**)&d3_Direct3DDevice8) = 0;
	}
	if ((*(struct unk_41b4b0**)&d3_Direct3D8) != 0) {
		d3_LastReleaseRefCount = (*(struct unk_41b4b0**)&d3_Direct3D8)->vtbl->Release((*(struct unk_41b4b0**)&d3_Direct3D8));
		(*(struct unk_41b4b0**)&d3_Direct3D8) = 0;
	}
}
