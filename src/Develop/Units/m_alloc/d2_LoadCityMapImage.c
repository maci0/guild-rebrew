

extern int d2_CityMapPreviewSurface;
extern unsigned char gm_ActiveTownIndex;
extern char gm_TownTable[];
extern char d2_ResourceBaseDir[];
extern char str_fmt_s_bmp_maps_s_bmp[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern float flt_5_33;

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

	sprintf(path, "%sbmp\\maps\\%s.bmp", d2_ResourceBaseDir, gm_TownTable + gm_ActiveTownIndex * 756);
	img = (Bmp24Surf*) d2_LoadBmp24Surface(path);
	if (img != 0) {
		memset(desc, 0, sizeof(desc));
		desc[1] = img->w;
		desc[2] = img->h;
		d2_CityMapPreviewSurface = gfx_CreateSurface(desc, 0xb);
		d2_LockSurface(d2_CityMapPreviewSurface);
		d2_CopyRgb24ToSurface16(0, 0, img->w, img->h, img->pixels, 0, 0, d2_CityMapPreviewSurface);
		d2_CityMapWidth = img->w;
		d2_CityMapHeight = img->h;
		flt_5_33 = 7.5f;
		if (d2_CityMapWidth < 0x780) {
			flt_5_33 = 5.33f;
		}
		d3_UnlockSurfaceHandle(d2_CityMapPreviewSurface);
		d2_DestroySurface(img);
	}
#else
	char path[0x104];
	int* img;

	if (d2_CityMapPreviewSurface != 0) {
		d2_ReleaseSurfaceGroup(d2_CityMapPreviewSurface, 0);
		d2_CityMapPreviewSurface = 0;
	}
	sprintf(path, str_fmt_s_bmp_maps_s_bmp, d2_ResourceBaseDir, gm_TownTable + gm_ActiveTownIndex * 756);
	img = d2_LoadBmp24Surface(path);
	if (img != 0) {
		d2_CityMapPreviewSurface = d2_CreateTiledSurface(0, 0, img[1], img[2], img, 0x100);
		d2_CityMapWidth = img[1];
		d2_CityMapHeight = img[2];
		flt_5_33 = 7.5f;
		if (d2_CityMapWidth < 0x780) {
			flt_5_33 = 5.33f;
		}
		d2_ReleaseSurface(img);
	}
#endif
}
