/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_d3d.h"

extern int d3_ViewportRect[4];

/* SIZE 0x20 */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	unsigned int specular;
	float u;
	float v;
} Vertex;

typedef struct {
	void* m[28];
	int(__stdcall* DrawPrimitive)(void* self, int type, unsigned int fvf, Vertex* vertices, int count, int flags);
	void* m29[9];
	int(__stdcall* SetTexture)(void* self, int stage, void* texture);
} DeviceVtbl;

#define D3D_DEVICE_VTBL (*(DeviceVtbl**) d3d_Device)

void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_SetBlendAndAlphaState(char blend, char additive, unsigned int test);
#else
typedef struct Device Device;
typedef struct VBuf VBuf;

/* SIZE 0x1c */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	float u;
	float v;
} Vertex;

/* SIZE 0x14c */
typedef struct {
	void* m[61];
	long(__stdcall* SetIndices)(Device* self, unsigned int base, unsigned int index);
	void* m62[8];
	long(__stdcall* DrawPrimitive)(Device* self, int type, unsigned int start, unsigned int count);
	void* m71[5];
	long(__stdcall* SetVertexShader)(Device* self, unsigned int fvf);
	void* m77[6];
	long(__stdcall* SetStreamSource)(Device* self, unsigned int n, VBuf* vb, unsigned int stride);
} DeviceVtbl;

/* SIZE 0x4 */
struct Device {
	DeviceVtbl* vtbl;
};

/* SIZE 0x34 */
typedef struct {
	void* m[11];
	long(__stdcall* Lock)(VBuf* self, unsigned int off, unsigned int size, Vertex** out, unsigned int flags);
	long(__stdcall* Unlock)(VBuf* self);
} VBufVtbl;

/* SIZE 0x4 */
struct VBuf {
	VBufVtbl* vtbl;
};
#endif

/* SIZE 0x28 */
typedef struct {
	char pad0[8];
	float fade;
	char padc[0xc];
	float x0;
	float y0;
	float x1;
	float y1;
} Seg;

/* SIZE 0x94 */
typedef struct {
	int count;
	char pad4[4];
	int count0;
	int count1;
	char pad10[0x28];
	Seg* segs;
	float a0;
	float b0;
	float a;
	float b;
	float a1;
	float b1;
	char pad54[8];
	unsigned int last;
	unsigned int t0;
	unsigned int t1;
	unsigned int u0;
	unsigned int u1;
	char pad70[0x20];
	char* unk90;
} Lines;

void d3_UpdateSnowFlakes(Lines*, float);
#ifndef REBREW_GOLD
extern VBuf* d3_SnowVertexBuffer;

void d3_BeginScenePass(int, int, int);
void d3_SetRenderMaterialState(int, int, int, int, int);
void d3_EndScenePass(void);
#endif

/* ADDRESS: GOLDTL 0x00416a20 */
/* ADDRESS: GOLD 0x00415380 */
/* ADDRESS: GOLDDE 0x00415380 */
/* ADDRESS: GOLDDETL 0x00414e20 */
void d3_RenderSnowLines(Lines* l)
{
	int span;
	int rem;
	float dt;
	float z;
#ifdef REBREW_GOLD
	Vertex buf[192];
#else
	Vertex* buf;
#endif
	Seg* s;
	int i;
	int k;
	if (l == 0) {
		return;
	}
	if (l->t0 != l->t1) {
		if (((unsigned int) gm_GameTicks) >= l->t1) {
			l->count = l->count1;
		}
		else {
			span = l->t1 - l->t0;
			rem = l->t1 - ((unsigned int) gm_GameTicks);
			l->count = (span - rem) * l->count1 / span + l->count0 * rem / span;
		}
	}
	if (l->u0 != l->u1) {
		if (((unsigned int) gm_GameTicks) >= l->u1) {
			l->a = l->a1;
			l->b = l->b1;
		}
		else {
			span = l->u1 - l->u0;
			rem = l->u1 - ((unsigned int) gm_GameTicks);
			l->a = rem * l->a0 / span + (span - rem) * l->a1 / span;
			l->b = rem * l->b0 / span + (span - rem) * l->b1 / span;
		}
	}
	dt = (((unsigned int) gm_GameTicks) - l->last) * 0.1f;
	l->last = (gm_GameTicks);
	d3_UpdateSnowFlakes(l, dt);
#ifdef REBREW_GOLD
	d3d_BeginScene(0, 0, 1);
	d3d_SetBlendAndAlphaState(1, 1, 0);
	d3d_LastResult = D3D_DEVICE_VTBL->SetTexture(d3d_Device, 0, *(void**) (l->unk90 + 0x64));
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3_tools\\d3_tools.c",
			0xb7e,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, Snow->Texture->surftext)"
		);
	}
	k = 0;
	for (i = 0, s = l->segs; i < l->count; s++, i++) {
		if ((float) d3_ViewportRect[0] <= s->x0 && (float) d3_ViewportRect[2] > s->x1 &&
			(float) d3_ViewportRect[1] <= s->y0 && (float) d3_ViewportRect[3] > s->y1) {
			z = (1.0f - s->fade) * 0.025f;
			buf[k].x = (s->x0 + s->x1) * 0.5f;
			buf[k].y = s->y0;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 0.5f;
			buf[k].v = 0.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
			buf[k].x = s->x1;
			buf[k].y = s->y1;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 1.0f;
			buf[k].v = 1.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
			buf[k].x = s->x0;
			buf[k].y = s->y1;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 0.0f;
			buf[k].v = 1.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
		}
		if (k >= 0xc0) {
			d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 4, 0x1c4, buf, k, 0x1c);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xba8,
					"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, VertBuff, n, "
					"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
				);
			}
			k = 0;
		}
	}
	if (k != 0) {
		d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 4, 0x1c4, buf, k, 0x1c);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xbad,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, VertBuff, n, "
				"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
			);
		}
	}
	d3d_EndScene();
#else
	d3_BeginScenePass(0, 0, 0);
	d3_SetRenderMaterialState(0x7f, 1, 0, 0, 0);
	((Device*) d3_Direct3DDevice8)->vtbl->SetVertexShader((d3_Direct3DDevice8), 0x144);
	((Device*) d3_Direct3DDevice8)->vtbl->SetStreamSource((d3_Direct3DDevice8), 0, d3_SnowVertexBuffer, 0x1c);
	((Device*) d3_Direct3DDevice8)->vtbl->SetIndices((d3_Direct3DDevice8), 0, *(unsigned int*) (l->unk90 + 0x50));
	k = 0;
	for (i = 0, s = l->segs; i < l->count; s++, i++) {
		if (k == 0) {
			d3_SnowVertexBuffer->vtbl->Lock(d3_SnowVertexBuffer, 0, 0, &buf, 0x2000);
		}
		z = (1.0f - s->fade) * 0.025f;
		buf[k].x = (s->x0 + s->x1) * 0.5f;
		buf[k].y = s->y0;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 0.5f;
		buf[k].v = 0.0f;
		buf[k].color = 0x50646464;
		k++;
		buf[k].x = s->x1;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 1.0f;
		buf[k].v = 1.0f;
		buf[k].color = 0x50646464;
		k++;
		buf[k].x = s->x0;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 0.0f;
		buf[k].v = 1.0f;
		buf[k].color = 0x50646464;
		k++;
		if (k >= 0xc0) {
			d3_SnowVertexBuffer->vtbl->Unlock(d3_SnowVertexBuffer);
			((Device*) d3_Direct3DDevice8)->vtbl->DrawPrimitive((d3_Direct3DDevice8), 4, 0, k / 3);
			k = 0;
		}
	}
	if (k != 0) {
		d3_SnowVertexBuffer->vtbl->Unlock(d3_SnowVertexBuffer);
		((Device*) d3_Direct3DDevice8)->vtbl->DrawPrimitive((d3_Direct3DDevice8), 4, 0, k / 3);
	}
	d3_EndScenePass();
#endif
}
