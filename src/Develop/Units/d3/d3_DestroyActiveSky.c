extern int d3_ActiveSky;

int d3_FreeSkyDome(int);

/* ADDRESS: GOLDDE 0x0045db20 */
void d3_DestroyActiveSky(void)
{
	int h;

	h = d3_ActiveSky;
	if (h != 0) {
		d3_FreeSkyDome(h);
		d3_ActiveSky = 0;
	}
}
