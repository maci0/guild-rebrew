#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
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
	void *m[61];
	long (__stdcall *SetIndices)(Device *self, unsigned int base, unsigned int index);
	void *m62[8];
	long (__stdcall *DrawPrimitive)(Device *self, int type, unsigned int start, unsigned int count);
	void *m71[5];
	long (__stdcall *SetVertexShader)(Device *self, unsigned int fvf);
	void *m77[6];
	long (__stdcall *SetStreamSource)(Device *self, unsigned int n, VBuf *vb, unsigned int stride);
} DeviceVtbl;

/* SIZE 0x4 */
struct Device {
	DeviceVtbl *vtbl;
};

/* SIZE 0x34 */
typedef struct {
	void *m[11];
	long (__stdcall *Lock)(VBuf *self, unsigned int off, unsigned int size, Vertex **out, unsigned int flags);
	long (__stdcall *Unlock)(VBuf *self);
} VBufVtbl;

/* SIZE 0x4 */
struct VBuf {
	VBufVtbl *vtbl;
};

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
	Seg *segs;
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
	char *unk90;
} Lines;

extern VBuf *d3_SnowVertexBuffer;

void __cdecl d3_UpdateSnowFlakes(Lines *, float);
void __cdecl d3_BeginScenePass(int, int, int);
void __cdecl d3_SetRenderMaterialState(int, int, int, int, int);
void __cdecl d3_EndScenePass(void);

/* ADDRESS: GOLDTL 0x00416a20 */
/* ADDRESS: GOLDDE 0x00414e20 */
void __cdecl d3_RenderSnowLines(Lines *l)
{
	int span;
	int rem;
	float dt;
	float z;
	Vertex *buf;
	Seg *s;
	int i;
	int k;
	if (l == 0) {
		return;
	}
	if (l->t0 != l->t1) {
		if (((unsigned int)gm_GameTicks) >= l->t1) {
			l->count = l->count1;
		} else {
			span = l->t1 - l->t0;
			rem = l->t1 - ((unsigned int)gm_GameTicks);
			l->count = (span - rem) * l->count1 / span + l->count0 * rem / span;
		}
	}
	if (l->u0 != l->u1) {
		if (((unsigned int)gm_GameTicks) >= l->u1) {
			l->a = l->a1;
			l->b = l->b1;
		} else {
			span = l->u1 - l->u0;
			rem = l->u1 - ((unsigned int)gm_GameTicks);
			l->a = rem * l->a0 / span + (span - rem) * l->a1 / span;
			l->b = rem * l->b0 / span + (span - rem) * l->b1 / span;
		}
	}
	dt = (((unsigned int)gm_GameTicks) - l->last) * 0.1f;
	l->last = (gm_GameTicks);
	d3_UpdateSnowFlakes(l, dt);
	d3_BeginScenePass(0, 0, 0);
	d3_SetRenderMaterialState(0x7f, 1, 0, 0, 0);
	((Device*)d3_Direct3DDevice8)->vtbl->SetVertexShader((d3_Direct3DDevice8), 0x144);
	((Device*)d3_Direct3DDevice8)->vtbl->SetStreamSource((d3_Direct3DDevice8), 0, d3_SnowVertexBuffer, 0x1c);
	((Device*)d3_Direct3DDevice8)->vtbl->SetIndices((d3_Direct3DDevice8), 0, *(unsigned int *)(l->unk90 + 0x50));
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
				((Device*)d3_Direct3DDevice8)->vtbl->DrawPrimitive((d3_Direct3DDevice8), 4, 0, k / 3);
				k = 0;
			}
		}
	if (k != 0) {
		d3_SnowVertexBuffer->vtbl->Unlock(d3_SnowVertexBuffer);
		((Device*)d3_Direct3DDevice8)->vtbl->DrawPrimitive((d3_Direct3DDevice8), 4, 0, k / 3);
	}
	d3_EndScenePass();
}
