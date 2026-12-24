/* clang-format off */
#include "Develop/Units/d3/d3sm_map_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdlib.h>
#ifdef REBREW_GOLD
#include <windows.h>
#endif
/* clang-format on */

void d3sm_Rebuild(int* map, unsigned char* floor);

/* Creates the shadow map of a floor; a negative size leaves out the entries. */
/* ADDRESS: GOLD 0x0045eea0 */
/* ADDRESS: GOLDTL 0x0045b700 */
/* ADDRESS: GOLDDETL 0x004507c0 */
/* ADDRESS: GOLDDE 0x0045eeb0 */
char* d3sm_CreateMap(int* floor, int n, int mode)
{
	D3SM_MAP_RECORD* map;

	map = 0;
	if (n != 0) {
		map = m_alloc(0x34, "d3_sm:Create");
		map->f_30 = mode;
		map->f_20 = abs(n);
		map->f_28.vp = m_alloc(map->f_20 * map->f_20, "d3_sm:CreateHeight");
		if (n > 0) {
			map->f_24.vp = m_alloc(map->f_20 * map->f_20 * 0x1c, "d3_sm:CreateEntries");
		}
		else {
			map->f_24.vp = 0;
		}
		if (map->f_28.vp != 0) {
			d3sm_Rebuild((int*) map, (unsigned char*) floor);
		}
#ifdef REBREW_GOLD
		if (n < 0) {
			OutputDebugStringA("d3sm_Create(shadow)\n");
		}
		else {
			OutputDebugStringA("d3sm_Create\n");
		}
#endif
	}
	return (char*) map;
}
