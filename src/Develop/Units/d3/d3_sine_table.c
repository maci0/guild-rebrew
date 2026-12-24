/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
extern int d3_SineTableReady;
/* clang-format on */

extern int d3_MaxLightingUpdateVerts;
extern int d3_MaxGeometryUpdateVerts;
extern int g_633b0c;
extern int g_633b08;
extern int g_633b10;
extern float g_fb993c[];
extern double acos(double);

/* ADDRESS: GOLD 0x00453910 */
/* ADDRESS: GOLDDE 0x00453920 */
void d3_InitSineTable(int param_1, int param_2)
{
	int i;

	for (i = 0; i < 0x400; i++) {
		g_fb993c[i + 1] = 1.0f - (float) acos((float) i * 0.0009765625f) * 0.636619747f;
	}

	d3_MaxLightingUpdateVerts = param_1;
	d3_MaxGeometryUpdateVerts = param_2;
	g_633b0c = 0;
	g_633b08 = 0;
	g_633b10 = 0;
}

/* ADDRESS: GOLD 0x00453980 */
/* ADDRESS: GOLDDE 0x00453990 */
int d3_ResetGeometryScratchState(void)
{
	int zero = 0;

	d3_MaxGeometryUpdateVerts = zero;
	d3_MaxLightingUpdateVerts = zero;
	d3_FrameUpdatedObjectCount = zero;
	d3_SineTableReady = zero;
	LightingUpdateCount = zero;
	return zero;
}
