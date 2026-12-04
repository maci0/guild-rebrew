

#include <stdlib.h>

#include "Develop/Units/d3/d3sm_map_record.h"
extern char g_67bd1c[];
extern char g_67bd08[];
extern char g_67bcf4[];

void* __cdecl m_alloc(int, void*);
void __cdecl d3sm_Rebuild(char*, int);

/* ADDRESS: GOLDDE 0x004507c0 */
char* __cdecl d3sm_CreateMap(int a1, int n, int a3)
{
	char* g = 0;

	if (n != 0) {
		g = m_alloc(0x34, g_67bd1c);
		((D3SM_MAP_RECORD*) g)->f_30 = a3;
		((D3SM_MAP_RECORD*) g)->f_20 = abs(n);
		((D3SM_MAP_RECORD*) g)->f_28.vp = m_alloc(abs(n) * abs(n), g_67bd08);
		if (n > 0) {
			((D3SM_MAP_RECORD*) g)->f_24.vp = m_alloc(((D3SM_MAP_RECORD*) g)->f_20 * ((D3SM_MAP_RECORD*) g)->f_20 * 0x1c, g_67bcf4);
		} else {
			((D3SM_MAP_RECORD*) g)->f_24.vp = 0;
		}
		if (((D3SM_MAP_RECORD*) g)->f_28.vp != 0) {
			d3sm_Rebuild(g, a1);
		}
	}
	return g;
}
