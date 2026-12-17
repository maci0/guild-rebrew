#include "Develop/Units/d3/client_lighting.h"

/* ADDRESS: GOLDDETL 0x0040daa0 */
int LightCalc(char* p)
{
	UpdateSceneLighting(*p);
	return 1;
}
