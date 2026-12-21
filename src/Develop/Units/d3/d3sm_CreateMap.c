/* clang-format off */
#include "Develop/Units/d3/d3sm_map_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
/* clang-format on */
extern char str_d3_sm_Create[13];
extern char str_d3_sm_CreateHeight[19];
extern char str_d3_sm_CreateEntries[20];

void d3sm_Rebuild(int* m, unsigned char* t);

/* ADDRESS: GOLDTL 0x0045b700 */
/* ADDRESS: GOLDDETL 0x004507c0 */
char* d3sm_CreateMap(int* floor, int n, int mode)
{
	char* map = 0;

	if (n != 0) {
		map = m_alloc(0x34, str_d3_sm_Create);
		((D3SM_MAP_RECORD*) map)->f_30 = mode;
		((D3SM_MAP_RECORD*) map)->f_20 = abs(n);
		((D3SM_MAP_RECORD*) map)->f_28.vp = m_alloc(abs(n) * abs(n), str_d3_sm_CreateHeight);
		if (n > 0) {
			((D3SM_MAP_RECORD*) map)->f_24.vp = m_alloc(
				((D3SM_MAP_RECORD*) map)->f_20 * ((D3SM_MAP_RECORD*) map)->f_20 * 0x1c,
				str_d3_sm_CreateEntries
			);
		}
		else {
			((D3SM_MAP_RECORD*) map)->f_24.vp = 0;
		}
		if (((D3SM_MAP_RECORD*) map)->f_28.vp != 0) {
			d3sm_Rebuild(map, floor);
		}
	}
	return map;
}
