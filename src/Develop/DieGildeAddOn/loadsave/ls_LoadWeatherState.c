extern int gm_WeatherWave;
extern int g_7763a4;
extern int g_7763a8;
extern float g_7763ac[];
extern float g_77640c[];
extern float g_77646c[];
extern float g_7764cc[];
extern float g_77652c[];
extern float g_77658c;

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x005dc210 */
/* ADDRESS: GOLDTL 0x005e8d00 */
/* ADDRESS: GOLDDETL 0x005c9fb0 */
/* ADDRESS: GOLDDE 0x005dc0c0 */
int ls_LoadWeatherState(void* stream)
{
	if (ls_ReadVfsDataChecked(&gm_WeatherWave, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&g_7763a4, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&g_7763a8, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(g_7763ac, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(g_77640c, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(g_77646c, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(g_7764cc, 0x60, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(g_77652c, 0x60, 1, stream) == 0) {
		return 0;
	}
	return ls_ReadVfsDataChecked(&g_77658c, 4, 1, stream) != 0;
}
