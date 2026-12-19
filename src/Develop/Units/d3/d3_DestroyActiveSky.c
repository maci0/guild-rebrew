extern int d3_ActiveSky;

int d3_DestroySky(int);

void d3_DestroyActiveSky(void)
{
	int h;

	h = d3_ActiveSky;
	if (h != 0) {
		d3_DestroySky(h);
		d3_ActiveSky = 0;
	}
}
