#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct { unsigned char r, g; unsigned char f0 : 1; unsigned char f1 : 7; unsigned char x; } D3_TRANSPARENCY;
char __cdecl d3_FreeObjectLightNodes(char*, void*);
void __cdecl d3_ChangeObjectTransparency(char*, char*, D3_TRANSPARENCY);
char __cdecl d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (__cdecl*)(char*, void*), void*);

/* Inferred: release the four inflated geometry banks. */
/* ADDRESS: GOLD 0x0043da00 */
void __cdecl d3_FreeObjectInflatedBanks(char* object)
{
    int i;
    char* bank;
    unsigned char changed;
    D3_TRANSPARENCY transparency;
    if (object == 0 || ((D3_OBJECT*)object)->zeichendaten == 0) return;
    changed = 0;
    for (i = 0; i <= 3; i++) {
        bank = (char*)((D3_OBJECT*)object)->zeichendaten + i * 0x198;
        if (*(int*)(bank + 0xfc) > 0) {
            changed = 1;
            if (*(unsigned char*)(bank + 0x284) < 255 || (bank[0x286] & 1)) {
                memset(&transparency, 0, sizeof(transparency));
                transparency.f0 = 0;
                transparency.r = 255;
                d3_ChangeObjectTransparency(object, bank + 0xf4, transparency);
            }
            (*(int*)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0x100)) = 0;
            (*(int*)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0xfc)) = 0;
            if (*(void**)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0xf4)) {
                m_FreeTracked(*(void**)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0xf4));
                (*(int*)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0xf4)) = 0;
            }
            if (*(void**)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0xf8)) {
                m_FreeTracked(*(void**)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0xf8));
                (*(int*)(i * 0x198 + (unsigned int)((D3_OBJECT*)object)->zeichendaten + 0xf8)) = 0;
            }
        }
    }
    ((D3_OBJECT*)object)->kontext = 0;
    if (changed)
        d3_VisitSceneObjectsUntilStopped((char*)d3_ActiveScene, 0, 0x86, d3_FreeObjectLightNodes, object);
}
