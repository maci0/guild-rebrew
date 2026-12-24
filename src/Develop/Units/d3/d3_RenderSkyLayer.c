/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern int d3_ViewportRect[4];
/* clang-format on */
extern void* g_633418;
extern int g_14661a4;
#if defined(REBREW_GOLD)
void d3d_LogResultError(const char*, int, const char*);
void d3d_SetBlendAndAlphaState(unsigned char, unsigned char, unsigned char);

/* ADDRESS: GOLD 0x0045ce50 */
/* ADDRESS: GOLDDE 0x0045ce60 */
char d3_RenderSkyLayer(char* dome, char* layer)
{
	float scale;
	unsigned int color;
	unsigned char rgb[4];
	int i;
	float* uv;
	unsigned int* vtx;
	float f;

	if (dome == 0 || *(int*) (dome + 0xaa8) <= 0 || layer == 0 || *(int*) (layer + 0x1c) == 0) {
		return 0;
	}
	scale = *(float*) layer;
	scale *= 0.5f;
	scale *= 0.31830987f;
	if (((unsigned char*) layer)[0x26] == 0) {
		return 1;
	}
	g_14661a4 = ((int(__stdcall*)(void*, int, void*))(
		*(int**) g_633418
	)[0x98 / 4])(g_633418, 0, (void*) *(int*) (*(int*) (layer + 0x1c) + 0x64));
	if (g_14661a4 != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_sky.c",
			0x26,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, l->t->surftext)"
		);
	}
	d3d_SetBlendAndAlphaState(
		((unsigned char*) layer)[0x26] < 0xff,
		((unsigned char*) layer)[0x22] & 1,
		(((unsigned char*) layer)[0x22] >> 1) & 1
	);
	if (((unsigned char*) layer)[0x22] & 1) {
		rgb[2] = ((unsigned char*) dome)[0xaa6] * ((unsigned char*) dome)[0xaa7] >> 8;
		rgb[1] = ((unsigned char*) dome)[0xaa5] * ((unsigned char*) dome)[0xaa7] >> 8;
		rgb[0] = ((unsigned char*) dome)[0xaa4] * ((unsigned char*) dome)[0xaa7] >> 8;
		color = *(unsigned int*) rgb;
	}
	else {
		color = (unsigned short) (((unsigned char*) layer)[0x26] << 8);
		color |= ((unsigned char*) dome)[0xaa6];
		color = (color << 8) | ((unsigned char*) dome)[0xaa5];
		color = (color << 8) | ((unsigned char*) dome)[0xaa4];
	}
	i = 0;
	if (*(int*) (dome + 0xaa8) > 0) {
		uv = (float*) (dome + 0x604);
		vtx = (unsigned int*) (dome + 0x10);
		do {
			if (((unsigned char*) vtx)[6] != 0) {
				f = uv[2];
				vtx[0] = color;
				f += *(float*) (dome + 0xab0);
				f *= scale;
				*(float*) &vtx[2] = f + *(float*) (layer + 4);
				f = *(float*) (layer + 0x18) * uv[0];
				f = -f;
				*(float*) &vtx[3] = f + *(float*) (layer + 0x14);
			}
			i++;
			uv += 4;
			vtx += 8;
		} while (i < *(int*) (dome + 0xaa8));
	}
	if (*(int*) (dome + 0xaa8) != 0 && *(int*) (dome + 0xaac) != 0) {
		g_14661a4 = ((int(__stdcall*)(void*, int, int, void*, int, void*, int, int))(
			*(int**) g_633418
		)[0x74 / 4])(g_633418, 4, 0x1c4, dome, *(int*) (dome + 0xaa8), dome + 0x900, *(int*) (dome + 0xaac), 0x1c);
		if (g_14661a4 != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_sky.c",
				0x43,
				"d3d_Device->lpVtbl->DrawIndexedPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, "
				"(void*)&s->buffer, s->num_buffer, s->indices, s->num_indices, D3DDP_DONOTUPDATEEXTENTS | "
				"D3DDP_DONOTLIGHT | D3DDP_DONOTCLIP)"
			);
		}
		return g_14661a4 == 0;
	}
	return 1;
}
#else
void d3_SetRenderMaterialState(unsigned char, unsigned char, int, unsigned char, unsigned char);

typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int diffuse;
	unsigned char specular[4];
	float u;
	float v;
} SKY_VERTEX;

typedef struct {
	void* vertexBuffer;
	void* indexBuffer;
	unsigned char color[4];
	int vertexCount;
	int indexCount;
	float angle;
	char pad_18[0x18];
	unsigned char visible[0x30];
	unsigned char alpha[0x30];
	float samples[0x30][4];
} SKY_DOME;

typedef struct {
	float scale;
	float uOffset;
	char pad_08[0xc];
	float vOffset;
	float vScale;
	char* texture;
	char pad_20[6];
	unsigned char flags;
	char pad_27[3];
	unsigned char alpha;
} SKY_LAYER;

/* ADDRESS: GOLDTL 0x00458e00 */
/* ADDRESS: GOLDDETL 0x0044e5c0 */
char d3_RenderSkyLayer(SKY_DOME* dome, SKY_LAYER* layer)
{
	float x;
	float y;
	float scale;
	float xstep;
	float ystep;
	float f;
	unsigned char col[4];
	SKY_VERTEX* buf;
	int i;
	int row;
	int column;
	int shade;

	if (dome != 0 && dome->vertexCount > 0 && layer != 0 && layer->texture != 0) {
		scale = layer->scale * 0.5f;
		scale = scale * 0.31830987334251404f;
		if (layer->alpha == 0) {
			return 1;
		}
		((void(__stdcall*)(void*, int, int))(
			*(void***) d3_Direct3DDevice8
		)[0xf4 / 4])(d3_Direct3DDevice8, 0, *(int*) (layer->texture + 0x50));
		d3_SetRenderMaterialState(layer->alpha, layer->flags & 1, 0, (layer->flags >> 1) & 1, 0);
		if (layer->flags & 1) {
			shade = dome->color[3];
			col[2] = (dome->color[2] * shade) >> 8;
			col[1] = (dome->color[1] * shade) >> 8;
			col[0] = (dome->color[0] * shade) >> 8;
		}
		else {
			*(unsigned int*) col = (((layer->alpha << 8 | dome->color[2]) << 8) | dome->color[1]) << 8 | dome->color[0];
		}
		xstep = (float) (d3_ViewportRect[2] - d3_ViewportRect[0]);
		xstep *= 0.1428571492433548f;
		ystep = (float) (d3_ViewportRect[3] - d3_ViewportRect[1]) * 0.2f;
		((void(__stdcall*)(void*, int, int, void**, int))(
			*(void***) dome->vertexBuffer
		)[0x2c / 4])(dome->vertexBuffer, 0, dome->vertexCount << 5, (void**) &buf, 0x2000);
		y = d3_ViewportRect[1];
		for (row = 0; row < 6; row++) {
			x = d3_ViewportRect[0];
			for (column = 0; column < 8; column++) {
				i = row * 8 + column;
				if (dome->visible[i] != 0) {
					buf[i].x = x;
					buf[i].y = y;
					buf[i].z = 1.0f;
					buf[i].rhw = 1.0f;
					buf[i].diffuse = *(unsigned int*) col;
					buf[i].specular[3] = dome->alpha[i];
					buf[i].u = (dome->samples[i][3] + dome->angle) * scale + layer->uOffset;
					f = layer->vScale * dome->samples[i][1];
					f = -f;
					buf[i].v = f + layer->vOffset;
				}
				x += xstep;
			}
			y += ystep;
		}
		((void(__stdcall*)(void*))(*(void***) dome->vertexBuffer)[0x30 / 4])(dome->vertexBuffer);
		if (dome->vertexCount != 0 && dome->indexCount != 0) {
			((void(__stdcall*)(void*, int, int, int, int, int))(
				*(void***) d3_Direct3DDevice8
			)[0x11c / 4])(d3_Direct3DDevice8, 4, 0, dome->vertexCount, 0, dome->indexCount / 3);
		}
		return 1;
	}
	return 0;
}
#endif
