/* d3_CreateSceneRain -- if(![0x6f0d8c]) *(0x6f0dbc)=d3_CreateRain(arg). */

#include "Develop/Units/d3/d3_object.h"

int d3_CreateRain(int);

extern int cut_SkipMode;
/* ADDRESS: GOLDDE 0x004e33d0 */
/* ADDRESS: GOLDDETL 0x004d15c0 */
void d3_CreateSceneRain(int a)
{
	if (cut_SkipMode == 0) {
		*&d3_ActiveRain = d3_CreateRain(a);
	}
}
