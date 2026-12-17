/* clang-format off */
#include <windows.h>
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */

typedef struct Font Font;

/* SIZE 0x2c */
typedef struct {
	void* m[10];
	long(__stdcall* OnResetDevice)(Font* self);
} FontVtbl;

/* SIZE 0x4 */
struct Font {
	FontVtbl* vtbl;
};

typedef struct Device Device;

/* SIZE 0x60 */
typedef struct {
	void* m[23];
	long(__stdcall* CreateVertexBuffer)(
		Device* self,
		unsigned int len,
		unsigned int usage,
		unsigned int fvf,
		int pool,
		void** out
	);
} DeviceVtbl;

/* SIZE 0x4 */
struct Device {
	DeviceVtbl* vtbl;
};

extern void* d3_OverlayFont;
extern void* d3_LineVertexBuffer;
long __stdcall D3DXCreateFont(Device* dev, HFONT font, Font** out);

/* ADDRESS: GOLDDETL 0x004196e0 */
int d3_RestoreDeviceResources(void)
{
	if ((*(Font**) &d3_OverlayFont) == 0) {
		D3DXCreateFont(((Device*) d3_Direct3DDevice8), (HFONT) GetStockObject(0xc), &(*(Font**) &d3_OverlayFont));
	}
	if ((*(Font**) &d3_OverlayFont) != 0) {
		(*(Font**) &d3_OverlayFont)->vtbl->OnResetDevice((*(Font**) &d3_OverlayFont));
	}
	((Device*) d3_Direct3DDevice8)
		->vtbl->CreateVertexBuffer((d3_Direct3DDevice8), 0x500, 0x208, 0x44, 0, &d3_LineVertexBuffer);
	return d3_ApplyGammaRamp();
}
