/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
extern unsigned char g_633450;
extern int dd_ComResult;
/* clang-format on */
void d3_EvictOrCacheSurface(void*);

/* ADDRESS: GOLD 0x0045fb40 */
/* ADDRESS: GOLDDE 0x0045fb50 */
void d3_ReleaseSceneResourceData(char* s)
{
	int* p;
	if (g_633450 && *s == 0x2a && *(int*) (s + 0x60) && *(int*) (s + 0x64)) {
		d3_EvictOrCacheSurface(s);
		*(int*) (s + 0x64) = 0;
		*(int*) (s + 0x60) = 0;
	}
	else {
		p = *(int**) (s + 0x64);
		if (p) {
			dd_ComResult = (*(int(__stdcall**)(int*))(*p + 8))(p);
			*(int*) (s + 0x64) = 0;
		}
		p = *(int**) (s + 0x60);
		if (p) {
			dd_ComResult = (*(int(__stdcall**)(int*))(*p + 8))(p);
			*(int*) (s + 0x60) = 0;
		}
	}
	p = *(int**) (s + 0x44);
	if (p) {
		m_FreeTracked(p);
		*(int*) (s + 0x44) = 0;
	}
}
