/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef Pt5d36_99ec2c Pt5d36;
/* SIZE 0x14 */

typedef struct {
	int f[10];
} Arg5d36;
/* SIZE 0x28 */

extern Pt5d36_99ec2c g_99ec2c[16];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_DrawLine(int, int, int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005b4f50 */
/* ADDRESS: GOLDDE 0x005c72d0 */
int d2_DrawHistoryGraph(Arg5d36 s, int w, int h)
{
	int steps[9];
	int step;
	int i;
	int m;
	int x0;
	int x1;
	float sy;
	float by;

	step = (w - 0x69) / 16;
	m = -1;
	steps[0] = 500;
	steps[1] = 1000;
	steps[2] = 2000;
	steps[3] = 4000;
	steps[4] = 8000;
	steps[5] = 10000;
	steps[6] = 15000;
	steps[7] = 20000;
	steps[8] = 50000;
	for (i = 0; i < 16; i++) {
		if (g_99ec2c[i].v > m) {
			m = g_99ec2c[i].v;
		}
	}
	m = (gm_CityPopulation > (float) m ? gm_CityPopulation : (float) m);
	for (i = 0; i < 8; i++) {
		if (m < steps[i]) {
			m = steps[i];
			break;
		}
	}
	sy = (float) (h - 0x1e) / m;
	by = (h - 0x16);
	x0 = 0x2d;
	for (i = 0; i < 15; i++) {
		x1 = x0 + step;
		d2_DrawLine(x0, (by - g_99ec2c[i].v * sy), x1, (by - g_99ec2c[i + 1].v * sy), 0x33, 0x33, 0x33);
		x0 = x1;
	}
	d2_DrawLine(
		step * 15 + 0x2d,
		(int) (by - g_99ec2c[15].v * sy),
		step * 16 + 0x2d,
		(by - gm_CityPopulation * sy),
		0x33,
		0x33,
		0x33
	);
	return m;
}
