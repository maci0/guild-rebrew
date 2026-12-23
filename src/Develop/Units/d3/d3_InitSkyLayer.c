/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
} D3_SKY_COLOR;

extern int d3_CutsceneSkyDome;
extern int cut_SkipMode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_CutsceneSkyLayer;

#ifdef REBREW_GOLD
int* d3_CreateSky(float a, float b, float c);
#else
int d3_CreateSky(float a, float b, float c);
#endif
int d3_CreateSkyLayer(int h, int a, int b, D3_SKY_COLOR c, float d, int e, float f, float g);
void d3_SetSkyLayerScrollSpeed(int h, int s, int a);
void d3_SetSkyLayerTransition(int h, int s, int a, float b);

/* ADDRESS: GOLD 0x004e32f0 */
/* ADDRESS: GOLDTL 0x004e4b60 */
/* ADDRESS: GOLDDETL 0x004d14e0 */
/* ADDRESS: GOLDDE 0x004e32f0 */
void d3_InitSkyLayer(char* textureName)
{
	D3_SKY_COLOR c;

	if (cut_SkipMode == 0) {
		d3_ActiveSky = d3_CutsceneSkyDome = (int) d3_CreateSky(-2.25f, -0.2f, 600.0f);
		*(int*) &c = 0;
		c.b = 0;
		d3_CutsceneSkyLayer = d3_CreateSkyLayer(d3_CutsceneSkyDome, 0, (int) textureName, c, 3.0f, 0, 0.8f, -0.25f);
		d3_SetSkyLayerScrollSpeed(d3_CutsceneSkyDome, d3_CutsceneSkyLayer, 0);
		d3_SetSkyLayerTransition(d3_CutsceneSkyDome, d3_CutsceneSkyLayer, 0xff, 10.0f);
	}
}
