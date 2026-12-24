/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0041b820 */
/* ADDRESS: GOLDDETL 0x004194c0 */
void d3_SetGammaParams(float* brightness, float* contrast, float* gamma)
{
	int i;

	for (i = 0; i < 3; i++) {
		d3_GammaBrightness[i] = brightness[i];
		d3_GammaContrast[i] = contrast[i];
		d3_GammaExponent[i] = gamma[i];
	}
	d3_ApplyGammaRamp();
}
