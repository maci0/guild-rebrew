
// d3_DestroyRainIfAllowed — if(![0x6f0d8c]){ d3_DestroyRain([0x6f0dbc]); [0x6f0dbc]=0; }.

int __cdecl d3_DestroyRain(int);

extern int cut_SkipMode;
void __cdecl d3_DestroyRainIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		d3_DestroyRain(*(int*) 0x6f0dbc);
		*(int*) 0x6f0dbc = 0;
	}
}
