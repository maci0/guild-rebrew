#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

/* TU-local externs: no subsystem header declares these yet. */
extern int d2_CityMapPreviewSurface;
extern char d2_ResourceBaseDir[];
/* Screen units per map unit; the wide maps use 7.5. */
float d2_CityMapScale = 5.33f;

int d2_LoadBmp24Surface(char*);
int d2_CreateTiledSurface(int, int, int, int, int*, int);
#if !defined(REBREW_GOLD)
void d2_ReleaseSurface(int*);
#endif

#ifdef REBREW_GOLD
typedef struct {
	int f0;
	int w;
	int h;
	int f0c[4];
	int pixels;
} D2_BMP24_SURFACE;
int d2_CreateSurface(int*, int);
void d2_LockSurface(int);
void d2_CopyRgb24ToSurface16(int, int, int, int, int, int, int, int);
void d2_ReleaseSurface(D2_BMP24_SURFACE*);
#endif
/* ADDRESS: GOLD 0x005b21e0 */
/* ADDRESS: GOLDTL 0x005bd820 */
/* ADDRESS: GOLDDETL 0x0059ffc0 */
/* ADDRESS: GOLDDE 0x005b2090 */
void d2_LoadCityMapImage(void)
{
#ifdef REBREW_GOLD
	char path[0x104];
	D2_BMP24_SURFACE* img;

	sprintf(path, "%sbmp\\maps\\%s.bmp", d2_ResourceBaseDir, gm_TownTable + gm_ActiveTownIndex * 756);
	img = (D2_BMP24_SURFACE*) d2_LoadBmp24Surface(path);
	if (img != 0) {
		{
			int desc[16];
			memset(desc, 0, sizeof(desc));
			desc[1] = img->w;
			desc[2] = img->h;
			d2_CityMapPreviewSurface = d2_CreateSurface(desc, 0xb);
			d2_LockSurface(d2_CityMapPreviewSurface);
			d2_CopyRgb24ToSurface16(0, 0, img->w, img->h, img->pixels, 0, 0, d2_CityMapPreviewSurface);
			d2_CityMapWidth = img->w;
			d2_CityMapHeight = img->h;
		}
		d2_CityMapScale = (d2_CityMapWidth >= 0x780) ? 7.5f : 5.33f;
		d2_UnlockSurface((void*) d2_CityMapPreviewSurface);
		d2_ReleaseSurface(img);
	}
#else
	char path[0x104];
	int* img;

	if (d2_CityMapPreviewSurface != 0) {
		((void (*)(void*, int)) d2_ReleaseSurfaceGroup)((void*) d2_CityMapPreviewSurface, 0);
		d2_CityMapPreviewSurface = 0;
	}
	sprintf(path, "%sbmp\\maps\\%s.bmp", d2_ResourceBaseDir, gm_TownTable + gm_ActiveTownIndex * 756);
	img = (int*) d2_LoadBmp24Surface(path);
	if (img != 0) {
		d2_CityMapPreviewSurface = d2_CreateTiledSurface(0, 0, img[1], img[2], img, 0x100);
		d2_CityMapWidth = img[1];
		d2_CityMapHeight = img[2];
		d2_CityMapScale = 7.5f;
		if (d2_CityMapWidth < 0x780) {
			d2_CityMapScale = 5.33f;
		}
		d2_ReleaseSurface(img);
	}
#endif
}
