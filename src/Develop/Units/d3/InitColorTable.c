/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
#ifdef REBREW_GOLD
#define VA_FF000040 0x40
#define VA_FFE08080 0xe08080
#define VA_FFE0E0E0 0xe0e0e0
#define VA_FFFFFFFF 0xffffff
#else
#define VA_FF000040 0xff000040
#define VA_FFE08080 0xffe08080
#define VA_FFE0E0E0 0xffe0e0e0
#define VA_FFFFFFFF 0xffffffff
#endif

/* ADDRESS: GOLD 0x0045dad0 */
/* ADDRESS: GOLDTL 0x00459b80 */
/* ADDRESS: GOLDDETL 0x0044f340 */
/* ADDRESS: GOLDDE 0x0045dae0 */
void InitColorTable(void)
{
	d3_SceneLightingColors[0] = VA_FF000040;
	d3_SceneLightingColors[1] = VA_FFE08080;
	d3_SceneLightingColors[2] = VA_FFE0E0E0;
	d3_SceneLightingColors[3] = VA_FFFFFFFF;
	d3_SceneLightingColors[4] = VA_FFE0E0E0;
	d3_SceneLightingColors[5] = VA_FFE08080;
}
