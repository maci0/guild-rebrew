/* SIZE 0x14 */
#include "Develop/client_types.h"
typedef GRAPH_SAMPLE Sample;

#include "Develop/Units/d2.v1/client_dialog_helpers.h"

extern GRAPH_SAMPLE gm_CityHistorySamples[16];

void d2_DrawLine(int, int, int, int, int, int, int);

#define CLAMP0(v) ((v) > 0.0 ? (v) : 0.0)

/* ADDRESS: GOLDDETL 0x005b5330 */
/* ADDRESS: GOLDDE 0x005c76b0 */
void d2_DrawMagentaHistoryGraph(GRAPH_VALUE cur, int w, int h)
{
	int step;
	float scale;
	float base;
	int x;
	int nx;
	int i;
	float prevValue;
	float nextValue;

	step = (w - 0x69) / 16;
	scale = (h - 0x1e);
	base = (h - 0x16);
	x = 0x2d;
	for (i = 1; i < 16; i++) {
		prevValue = (CLAMP0(gm_CityHistorySamples[i - 1].missing_residence_rate));
		nextValue = (CLAMP0(gm_CityHistorySamples[i].missing_residence_rate));
		nx = x + step;
		d2_DrawLine(x, (base - prevValue * scale), nx, (base - nextValue * scale), 0xee, 0x10, 0xee);
		x = nx;
	}
	prevValue = (CLAMP0(gm_CityHistorySamples[15].missing_residence_rate));
	nextValue = (CLAMP0(cur.c));
	d2_DrawLine(
		step * 15 + 0x2d,
		(base - prevValue * scale),
		step * 16 + 0x2d,
		(base - nextValue * scale),
		0xee,
		0x10,
		0xee
	);
}
