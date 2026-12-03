

extern int g_774a64;
extern unsigned char gm_ActiveTownIndex;
extern char gm_TownTable[];
extern char g_1015da0[];
extern char g_6ac3d0[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern float g_6ab3e0;

int __cdecl sprintf(char*, const char*, ...);
int* __cdecl d2_LoadBmp24Surface(char*);
int __cdecl d2_CreateTiledSurface(int, int, int, int, int*, int);
void __cdecl d2_ReleaseSurface(int*);

#ifdef REBREW_GOLD
#include <string.h>
typedef struct {
	int f0;
	int w;
	int h;
	int f0c[4];
	int pixels;
} Bmp24Surf;
int __cdecl gfx_CreateSurface(int*, int);
void __cdecl d2_LockSurface(int);
void __cdecl d2_CopyRgb24ToSurface16(int, int, int, int, int, int, int, int);
void __cdecl d3_UnlockSurfaceHandle(int);
void __cdecl d2_DestroySurface(Bmp24Surf*);
#endif

/* ADDRESS: GOLDDE 0x0059ffc0 */
void __cdecl d2_LoadCityMapImage(void)
{
#ifdef REBREW_GOLD
	int desc[16];
	char path[0x104];
	Bmp24Surf* img;

	sprintf(path, "%sbmp\\maps\\%s.bmp", g_1015da0, gm_TownTable + gm_ActiveTownIndex * 756);
	img = (Bmp24Surf*) d2_LoadBmp24Surface(path);
	if (img != 0) {
		memset(desc, 0, sizeof(desc));
		desc[1] = img->w;
		desc[2] = img->h;
		g_774a64 = gfx_CreateSurface(desc, 0xb);
		d2_LockSurface(g_774a64);
		d2_CopyRgb24ToSurface16(0, 0, img->w, img->h, img->pixels, 0, 0, g_774a64);
		g_778d24 = img->w;
		g_778d20 = img->h;
		g_6ab3e0 = 7.5f;
		if (g_778d24 < 0x780) {
			g_6ab3e0 = 5.33f;
		}
		d3_UnlockSurfaceHandle(g_774a64);
		d2_DestroySurface(img);
	}
#else
	char path[0x104];
	int* img;

	if (g_774a64 != 0) {
		d2_ReleaseSurfaceGroup(g_774a64, 0);
		g_774a64 = 0;
	}
	sprintf(path, g_6ac3d0, g_1015da0, gm_TownTable + gm_ActiveTownIndex * 756);
	img = d2_LoadBmp24Surface(path);
	if (img != 0) {
		g_774a64 = d2_CreateTiledSurface(0, 0, img[1], img[2], img, 0x100);
		g_778d24 = img[1];
		g_778d20 = img[2];
		g_6ab3e0 = 7.5f;
		if (g_778d24 < 0x780) {
			g_6ab3e0 = 5.33f;
		}
		d2_ReleaseSurface(img);
	}
#endif
}
