#include "Develop/Units/d3/d3sm_map_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
extern char str_d3_sm_Create[13];
extern char str_d3_sm_CreateHeight[19];
extern char str_d3_sm_CreateEntries[20];

void d3sm_Rebuild(char*, int);

/* ADDRESS: GOLDTL 0x0045b700 */
/* ADDRESS: GOLDDE 0x004507c0 */
char* d3sm_CreateMap(int a1, int n, int a3)
{
	char* g = 0;

	if (n != 0) {
		g = m_alloc(0x34, str_d3_sm_Create);
		((D3SM_MAP_RECORD*) g)->f_30 = a3;
		((D3SM_MAP_RECORD*) g)->f_20 = abs(n);
		((D3SM_MAP_RECORD*) g)->f_28.vp = m_alloc(abs(n) * abs(n), str_d3_sm_CreateHeight);
		if (n > 0) {
			((D3SM_MAP_RECORD*) g)->f_24.vp =
				m_alloc(((D3SM_MAP_RECORD*) g)->f_20 * ((D3SM_MAP_RECORD*) g)->f_20 * 0x1c, str_d3_sm_CreateEntries);
		}
		else {
			((D3SM_MAP_RECORD*) g)->f_24.vp = 0;
		}
		if (((D3SM_MAP_RECORD*) g)->f_28.vp != 0) {
			d3sm_Rebuild(g, a1);
		}
	}
	return g;
}
