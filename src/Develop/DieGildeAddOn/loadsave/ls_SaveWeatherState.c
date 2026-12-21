extern int gm_WeatherWave;

unsigned int vfs_fwrite(void*, int, int, int);

/* ADDRESS: GOLDDETL 0x005c9eb0 */
/* ADDRESS: GOLDDE 0x005dbfc0 */
int ls_SaveWeatherState(int saveStream)
{
	if (vfs_fwrite(&gm_WeatherWave, 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((char*) &gm_WeatherWave + 4), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((char*) &gm_WeatherWave + 8), 4, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((char*) &gm_WeatherWave + 12), 0x60, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((char*) &gm_WeatherWave + 108), 0x60, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((char*) &gm_WeatherWave + 204), 0x60, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((char*) &gm_WeatherWave + 300), 0x60, 1, saveStream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((void*) ((char*) &gm_WeatherWave + 396), 0x60, 1, saveStream) <= 0) {
		return 0;
	}
	return vfs_fwrite((void*) ((char*) &gm_WeatherWave + 492), 4, 1, saveStream) > 0;
}
