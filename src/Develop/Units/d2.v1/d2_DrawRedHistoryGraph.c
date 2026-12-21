/* SIZE 0x14 */
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef GRAPH_SAMPLE Sample;

/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
/* clang-format on */

extern GRAPH_SAMPLE gm_CityHistorySamples[16];

void d2_DrawLine(int, int, int, int, int, int, int);

#define CLAMP0(v) ((v) > 0.0 ? (v) : 0.0)

/* ADDRESS: GOLDDETL 0x005b5480 */
/* ADDRESS: GOLDDE 0x005c7800 */
void d2_DrawRedHistoryGraph(GRAPH_VALUE cur, int w, int h)
{
	int step;
	float scale;
	float base;
	int x;
	int nx;
	int i;
	float prevValue;
	float nextValue;
	float maxValue;

	step = (w - 0x69) / 16;
	maxValue = -1.0f;
	for (i = 0; i < 16; i++) {
		if (gm_CityHistorySamples[i].d > maxValue) {
			maxValue = gm_CityHistorySamples[i].d;
		}
	}
	scale = (h - 0x1e);
	base = (h - 0x16);
	x = 0x2d;
	for (i = 1; i < 16; i++) {
		prevValue = (CLAMP0(gm_CityHistorySamples[i - 1].b));
		nextValue = (CLAMP0(gm_CityHistorySamples[i].b));
		nx = x + step;
		d2_DrawLine(x, (base - prevValue * scale), nx, (base - nextValue * scale), 0xee, 0x10, 0x10);
		x = nx;
	}
	prevValue = (CLAMP0(gm_CityHistorySamples[15].b));
	nextValue = (CLAMP0(cur.b));
	d2_DrawLine(
		step * 15 + 0x2d,
		(base - prevValue * scale),
		step * 16 + 0x2d,
		(base - nextValue * scale),
		0xee,
		0x10,
		0x10
	);
}
