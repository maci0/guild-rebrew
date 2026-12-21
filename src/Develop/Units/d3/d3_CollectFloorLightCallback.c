#if defined(REBREW_GOLD)
#define D3_FLOOR_LIGHT_SCALE_BASE 0x633740
#define D3_FLOOR_LIGHT_FLAG_OFFSET 0x211
#define D3_FLOOR_LIGHT_FLAG_MASK 0x10
#elif defined(REBREW_GOLDDETL)
#define D3_FLOOR_LIGHT_SCALE_BASE 0x661628
#else
#define D3_FLOOR_LIGHT_SCALE_BASE 0x6b8308
#endif
#if !defined(REBREW_GOLD)
#define D3_FLOOR_LIGHT_FLAG_OFFSET 0x215
#define D3_FLOOR_LIGHT_FLAG_MASK 4
#endif

#include <math.h>
extern const double dbl_1_0_alt;

typedef struct LightIter {
	char* obj;
	char* item;
} LightIter;

typedef struct Scene {
	int width;
	int pad4;
	char pad8[0x14];
	unsigned char* data;
#if defined(REBREW_GOLD)
	char pad20[0x80]; /* Gold native 441757 reads the scale at +0xa0. */
#else
	char pad20[0x40];
#endif
	float f60;
} Scene;

#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
#define dbl_1_0_alt 1.0
#define flt_0_5 (0.5f)
extern float g_633740;
#define D3_FLOOR_LIGHT_SCALE g_633740
#elif defined(REBREW_GOLDDETL)
extern float g_661628;
#define D3_FLOOR_LIGHT_SCALE g_661628
#else
#define dbl_1_0_alt 1.0
extern float g_6b8308;
#define D3_FLOOR_LIGHT_SCALE g_6b8308
#endif

void d3_TransformPoint(char* object, float* in, float* out);
int d3_GetFloorHeight(
	int* floor,
	float* worldPos,
	unsigned int coarse,
	unsigned int* gridX,
	unsigned int* gridZ,
	float* heightOut
);
/* ADDRESS: GOLDTL 0x0043ed30 */
/* ADDRESS: GOLDDETL 0x00437900 */
/* ADDRESS: GOLD 0x00441660 */
/* ADDRESS: GOLDDE 0x00441660 */
char d3_CollectFloorLightCallback(char* node, LightIter* it)
{
	float pt[4];
	float val;
	float light_radius;
	float t;
	float scale;
	int centerX;
	int centerY;
	int r;
	int r2;
	int w;
	int offset;
	int y1;
	int x0;
	int x1;
	int x;
	int y;
	Scene* sc;

	if (*(int*) (node + 0x218) == 7) {
		/* Gold native 441676 tests byte +0x211, bit 0x10. */
		if ((*(unsigned char*) (node + D3_FLOOR_LIGHT_FLAG_OFFSET) & D3_FLOOR_LIGHT_FLAG_MASK) != 0 && it->item == 0) {
			it->item = node;
		}
		return 1;
	}
	if (!(*(float*) (node + 0x94) > 0.0)) {
		return 1;
	}
	if (!(*(float*) (node + 0x90) > 0.0)) {
		return 1;
	}
	sc = (Scene*) it->obj;
	light_radius = *(float*) (node + 0x90);
	d3_TransformPoint(node, (float*) (node + 0x4c), pt);
	if (!(unsigned char)
			d3_GetFloorHeight(&sc->width, pt, 0, (unsigned int*) &centerX, (unsigned int*) &centerY, &val)) {
		return 1;
	}
	t = light_radius * light_radius - (pt[1] - val) * (pt[1] - val);
	if (!(t > 0.0)) {
		return 1;
	}
	scale = sqrt(t) / (D3_FLOOR_LIGHT_SCALE + sc->f60);
	w = sc->width;
	offset = w * centerY + centerX;
	if (scale > dbl_1_0_alt) {
		r = scale;
		r2 = (scale * scale + flt_0_5);
		y1 = (w - 1 < centerY + r) ? w - 1 : centerY + r;
		y = (centerY - r < 0) ? 0 : centerY - r;
		if (y <= y1) {
			do {
				x1 = (sc->width - 1 < centerX + r) ? sc->width - 1 : centerX + r;
				x0 = (centerX - r < 0) ? 0 : centerX - r;
				for (x = x0; x <= x1; x++) {
					if ((x - centerX) * (x - centerX) + (y - centerY) * (y - centerY) < r2) {
						sc->data[y * sc->width + x] |= 0x80;
					}
				}
				y++;
			} while (y <= y1);
			return 1;
		}
	}
	else {
		sc->data[offset] |= 0x80;
	}
	return 1;
}
