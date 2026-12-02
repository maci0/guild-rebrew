#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct { unsigned char r, g; unsigned char f0 : 1; unsigned char f1 : 7; unsigned char x; } D3_TRANSPARENCY;
void __cdecl d3_ChangeObjectTransparency(char*, char*, D3_TRANSPARENCY);
char __cdecl d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (__cdecl*)(char*, void*), void*);

/* Inferred: release the four inflated geometry banks. */
/* ADDRESS: GOLD 0x0043da00 */
void __cdecl d3_FreeObjectInflatedBanks(char* object)
{
    int offset;
    char* bank;
    unsigned char changed;
    D3_TRANSPARENCY transparency;
    if (object == 0 || *(int*)(object + 0x1ec) == 0) return;
    changed = 0;
    for (offset = 0; offset <= 0x4c8; offset += 0x198) {
        bank = *(char**)(object + 0x1ec) + offset;
        if (*(int*)(bank + 0xfc) > 0) {
            changed = 1;
            if (*(unsigned char*)(bank + 0x284) < 255 || (bank[0x286] & 1)) {
                *(unsigned int*)&transparency = 0;
                transparency.f0 = 0;
                transparency.r = 255;
                d3_ChangeObjectTransparency(object, bank + 0xf4, transparency);
            }
            *(int*)(*(char**)(object + 0x1ec) + offset + 0x100) = 0;
            *(int*)(*(char**)(object + 0x1ec) + offset + 0xfc) = 0;
            bank = *(char**)(object + 0x1ec) + offset;
            if (*(void**)(bank + 0xf4)) {
                m_FreeTracked(*(void**)(bank + 0xf4));
                *(int*)(*(char**)(object + 0x1ec) + offset + 0xf4) = 0;
            }
            bank = *(char**)(object + 0x1ec) + offset;
            if (*(void**)(bank + 0xf8)) {
                m_FreeTracked(*(void**)(bank + 0xf8));
                *(int*)(*(char**)(object + 0x1ec) + offset + 0xf8) = 0;
            }
        }
    }
    *(int*)(object + 0x1cc) = 0;
    if (changed)
        d3_VisitSceneObjectsUntilStopped(*(char**)0x5fb5b0, 0, 0x86, (char (__cdecl*)(char*, void*))0x452e30, object);
}
