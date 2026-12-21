typedef struct {
	float v;
	float pad[4];
} MOOD_GRAPH_SAMPLE;
/* SIZE 0x14 */

typedef struct {
	float f[10];
} MOOD_GRAPH_VALUES;
/* SIZE 0x28 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Pt5d36_99ec2c g_99ec2c[16];

extern float flt_10_0;

void d2_DrawLine(int, int, int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005b50e0 */
/* ADDRESS: GOLDDE 0x005c7460 */
void d2_DrawMoodHistoryGraph(MOOD_GRAPH_VALUES s, int w, int h)
{
	int step;
	int i;
	int x0;
	int x1;
	float m;
	float sy;
	float by;
	float t;
	float u;

	step = (w - 0x69) / 16;
	m = (-1.0f);
	for (i = 0; i < 16; i++) {
		if (m < ((MOOD_GRAPH_SAMPLE*) g_99ec2c)[i].v) {
			m = ((MOOD_GRAPH_SAMPLE*) g_99ec2c)[i].v;
		}
	}
	x0 = 0x2d;
	sy = (h - 0x1e);
	by = (float) (h - 0x20) + flt_10_0;
	for (i = 0; i < 15; i++) {
		x1 = x0 + step;
		t = ((MOOD_GRAPH_SAMPLE*) g_99ec2c)[i].v;
		u = ((MOOD_GRAPH_SAMPLE*) g_99ec2c)[i + 1].v;
		d2_DrawLine(x0, (by - t * sy), x1, (by - u * sy), 0x10, 0xee, 0x10);
		x0 = x1;
	}
	d2_DrawLine(
		step * 15 + 0x2d,
		(by - ((MOOD_GRAPH_SAMPLE*) g_99ec2c)[15].v * sy),
		step * 16 + 0x2d,
		(by - s.f[9] * sy),
		0x10,
		0xee,
		0x10
	);
}
