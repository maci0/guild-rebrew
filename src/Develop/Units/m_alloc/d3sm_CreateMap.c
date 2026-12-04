

#include <stdlib.h>

#include "Develop/Units/d3/d3sm_map_record.h"
extern char str_d3_sm_Create[];
extern char str_d3_sm_CreateHeight[];
extern char str_d3_sm_CreateEntries[];

void* __cdecl m_alloc(int, void*);
void __cdecl d3sm_Rebuild(char*, int);

/* ADDRESS: GOLDDE 0x004507c0 */
char* __cdecl d3sm_CreateMap(int a1, int n, int a3)
{
	char* g = 0;

	if (n != 0) {
		g = m_alloc(0x34, str_d3_sm_Create);
		((D3SM_MAP_RECORD*) g)->f_30 = a3;
		((D3SM_MAP_RECORD*) g)->f_20 = abs(n);
		((D3SM_MAP_RECORD*) g)->f_28.vp = m_alloc(abs(n) * abs(n), str_d3_sm_CreateHeight);
		if (n > 0) {
			((D3SM_MAP_RECORD*) g)->f_24.vp = m_alloc(((D3SM_MAP_RECORD*) g)->f_20 * ((D3SM_MAP_RECORD*) g)->f_20 * 0x1c, str_d3_sm_CreateEntries);
		} else {
			((D3SM_MAP_RECORD*) g)->f_24.vp = 0;
		}
		if (((D3SM_MAP_RECORD*) g)->f_28.vp != 0) {
			d3sm_Rebuild(g, a1);
		}
	}
	return g;
}
