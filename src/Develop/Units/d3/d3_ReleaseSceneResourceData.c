#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl d3_EvictOrCacheSurface(void*);

/* ADDRESS: GOLD 0x0045fb40 */
void __cdecl d3_ReleaseSceneResourceData(char* s)
{
    int* p;
    if (*(unsigned char*) 0x633450 && *s == 0x2a && *(int*) (s + 0x60) && *(int*) (s + 0x64)) {
        d3_EvictOrCacheSurface(s);
        *(int*) (s + 0x64) = 0;
        *(int*) (s + 0x60) = 0;
    } else {
        p = *(int**) (s + 0x64);
        if (p) {
            *(int*) 0x146356c = (*(int (__stdcall**) (int*)) (*p + 8))(p);
            *(int*) (s + 0x64) = 0;
        }
        p = *(int**) (s + 0x60);
        if (p) {
            *(int*) 0x146356c = (*(int (__stdcall**) (int*)) (*p + 8))(p);
            *(int*) (s + 0x60) = 0;
        }
    }
    p = *(int**) (s + 0x44);
    if (p) {
        m_FreeTracked(p);
        *(int*) (s + 0x44) = 0;
    }
}
