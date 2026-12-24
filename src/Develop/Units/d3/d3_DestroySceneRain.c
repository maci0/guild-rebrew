/* d3_DestroySceneRain -- if(![0x6f0d8c]){ d3_DestroyRain([0x6f0dbc]); [0x6f0dbc]=0; }. */

#include "Develop/Units/d3/d3_object.h"

int d3_DestroyRain(int);

extern int cut_SkipMode;
/* ADDRESS: GOLDDE 0x004e33f0 */
/* ADDRESS: GOLDTL 0x004e4c60 */
/* ADDRESS: GOLDDETL 0x004d15e0 */
void d3_DestroySceneRain(void)
{
	if (cut_SkipMode == 0) {
		d3_DestroyRain(d3_ActiveRain);
		d3_ActiveRain = 0;
	}
}
