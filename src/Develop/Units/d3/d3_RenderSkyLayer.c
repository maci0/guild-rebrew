/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
extern void* d3d_Device;
extern int d3d_LastResult;
#if defined(REBREW_GOLD)
void d3d_LogResultError(const char*, int, const char*);
void d3d_SetBlendAndAlphaState(unsigned char, unsigned char, unsigned char);

/* ADDRESS: GOLD 0x0045ce50 */
char d3_RenderSkyLayer(char* dome, char* layer)
{
	void* dev;
	float scale;
	int hr;
	unsigned int color;
	unsigned char shade;
	int i;
	float* uv;
	unsigned int* vtx;

	if (dome == 0 || *(int*) (dome + 0xaa8) <= 0 || layer == 0 || *(int*) (layer + 0x1c) == 0) {
		return 0;
	}
	scale = *(float*) layer * 0.5f * 0.31830987334251404f;
	if (((unsigned char*) layer)[0x26] != 0) {
		dev = d3d_Device;
		hr =
			(*(int(__stdcall**)(void*, int, int))(*(int*) dev + 0x98))(dev, 0, *(int*) (*(int*) (layer + 0x1c) + 0x64));
		d3d_LastResult = hr;
		if (hr != 0) {
			d3d_LogResultError((const char*) 0x5fcf1c, 0x26, (const char*) 0x5fcf3c);
		}
		d3d_SetBlendAndAlphaState(
			(((unsigned char*) layer)[0x26] != 0xff),
			(((unsigned char*) layer)[0x22] & 1),
			((((unsigned char*) layer)[0x22] >> 1) & 1)
		);
		if (((unsigned char*) layer)[0x22] & 1) {
			shade = ((unsigned char*) dome)[0xaa7];
			color =
				(((((unsigned int) ((unsigned char*) dome)[0xaa6] * shade) >> 8) << 16) |
				 ((((unsigned int) ((unsigned char*) dome)[0xaa5] * shade) >> 8) << 8) |
				 (((unsigned int) ((unsigned char*) dome)[0xaa4] * shade) >> 8));
		}
		else {
			color = ((unsigned int) ((unsigned char*) layer)[0x26] << 24) |
					((unsigned int) ((unsigned char*) dome)[0xaa6] << 16) |
					((unsigned int) ((unsigned char*) dome)[0xaa5] << 8) |
					(unsigned int) ((unsigned char*) dome)[0xaa4];
		}
		vtx = (unsigned int*) (dome + 0x10);
		uv = (float*) (dome + 0x604);
		for (i = 0; i < *(int*) (dome + 0xaa8); i++, uv += 4, vtx += 8) {
			if (((unsigned char*) vtx)[6] != 0) {
				vtx[0] = color;
				*(float*) &vtx[2] = (uv[2] + *(float*) (dome + 0xab0)) * scale + *(float*) (layer + 4);
				*(float*) &vtx[3] = -(*(float*) (layer + 0x18) * uv[0]) + *(float*) (layer + 0x14);
			}
		}
		if (*(int*) (dome + 0xaa8) != 0 && *(int*) (dome + 0xaac) != 0) {
			dev = d3d_Device;
			hr = (*(int(__stdcall**)(void*, int, int, void*, int, void*, int, int))(*(int*) dev + 0x74))(
				dev,
				4,
				0x1c4,
				dome,
				*(int*) (dome + 0xaa8),
				dome + 0x900,
				*(int*) (dome + 0xaac),
				0x1c
			);
			d3d_LastResult = hr;
			if (hr != 0) {
				d3d_LogResultError((const char*) 0x5fcf1c, 0x43, (const char*) 0x5fce40);
			}
			return d3d_LastResult == 0;
		}
	}
	return 1;
}
#else
void d3_SetRenderMaterialState(unsigned char, unsigned char, int, unsigned char, unsigned char);

extern int d3_ViewportRect[4];
#if defined(REBREW_GOLDDETL)
#define SKY_VIEW_TOP 0xfe7874
#define SKY_VIEW_RIGHT 0xfe7878
#define SKY_VIEW_BOTTOM 0xfe787c
#else
#define SKY_VIEW_TOP 0x1042574
#define SKY_VIEW_RIGHT 0x1042578
#define SKY_VIEW_BOTTOM 0x104257c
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
		xstep = (float) (*(int*) SKY_VIEW_RIGHT - d3_ViewportRect[0]) * 0.1428571492433548f;
		ystep = (float) (*(int*) SKY_VIEW_BOTTOM - *(int*) SKY_VIEW_TOP) * 0.2f;
		obj = *(void**) dome;
		(*(void(__stdcall**)(void*, int, int, void**, int))(*(int*) obj + 0x2c))(
			obj,
			0,
			*(int*) (dome + 0xc) << 5,
			(void**) &buf,
			0x2000
		);
		y = *(int*) SKY_VIEW_TOP;
		uv = (float*) (dome + 0x94);
		row = 0;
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
