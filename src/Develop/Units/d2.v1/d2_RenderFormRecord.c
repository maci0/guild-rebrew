#include "Develop/Units/d2.v1/gold_window.h"

typedef struct {
	char pad0[0x50];
	short w;
	short h;
} D2_FORM_TEX_DEF;
/* SIZE 0x54 */

extern void d2_ClearSurfaceClippedRect(int, int, int, int, int);
extern void d2_BlitSurfaceToSurface(int, int, int, int, int, int, int, int);
extern void d2_UnlockSurface(int);
extern char d3_DrawRotatedTextureQuad(char*, int, int, float, float, float, float);
extern void d2_LockSurface(int);
extern void d2_BlitClippedRegion(int, int, int, int, int);
extern void d2_DrawSurfaceRect(int, int, int, int, unsigned char, unsigned char, unsigned char, int);
extern void* d2_GetResourceData(int);
extern int d2_GetResourceBankEntry(int, unsigned int);
extern void d2_SetClipRect(int, int, int, int);
extern int d2_DrawSpriteFromSet(int, int, int, char*, unsigned char);
extern void d2_SetSurfaceClipRect(int, int, int, int, int);
extern int d2_BlitSurface(int, int, int, int, int, int, int, int, int);

extern unsigned char d2_DirectDrawModeFlag;
extern char* d2_BlackTexture;
extern int d2_ScreenSurface;
extern void* g_6ed930;
extern int d2_ClipLeft;
extern int d2_ClipTop;
extern int d2_ClipRight;
extern int d2_ClipBottom;
extern char* d2_FileObjTable;
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
/* ADDRESS: GOLD 0x004713b0 */
/* ADDRESS: GOLDDE 0x004713c0 */
void d2_RenderFormRecord(unsigned char* rec, int surf)
{
	int flags;
	int a;
	int b;
	int c;
	int d;
	int i;
	int j;
	int w;
	int h;
	int clipLeft;
	int clipTop;
	int clipRight;
	int clipBottom;
	int oy;
	int tileX;
	int tileY;
	int tileW;
	int tileH;
	int rows;
	int cols;
	char* tex;
	int obj;
	char* entry;
	D2_FORM_TEX_DEF* def;
	int* p;

	flags = *(int*) (rec + 0xc);
	if ((flags & 0x400) != 0) {
		d2_ClearSurfaceClippedRect(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			surf
		);
	}
	flags = *(int*) (rec + 0xc);
	if ((flags & 0x400) == 0 && (flags & 1) == 0 && d2_DirectDrawModeFlag != 1 && *(int*) (rec + 0x270) < 2 &&
		(flags & 0x1000) != 0) {
		d2_BlitSurfaceToSurface(
			0,
			0,
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			*(int*) (rec + 0x20),
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			surf
		);
	}
	if (*(int*) (rec + 0x270) == 2 && (*(int*) (rec + 0xc) & 0x1000) != 0 && d2_DirectDrawModeFlag != 1) {
		d2_BlitSurfaceToSurface(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			surf,
			0,
			0,
			*(int*) (rec + 0x20)
		);
	}

	a = *(int*) (rec + 0x398) + *(short*) (rec + 4);
	b = *(int*) (rec + 0x39c) + *(short*) (rec + 6);
	c = *(short*) (rec + 8) - *(int*) (rec + 0x3a0) - *(int*) (rec + 0x398);
	d = *(short*) (rec + 0xa) - *(int*) (rec + 0x3a4) - *(int*) (rec + 0x39c);

	if ((*(unsigned char*) (rec + 0xc) & 1) != 0 && *(int*) (rec + 0x270) == 2 && d2_DirectDrawModeFlag != 1) {
		if (d2_BlackTexture != 0 && surf == d2_ScreenSurface) {
			d2_UnlockSurface(d2_ScreenSurface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				a + c / 2,
				b + d / 2,
				0,
				(float) c / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				(float) d / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				*(float*) (rec + 0x394)
			);
			d2_LockSurface(d2_ScreenSurface);
		}
		else {
			d2_BlitClippedRegion(
				*(short*) (rec + 4),
				*(short*) (rec + 6),
				*(short*) (rec + 8),
				*(short*) (rec + 0xa),
				surf
			);
		}
		if ((*(int*) (rec + 0xc) & 0x1000) != 0) {
			d2_BlitSurfaceToSurface(
				*(short*) (rec + 4),
				*(short*) (rec + 6),
				*(short*) (rec + 8),
				*(short*) (rec + 0xa),
				surf,
				0,
				0,
				*(int*) (rec + 0x24)
			);
		}
	}

	if ((*(unsigned char*) (rec + 0xc) & 1) != 0 && d2_DirectDrawModeFlag == 1) {
		if (d2_BlackTexture != 0 && surf == d2_ScreenSurface) {
			d2_UnlockSurface(d2_ScreenSurface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				a + c / 2,
				b + d / 2,
				0,
				(float) c / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				(float) d / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				*(float*) (rec + 0x394)
			);
			d2_LockSurface(d2_ScreenSurface);
		}
		else {
			d2_BlitClippedRegion(
				*(short*) (rec + 4),
				*(short*) (rec + 6),
				*(short*) (rec + 8),
				*(short*) (rec + 0xa),
				surf
			);
		}
	}

	if (*(char**) (rec + 0x390) != 0 && surf == d2_ScreenSurface) {
		d2_UnlockSurface(d2_ScreenSurface);
		d3_DrawRotatedTextureQuad(
			*(char**) (rec + 0x390),
			a + c / 2,
			b + d / 2,
			0,
			(float) c / (float) *(unsigned int*) (*(char**) (rec + 0x390) + 0x74),
			(float) d / (float) *(unsigned int*) (*(char**) (rec + 0x390) + 0x74),
			*(float*) (rec + 0x394)
		);
		d2_LockSurface(d2_ScreenSurface);
	}

	if ((*(unsigned char*) (rec + 0xc) & 2) != 0) {
		d2_DrawSurfaceRect(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8) - 1,
			*(short*) (rec + 0xa) - 1,
			255,
			255,
			255,
			surf
		);
	}

	{
		if (*(int*) (rec + 0x388) != -1 && (tex = (char*) d2_GetResourceData(*(int*) (rec + 0x388))) != 0) {
			h = 0;
			w = 0;
			clipLeft = d2_ClipLeft;
			clipTop = d2_ClipTop;
			clipRight = d2_ClipRight;
			clipBottom = d2_ClipBottom;
			if ((*(unsigned char*) (rec + 0xc) & 4) != 0) {
				obj = (int) d2_GetResourceData(*(int*) (rec + 0x278));
				entry = (char*) d2_GetResourceBankEntry(obj, 4);
				h = *(unsigned short*) (entry + 0xa);
				entry = (char*) d2_GetResourceBankEntry(obj, 6);
				w = *(unsigned short*) (entry + 6);
			}
			d2_SetClipRect(
				*(short*) (rec + 4) + w,
				*(short*) (rec + 6) + h,
				*(short*) (rec + 8) - w + *(short*) (rec + 4),
				*(short*) (rec + 0xa) - h + *(short*) (rec + 6)
			);
			def = &((D2_FORM_TEX_DEF*) d2_FileObjTable)[*(int*) (rec + 0x388)];
			if (*(int*) (rec + 0x248) >= 0) {
				oy = *(short*) (rec + 6) - *(int*) (rec + 0x248) % def->h;
			}
			else {
				oy = *(short*) (rec + 6) - *(int*) (rec + 0x248) % def->h - def->h;
			}
			for (i = 0; i < *(short*) (rec + 0xa) / def->h + 1.5f; i++) {
				for (j = 0; j < *(short*) (rec + 8) / def->w + 1.5f; j++) {
					d2_DrawSpriteFromSet(def->w * j + w + *(short*) (rec + 4), def->h * i + oy + h, surf, tex, 0);
				}
			}
			d2_SetClipRect(clipLeft, clipTop, clipRight, clipBottom);
		}
	}

	if (((GOLD_GUI_WINDOW*) rec)->map_preview_enabled != 0) {
		tileH = ((int*) g_6ed930)[2];
		tileW = ((int*) g_6ed930)[1];
		d2_SetSurfaceClipRect(
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			*(short*) (rec + 8),
			*(short*) (rec + 0xa),
			surf
		);
		if (*(int*) (rec + 0x248) >= 0) {
			tileY = *(short*) (rec + 6) - *(int*) (rec + 0x248) % tileH;
		}
		else {
			tileY = *(short*) (rec + 6) - *(int*) (rec + 0x248) % tileH - tileH;
		}
		if (*(int*) (rec + 0x258) >= 0) {
			tileX = *(short*) (rec + 4) - *(int*) (rec + 0x258) % tileW;
		}
		else {
			tileX = *(short*) (rec + 4) - *(int*) (rec + 0x258) % tileW - tileW;
		}
		rows = *(short*) (rec + 0xa) / tileH + 2;
		cols = *(short*) (rec + 8) / tileW + 2;
		for (i = 0; i < rows; i++) {
			for (j = 0; j < cols; j++) {
				d2_BlitSurfaceToSurface(
					0,
					0,
					((int*) g_6ed930)[1],
					((int*) g_6ed930)[2],
					(int) g_6ed930,
					tileX + j * tileW,
					tileY + i * tileH,
					surf
				);
			}
		}
		d2_SetSurfaceClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight, surf);
	}

	if (*(int*) (rec + 0x28) != 0) {
		p = (int*) (*(int*) (rec + 0x28));
		d2_BlitSurface(
			0,
			0,
			*(int*) ((char*) p + 4),
			*(int*) ((char*) p + 8),
			(int) p,
			*(short*) (rec + 4),
			*(short*) (rec + 6),
			surf,
			1
		);
	}
}
