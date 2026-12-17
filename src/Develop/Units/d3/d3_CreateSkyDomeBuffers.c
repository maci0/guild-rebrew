typedef struct IUnk IUnk;
/* SIZE 0xc */
typedef struct IUnkVtbl {
	long(__stdcall* QueryInterface)(IUnk*, void*, void**);
	unsigned long(__stdcall* AddRef)(IUnk*);
	unsigned long(__stdcall* Release)(IUnk*);
} IUnkVtbl;
/* SIZE 0x4 */
struct IUnk {
	IUnkVtbl* v;
};

#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef struct D3_CREATE_BUFFER_DEVICE_VTABLE {
	void* before_buffer_creation[23];
	long(__stdcall* CreateVertexBuffer)(D3D_DEVICE_VIEW*, unsigned int, unsigned long, unsigned long, int, IUnk**);
	long(__stdcall* CreateIndexBuffer)(D3D_DEVICE_VIEW*, unsigned int, unsigned long, int, int, IUnk**);
} D3_CREATE_BUFFER_DEVICE_VTABLE;

typedef struct D3_CREATE_BUFFER_DEVICE {
	D3_CREATE_BUFFER_DEVICE_VTABLE* vtbl;
} D3_CREATE_BUFFER_DEVICE;

extern unsigned long d3_LastReleaseRefCount;

/* ADDRESS: GOLDDETL 0x0044f1d0 */
void d3_CreateSkyDomeBuffers(IUnk** o)
{
	IUnk** ib;

	if (o == 0) {
		return;
	}
	if (o[0] != 0) {
		d3_LastReleaseRefCount = o[0]->v->Release(o[0]);
		o[0] = 0;
	}
	((D3_CREATE_BUFFER_DEVICE*) d3_Direct3DDevice8)
		->vtbl->CreateVertexBuffer((D3D_DEVICE_VIEW*) d3_Direct3DDevice8, 0x600, 0x228, 0x1c4, 0, o);
	ib = &o[1];
	if (*ib != 0) {
		d3_LastReleaseRefCount = (*ib)->v->Release(*ib);
		*ib = 0;
	}
	((D3_CREATE_BUFFER_DEVICE*) d3_Direct3DDevice8)
		->vtbl->CreateIndexBuffer((D3D_DEVICE_VIEW*) d3_Direct3DDevice8, 0x1a4, 0x228, 0x65, 0, ib);
	((int*) o)[3] = -1;
}
