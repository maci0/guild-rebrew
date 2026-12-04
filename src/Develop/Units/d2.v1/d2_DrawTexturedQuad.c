// SIZE 0x1c
typedef struct {
	float x;
	float y;
	float z;
	float w;
	int color;
	float u;
	float v;
} Vert;

// SIZE 0xa8
typedef struct {
	Vert v[6];
} Verts;

// SIZE 0xac
typedef struct {
	Verts vs;
	int pad;
} Quad;

typedef struct VB VB;

typedef struct {
	char p0[0x2c];
	int (__stdcall* Lock)(VB*, int, int, void**, int);
	int (__stdcall* Unlock)(VB*);
} VBVtbl;

struct VB {
	VBVtbl* vtbl;
};

#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/d2.v1/d2_gui.h"
typedef int (__stdcall* Scene47c9c0Fn)(D3D_DEVICE_VIEW*);
typedef int (__stdcall* Texture47c9c0Fn)(D3D_DEVICE_VIEW*, int, int);
typedef int (__stdcall* Draw47c9c0Fn)(D3D_DEVICE_VIEW*, int, int, int);
















extern int d2_DrawDepthIndex;
extern int tp_d2_QuadVertexBuffer;


int __cdecl d2_BuildQuadVertices(int, int, int, int, Quad*);
void __cdecl d2_BindQuadVertexBuffer(void);
void __cdecl d3_SetRenderMaterialState(int, int, int, int, int);


/* ADDRESS: GOLDTL 0x0047c9c0 */
/* ADDRESS: GOLDDE 0x0046b990 */
void __cdecl d2_DrawTexturedQuad(int a1, int a2, int a3, int a4, int tex, float alpha)
{
	Quad quad;
	float t;
	int i;

	if (d2_BuildQuadVertices(a1, a2, a3, a4, &quad) == 0) {
		return;
	}
	d2_SetQuadAlpha(&quad, (int) (alpha * 255.0f));
	t = d2_DrawDepthIndex * 0.001f;
	for (i = 0; i < 6; i++) {
		quad.vs.v[i].z = 1.0f - t;
		quad.vs.v[i].w = t + 0.01f;
	}
	{
		void* ptr;

		if (((VB*)tp_d2_QuadVertexBuffer)->vtbl->Lock(((VB*)tp_d2_QuadVertexBuffer), 0, 0x18, &ptr, 0x2000) < 0) {
			return;
		}
		*(Verts*) ptr = quad.vs;
	}
	((VB*)tp_d2_QuadVertexBuffer)->vtbl->Unlock(((VB*)tp_d2_QuadVertexBuffer));
	d2_BindQuadVertexBuffer();
	d3_SetRenderMaterialState(0xfe, 0, 0, 1, 1);
	((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 0);
	((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x88, 0);
	if (((Scene47c9c0Fn) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x88 / 4])((d3_Direct3DDevice8)) >= 0) {
		((Texture47c9c0Fn) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0xf4 / 4])((d3_Direct3DDevice8), 0, tex);
		((Draw47c9c0Fn) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x118 / 4])((d3_Direct3DDevice8), 4, 0, 2);
		((Scene47c9c0Fn) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x8c / 4])((d3_Direct3DDevice8));
	}
	d2_DrawDepthIndex++;
	((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 1);
	((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x88, 1);
}
