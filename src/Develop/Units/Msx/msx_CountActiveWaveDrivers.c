#if defined(REBREW_GOLDDE)
#define WAVE_DRIVERS 0x6611f0
#define WAVE_DRIVERS_END 0x661230
#else
#define WAVE_DRIVERS 0x6b7ed0
#define WAVE_DRIVERS_END 0x6b7f10
#endif

/* ADDRESS: GOLDTL 0x0042b2c0 */
/* ADDRESS: GOLDDE 0x00425670 */
int __cdecl msx_CountActiveWaveDrivers(void)
{
	int a;
	int n;

	n = 0;
	for (a = WAVE_DRIVERS; a < WAVE_DRIVERS_END; a += 4) {
		if (*(int*) a != 0) {
			n++;
		}
	}
	return n;
}
