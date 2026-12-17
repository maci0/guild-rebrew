#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_tl.h"
#include "Develop/client_types.h"

#include <string.h>
typedef struct Obj {
	char pad0[0x190];
	int used;
	int pad194;
	int ready;
	char pad19c[0x1ac - 0x19c];
	int h1;
	char* h2;
	char name1[0x40];
	char name2[0x40];
	char pad234[0x2bc - 0x234];
} Obj;
/* SIZE 0x2bc */

extern D2_FORM_RECORD d2_Forms[];
extern int d3_RenderPixelFormat;

char* d3_FindTextureByName(const char* name);
void d2_BlitBufferToSurface(int a, int b, int c, int d, int e, int f, int g, int h);

#if defined(REBREW_GOLD)
typedef struct ObjGold {
	char pad0[0x1a4];
	char* h1;
	char* h2;
	char name1[0x40];
	char name2[0x40];
	char pad22c[0x2ac - 0x22c];
} ObjGold;

void d3_SetTextureColorKey(char* tex, int flag);
void d2_BlitSurfaceToTexture(int a, int b, int c, int d, int e, int f, int g, char* h);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, void* src, int dst_x, int dst_y, void* dst);

/* ADDRESS: GOLD 0x00474d80 */
void d2_CaptureFormPageTextures(int slot, char* upper, char* lower)
{
	ObjGold* form;
	char* upperTex;
	char* lowerTex;

	form = &((ObjGold*) 0xfb1020)[slot];
	upperTex = 0;
	if (upper != 0) {
		strcpy(form->name1, upper);
		upperTex = d3_FindTextureByName(upper);
		if (upperTex != 0) {
			d3_SetTextureColorKey(upperTex, 1);
			d2_BlitSurfaceToTexture(
				0,
				0,
				*(int*) (upperTex + 0x74),
				*(int*) (upperTex + 0x74),
				*(int*) (upperTex + 0x60),
				0,
				0,
				form->h2
			);
		}
	}
	if (lower != 0) {
		strcpy(form->name2, lower);
		lowerTex = d3_FindTextureByName(lower);
		if (lowerTex != 0) {
			d3_SetTextureColorKey(lowerTex, 1);
			d2_BlitSurfaceToTexture(
				0,
				0,
				*(int*) (lowerTex + 0x74),
				*(int*) (form->h2 + 8) - *(int*) (upperTex + 0x74),
				*(int*) (lowerTex + 0x60),
				0,
				*(int*) (upperTex + 0x74),
				form->h2
			);
		}
	}
	d2_BlitSurfaceToSurface(0, 0, *(int*) (form->h1 + 4), *(int*) (form->h1 + 8), form->h2, 0, 0, form->h1);
}
#else
/* ADDRESS: GOLDTL 0x004713b0 */
/* ADDRESS: GOLDDETL 0x004648b0 */
void d2_CaptureFormPageTextures(int slot, char* upperName, char* lowerName)
{
	Obj* form;
	char* upperTex;
	char* lowerTex;

	form = &((Obj*) d2_Forms)[slot];
	upperTex = 0;
	if (upperName) {
		strcpy(form->name1, upperName);
		upperTex = d3_FindTextureByName(upperName);
		if (upperTex) {
			d3_SetTextureFormatAndReload(upperTex, d3_RenderPixelFormat);
			d2_BlitBufferToSurface(
				0,
				0,
				((D3_TEXTURE_TL*) upperTex)->width,
				((D3_TEXTURE_TL*) upperTex)->width,
				((D3_TEXTURE_TL*) upperTex)->texture_handle.s32,
				0,
				0,
				form->h1
			);
		}
	}
	if (lowerName) {
		strcpy(form->name2, lowerName);
		lowerTex = d3_FindTextureByName(lowerName);
		if (lowerTex) {
			d3_SetTextureFormatAndReload(lowerTex, d3_RenderPixelFormat);
			d2_BlitBufferToSurface(
				0,
				0,
				((D3_TEXTURE_TL*) lowerTex)->width,
				*(int*) (form->h2 + 8),
				((D3_TEXTURE_TL*) lowerTex)->texture_handle.s32,
				0,
				((D3_TEXTURE_TL*) upperTex)->width,
				(int) form->h2
			);
		}
	}
}
#endif
