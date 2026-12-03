extern int* msx_SampleHandles[16];
extern int* msx_WaveDrivers[16];


/* ADDRESS: GOLD 0x0042c380 */
/* ADDRESS: GOLDTL 0x0042b2c0 */
/* ADDRESS: GOLDDE 0x00425670 */
int __cdecl msx_CountActiveWaveDrivers(void)
{
	int a;
	int n;

	n = 0;
	for (a = (int) msx_WaveDrivers; a < (int) msx_SampleHandles; a += 4) {
		if (*(int*) a != 0) {
			n++;
		}
	}
	return n;
}
