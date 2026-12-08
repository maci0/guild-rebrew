/* SIZE 0x40 */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef struct {
	float m[4][4];
} Mat;

typedef struct Ent Ent;

/* SIZE 0x218 */
struct Ent {
	char p0[0x4c];
	float x;
	float y;
	float z;
	char p58[0x134];
	Mat world;
	char p1cc[0x24];
	Ent* next;
	char p1f4[0x22];
	unsigned char flags;
	char p217;
};

typedef struct Device Device;

typedef struct {
	char p0[0x94];
	int (__stdcall* SetTransform)(Device*, int, Mat*);
	char p98[0x30];
	int (__stdcall* SetRenderState)(Device*, int, int);
	char pcc[0x64];
	int (__stdcall* SetVertexShader)(Device*, int);
} DeviceVtbl;

struct Device {
	DeviceVtbl* vtbl;
};

extern unsigned char d3_ShadowFormatHasAlpha;
extern char* d3_VisibleObjectListHead;
extern char* d3_CulledObjectListHead;

Mat* __stdcall D3DXMatrixTranslationDispatch(Mat*, float, float, float);
Mat* __stdcall D3DXMatrixMultiplyDispatch(Mat*, Mat*, Mat*);
void d3_SetRenderMaterialState(int, int, int, int, int);
void d3_DrawObjectShadowPatches(Ent*);


/* ADDRESS: GOLDTL 0x00458bf0 */
/* ADDRESS: GOLDDE 0x0044e3b0 */
void d3_RenderShadowPatches(Ent* n)
{
	Mat m;
	Ent* e;

	D3DXMatrixTranslationDispatch(&m, -n->x, -n->y, -n->z);
	D3DXMatrixMultiplyDispatch(&m, &m, &n->world);
	((Device*)d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x100, &m);
	((Device*)d3_Direct3DDevice8)->vtbl->SetVertexShader((d3_Direct3DDevice8), 0x142);
	d3_SetRenderMaterialState(0x7f, 0, 0, 1, 0);
	if (!(*(char *)&d3_ShadowFormatHasAlpha)) {
		((Device*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x13, 1);
		((Device*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x14, 4);
	}
	for (e = ((Ent*)d3_VisibleObjectListHead); e != 0; e = e->next) {
		if (e->flags & 0x80) {
			d3_DrawObjectShadowPatches(e);
		}
	}
	for (e = ((Ent*)d3_CulledObjectListHead); e != 0; e = e->next) {
		if (e->flags & 0x80) {
			d3_DrawObjectShadowPatches(e);
		}
	}
	if (!(*(char *)&d3_ShadowFormatHasAlpha)) {
		((Device*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x13, 5);
		((Device*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x14, 6);
	}
}
