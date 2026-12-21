#include "Develop/Units/d3/client_lighting.h"

/* ADDRESS: GOLDDETL 0x0040daa0 */
/* ADDRESS: GOLDDE 0x0040dd90 */
int LightCalc(char* p)
{
	UpdateSceneLighting(*p);
	return 1;
}
