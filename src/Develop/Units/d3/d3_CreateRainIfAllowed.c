
/* d3_CreateRainIfAllowed -- if(![0x6f0d8c]) *(0x6f0dbc)=d3_CreateRain(arg). */

int d3_CreateRain(int);

extern int cut_SkipMode;
void d3_CreateRainIfAllowed(int a)
{
	if (cut_SkipMode == 0) {
		*(int*) 0x6f0dbc = d3_CreateRain(a);
	}
}
