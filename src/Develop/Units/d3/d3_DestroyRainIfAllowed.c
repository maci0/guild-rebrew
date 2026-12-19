/* d3_DestroyRainIfAllowed -- if(![0x6f0d8c]){ d3_DestroyRain([0x6f0dbc]); [0x6f0dbc]=0; }. */

#include "Develop/Units/d3/d3_object.h"

int d3_DestroyRain(int);

extern int cut_SkipMode;
void d3_DestroyRainIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		d3_DestroyRain(d3_ActiveRain);
		d3_ActiveRain = 0;
	}
}
