typedef struct Vtx {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	float u;
	float v;
} Vtx;
/* SIZE 0x1c */

/* ADDRESS: GOLDTL 0x0047b8b0 */
/* ADDRESS: GOLDDETL 0x0046a8a0 */
int d2_BuildQuadVertices(int x, int y, int w, int h, Vtx* v)
{
	v[0].x = (x - 0.5f);
	v[0].y = (y - 0.5f);
	v[0].z = 0.0f;
	v[0].rhw = 1.0f;
	v[0].color = 0xffffffff;
	v[0].u = 0.0f;
	v[0].v = 0.0f;
	v[1].x = (w + (x - 0.5f));
	v[1].y = (y - 0.5f);
	v[1].z = 0.0f;
	v[1].rhw = 1.0f;
	v[1].color = 0xffffffff;
	v[1].u = 1.0f;
	v[1].v = 0.0f;
	v[2].x = (x - 0.5f);
	v[2].y = (h + (y - 0.5f));
	v[2].z = 0.0f;
	v[2].rhw = 1.0f;
	v[2].color = 0xffffffff;
	v[2].u = 0.0f;
	v[2].v = 1.0f;
	v[3].x = (w + (x - 0.5f));
	v[3].y = (y - 0.5f);
	v[3].z = 0.0f;
	v[3].rhw = 1.0f;
	v[3].color = 0xffffffff;
	v[3].u = 1.0f;
	v[3].v = 0.0f;
	v[4].x = (w + (x - 0.5f));
	v[4].y = (h + (y - 0.5f));
	v[4].z = 0.0f;
	v[4].rhw = 1.0f;
	v[4].color = 0xffffffff;
	v[4].u = 1.0f;
	v[4].v = 1.0f;
	v[5].x = (x - 0.5f);
	v[5].y = (h + (y - 0.5f));
	v[5].z = 0.0f;
	v[5].rhw = 1.0f;
	v[5].color = 0xffffffff;
	v[5].u = 0.0f;
	v[5].v = 1.0f;
	return 1;
}

typedef struct Tex {
	char pad0[0x20];
	int handle;
	char pad24[0x54 - 0x24];
	int size;
} Tex;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/render_quad.h"

void d2_SetQuadVertexColor(RENDER_QUAD* q, unsigned char r, unsigned char g, unsigned char b);

/* ADDRESS: GOLDTL 0x0047c1f0 */
/* ADDRESS: GOLDDETL 0x0046b1e0 */
RENDER_QUAD* d2_QueueClippedTexturedQuad(float u, float v, int w, int h, Tex* tex, int x, int y)
{
	int cw;
	int ch;
	float du;
	float dv;
	int tw;
	int th;
	float z;
	float rhw;
	RENDER_QUAD* q;
	int i;

	du = 0.0f;
	dv = 0.0f;
	cw = w;
	ch = h;
	tw = tex->size;
	th = tex->size;
	if (d2_QueuedQuadCount >= 0x400) {
		return 0;
	}
	if (x + w < d2_ClipLeft || x > d2_ClipRight || y + h < d2_ClipTop || y > d2_ClipBottom) {
		return 0;
	}
	if (x < d2_ClipLeft) {
		du = (d2_ClipLeft - x);
		x = d2_ClipLeft;
		cw = (w - du);
	}
	if (y < d2_ClipTop) {
		dv = (d2_ClipTop - y);
		y = d2_ClipTop;
		ch = (h - dv);
	}
	if (x + cw > d2_ClipRight) {
		cw = d2_ClipRight - x;
	}
	if (ch + y > d2_ClipBottom) {
		ch = d2_ClipBottom - y;
	}
	q = &d2_QueuedQuads[d2_QueuedQuadCount];
	if (d2_BuildQuadVertices(x, y, cw, ch, (Vtx*) q) == 0) {
		return 0;
	}
	du = du / w;
	q->tex = tex->handle;
	dv = dv / h;
	q->v[0].u = du + u;
	q->v[0].v = dv + v;
	q->v[1].u = (float) cw / tw + du + u;
	q->v[1].v = q->v[0].v;
	q->v[2].u = q->v[0].u;
	q->v[2].v = (float) ch / th + dv + v;
	q->v[3].u = q->v[1].u;
	q->v[3].v = q->v[0].v;
	q->v[4].u = q->v[1].u;
	q->v[4].v = q->v[2].v;
	q->v[5].u = q->v[0].u;
	q->v[5].v = q->v[2].v;
	z = 1.0f - d2_DrawDepthIndex * 0.001f;
	rhw = d2_DrawDepthIndex * 0.001f + 0.01f;
	for (i = 0; i < 6; i++) {
		q->v[i].z = z;
		q->v[i].rhw = rhw;
	}
	d2_QueuedQuadCount++;
	d2_DrawDepthIndex++;
	d2_SetQuadVertexColor(q, 200, 200, 200);
	return q;
}
