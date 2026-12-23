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

/* SIZE 0x14 */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
} Vertex;

/* SIZE 0x14c */
typedef struct {
	void* m[70];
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

/* SIZE 0x40 */
typedef struct {
	int count;
	char pad4[4];
	int count0;
	int count1;
	Seg* segs;
	float a0;
	float b0;
	float a;
	float b;
	float a1;
	float b1;
	unsigned int last;
	unsigned int t0;
	unsigned int t1;
	unsigned int u0;
	unsigned int u1;
} Lines;

void d3_UpdateRain(Lines*, float);
#ifndef REBREW_GOLD
extern VBuf* d3_RainVertexBuffer;

void d3_BeginScenePass(int, int, int);
void d3_SetRenderMaterialState(int, int, int, int, int);
void d3_EndScenePass(void);
#endif

/* ADDRESS: GOLD 0x00414590 */
/* ADDRESS: GOLDDE 0x00414590 */
/* ADDRESS: GOLDDETL 0x00414170 */
void d3_RenderRainLines(Lines* l)
{
	int span;
	int rem;
	float dt;
#ifdef REBREW_GOLD
	Vertex buf[128];
#else
	Vertex* buf;
#endif
	unsigned int color;
	int c1;
	int c2;
	float z;
	Seg* s;
	int i;
	int k;
	int n;
	float fade;
#ifdef REBREW_GOLD
	float left;
	float right;
	float top;
	float bottom;
#endif

#ifdef REBREW_GOLD
	if (l == 0) {
#else
	if (l == 0 || d3_RainVertexBuffer == 0) {
#endif
		return;
	}
	if (l->t0 != l->t1) {
		if ((unsigned int) gm_GameTicks >= l->t1) {
			l->count = l->count1;
		}
		else {
			span = l->t1 - l->t0;
			rem = l->t1 - (unsigned int) gm_GameTicks;
			l->count = (span - rem) * l->count1 / span + l->count0 * rem / span;
		}
	}
	if (l->u0 != l->u1) {
		if ((unsigned int) gm_GameTicks >= l->u1) {
			l->a = l->a1;
			l->b = l->b1;
		}
		else {
			span = l->u1 - l->u0;
			rem = l->u1 - (unsigned int) gm_GameTicks;
			l->a = rem * l->a0 / span + (span - rem) * l->a1 / span;
			l->b = rem * l->b0 / span + (span - rem) * l->b1 / span;
		}
	}
	dt = ((unsigned int) gm_GameTicks - l->last) * 0.1f;
	l->last = gm_GameTicks;
	if (l->count == 0) {
		return;
	}
	d3_UpdateRain(l, dt);
#ifdef REBREW_GOLD
	d3d_BeginScene(0, 0, 1);
	d3d_SetBlendAndAlphaState(1, 0, 0);
	n = l->count;
	fade = 1.0f - n * 0.0005f;
	c1 = (128.0f * fade);
	c2 = (fade * 96.0f);
	color = ((((c2 | 0xffff8000) << 8) | c1) << 8) | c1;
	k = 0;
	s = l->segs;
	for (i = 0; i < l->count; s++, i++) {
		left = (float) d3_ViewportRect[0];
		if (s->x0 >= left) {
			right = (float) d3_ViewportRect[2];
			if (s->x0 < right && s->x1 >= left && s->x1 < right) {
				top = (float) d3_ViewportRect[1];
				if (s->y0 >= top) {
					bottom = (float) d3_ViewportRect[3];
					if (s->y0 < bottom && s->y1 >= top && s->y1 < bottom) {
						z = (1.0f - s->fade) * 0.025f;
						buf[k].x = s->x0;
						buf[k].y = s->y0;
						buf[k].z = z;
						buf[k].rhw = 1.0f;
						buf[k].u = 0.0f;
						buf[k].v = 0.0f;
						buf[k].color = color;
						buf[k].specular = 0;
						k++;
						buf[k].x = s->x1;
						buf[k].y = s->y1;
						buf[k].z = z;
						buf[k].rhw = 1.0f;
						buf[k].u = 0.0f;
						buf[k].v = 0.0f;
						buf[k].color = color;
						buf[k].specular = 0;
						k++;
					}
				}
			}
		}
		if (k >= 0x80) {
			d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 2, 0x1c4, buf, k, 0x1c);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0x927,
					"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_LINELIST, D3DFVF_TLVERTEX, VertBuff, n, "
					"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
				);
			}
			k = 0;
		}
	}
	if (k != 0) {
		d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 2, 0x1c4, buf, k, 0x1c);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0x92c,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_LINELIST, D3DFVF_TLVERTEX, VertBuff, n, "
				"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
			);
		}
	}
	d3d_EndScene();
#else
	d3_BeginScenePass(0, 0, 0);
	d3_SetRenderMaterialState(0x80, 0, 0, 0, 0);
	((Device*) d3_Direct3DDevice8)->vtbl->SetVertexShader((d3_Direct3DDevice8), 0x44);
	((Device*) d3_Direct3DDevice8)->vtbl->SetStreamSource((d3_Direct3DDevice8), 0, d3_RainVertexBuffer, 0x14);
	n = l->count;
	fade = 1.0f - n * 0.0005f;
	c1 = (128.0f * fade);
	c2 = (fade * 96.0f);
	color = 0x80000000 | ((c2 & 0xff) << 16) | ((c1 & 0xff) << 8) | (c1 & 0xff);
	k = 0;
	s = l->segs;
	for (i = 0; i < l->count; s++, i++) {
		if (k == 0) {
			d3_RainVertexBuffer->vtbl->Lock(d3_RainVertexBuffer, 0, 0, &buf, 0x2000);
		}
		z = (1.0f - s->fade) * 0.025f;
		buf[k].x = s->x0;
		buf[k].y = s->y0;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].color = color;
		k++;
		buf[k].x = s->x1;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].color = color;
		k++;
		if (k >= 0x80) {
			d3_RainVertexBuffer->vtbl->Unlock(d3_RainVertexBuffer);
			((Device*) d3_Direct3DDevice8)->vtbl->DrawPrimitive((d3_Direct3DDevice8), 2, 0, k / 2);
			k = 0;
		}
	}
	if (k != 0) {
		d3_RainVertexBuffer->vtbl->Unlock(d3_RainVertexBuffer);
		((Device*) d3_Direct3DDevice8)->vtbl->DrawPrimitive((d3_Direct3DDevice8), 2, 0, k / 2);
	}
	d3_EndScenePass();
#endif
}
