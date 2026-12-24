#ifdef REBREW_GOLD
/* clang-format off */
#include <stdlib.h>
#include <windows.h>
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

void d3sm_Rebuild(void*, int);

/* d3sm shadow map record, 0x34 bytes; fields before 0x20 are unrecovered. */
typedef struct D3SM {
	char pad00[0x20];
	int size;
	char* entries;
	char* height;
	char pad2c[4];
	int flag;
} D3SM;

/* ADDRESS: GOLD 0x0045eea0 */
/* ADDRESS: GOLDDE 0x0045eeb0 */
D3SM* d3sm_CreateMap(int src, int n, int flag)
{
	D3SM* sm;

	sm = 0;
	if (n != 0) {
		sm = m_alloc(sizeof(D3SM), "d3_sm:Create");
		sm->flag = flag;
		sm->size = abs(n);
		sm->height = m_alloc(sm->size * sm->size, "d3_sm:CreateHeight");
		if (n > 0) {
			sm->entries = m_alloc(sm->size * sm->size * 28, "d3_sm:CreateEntries");
		}
		else {
			sm->entries = 0;
		}
		if (sm->height != 0) {
			d3sm_Rebuild(sm, src);
		}
		if (n < 0) {
			OutputDebugStringA("d3sm_Create(shadow)\n");
		}
		else {
			OutputDebugStringA("d3sm_Create\n");
		}
	}
	return sm;
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3sm_map_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
/* clang-format on */

void d3sm_Rebuild(int* m, unsigned char* t);

/* ADDRESS: GOLDTL 0x0045b700 */
/* ADDRESS: GOLDDETL 0x004507c0 */
char* d3sm_CreateMap(int* floor, int n, int mode)
{
	char* map = 0;

	if (n != 0) {
		map = m_alloc(0x34, "d3_sm:Create");
		((D3SM_MAP_RECORD*) map)->f_30 = mode;
		((D3SM_MAP_RECORD*) map)->f_20 = abs(n);
		((D3SM_MAP_RECORD*) map)->f_28.vp = m_alloc(abs(n) * abs(n), "d3_sm:CreateHeight");
		if (n > 0) {
			((D3SM_MAP_RECORD*) map)->f_24.vp =
				m_alloc(((D3SM_MAP_RECORD*) map)->f_20 * ((D3SM_MAP_RECORD*) map)->f_20 * 0x1c, "d3_sm:CreateEntries");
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
#endif
