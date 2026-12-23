/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern int d3_ViewportRect[4];
/* clang-format on */
extern void* g_633418;
extern int g_14661a4;
extern float g_5ebbf8;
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
	scale *= g_5ebbf8;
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

extern int d3_ViewportRect[4];
#if defined(REBREW_GOLDDETL)
#define SKY_VIEW_TOP 0xfe7874
#define SKY_VIEW_RIGHT ((int) d3_ViewportRect + 0x8)
#define SKY_VIEW_BOTTOM ((int) d3_ViewportRect + 0xc)
#else
#define SKY_VIEW_TOP 0x1042574
#define SKY_VIEW_RIGHT ((int) d3_ViewportRect + 0x8)
#define SKY_VIEW_BOTTOM ((int) d3_ViewportRect + 0xc)
#endif
/* ADDRESS: GOLDTL 0x00458e00 */
/* ADDRESS: GOLDDETL 0x0044e5c0 */
char d3_RenderSkyLayer(char* dome, char* layer)
{
	void* obj;
	char* vt;
	float x;
	float y;
	float scale;
	float xstep;
	float ystep;
	unsigned char col[4];
	char* buf;
	int row;
	int col_idx;
	int shade;
	float* uv;
	if (dome != 0 && *(int*) (dome + 0xc) > 0 && layer != 0 && *(int*) (layer + 0x1c) != 0) {
		scale = *(float*) layer * 0.5f;
		scale = scale * 0.31830987334251404f;
		if (((unsigned char*) layer)[0x2a] == 0) {
			return 1;
		}
		obj = d3_Direct3DDevice8;
		vt = (char*) *(int*) obj;
		(*(void(__stdcall**)(void*, int, int))(vt + 0xf4))(obj, 0, *(int*) (*(int*) (layer + 0x1c) + 0x50));
		d3_SetRenderMaterialState(
			((unsigned char*) layer)[0x2a],
			((unsigned char*) layer)[0x26] & 1,
			0,
			(((unsigned char*) layer)[0x26] >> 1) & 1,
			0
		);
		if (((unsigned char*) layer)[0x26] & 1) {
			shade = ((unsigned char*) dome)[0xb];
			col[2] = ((((unsigned char*) dome)[0xa] * shade) >> 8);
			col[1] = ((((unsigned char*) dome)[9] * shade) >> 8);
			col[0] = ((((unsigned char*) dome)[8] * shade) >> 8);
		}
		else {
			*(unsigned int*) col = (((((unsigned char*) layer)[0x2a] << 8) | ((unsigned char*) dome)[0xa]) << 8 |
									((unsigned char*) dome)[9])
									   << 8 |
								   ((unsigned char*) dome)[8];
		}
		xstep = 0.1428571492433548f * ((float) (*(int*) SKY_VIEW_RIGHT - d3_ViewportRect[0]));
		ystep = (float) (*(int*) SKY_VIEW_BOTTOM - *(int*) SKY_VIEW_TOP) * 0.2f;
		obj = *(void**) dome;
		(*(void(__stdcall**)(void*, int, int, void**, int))(*(int*) obj + 0x2c))(
			obj,
			0,
			*(int*) (dome + 0xc) << 5,
			(void**) &buf,
			0x2000
		);
		row = 0;
		y = *(int*) SKY_VIEW_TOP;
		uv = (float*) (dome + 0x94);
		do {
			x = d3_ViewportRect[0];
			for (col_idx = 8; col_idx != 0; col_idx--, row++) {
				if (dome[0x30 + row] != 0) {
					*(float*) (buf + 0x20 * (row)) = x;
					*(float*) (buf + 0x20 * (row) + 4) = y;
					*(float*) (buf + 0x20 * (row) + 8) = 1.0f;
					*(float*) (buf + 0x20 * (row) + 0xc) = 1.0f;
					*(unsigned int*) (buf + 0x20 * (row) + 0x10) = *(unsigned int*) col;
					buf[0x20 * (row) + 0x17] = dome[0x60 + row];
					*(float*) (buf + 0x20 * (row) + 0x18) =
						(uv[2] + *(float*) (dome + 0x14)) * scale + *(float*) (layer + 4);
					*(float*) (buf + 0x20 * (row) + 0x1c) =
						-(*(float*) (layer + 0x18) * uv[0]) + *(float*) (layer + 0x14);
				}
				x += xstep;
				uv += 4;
			}
			y += ystep;
		} while (row < 0x30);
		obj = *(void**) dome;
		(*(void(__stdcall**)(void*))(*(int*) obj + 0x30))(obj);
		if (*(int*) (dome + 0xc) != 0 && *(int*) (dome + 0x10) != 0) {
			obj = d3_Direct3DDevice8;
			vt = (char*) *(int*) obj;
			(*(void(__stdcall**)(void*, int, int, int, int, int))(vt + 0x11c))(
				obj,
				4,
				0,
				*(int*) (dome + 0xc),
				0,
				*(int*) (dome + 0x10) / 3
			);
		}
		return 1;
	}
	return 0;
}
#endif
