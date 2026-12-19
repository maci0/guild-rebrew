/* d3_CreateRainIfAllowed -- if(![0x6f0d8c]) *(0x6f0dbc)=d3_CreateRain(arg). */

#include "Develop/Units/d3/d3_object.h"

int d3_CreateRain(int);

extern int cut_SkipMode;
void d3_CreateRainIfAllowed(int a)
{
	if (cut_SkipMode == 0) {
		*&d3_ActiveRain = d3_CreateRain(a);
	}
}
