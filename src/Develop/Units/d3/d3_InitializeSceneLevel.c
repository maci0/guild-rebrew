#include <string.h>
#include "Develop/Units/d3/d3_universe_view_gold.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_MegaCam[8];
void __cdecl d3_SetNodePosition(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);

/* Inferred Gold level initialization; object and effect lists start at sentinels. */
/* ADDRESS: GOLD 0x004475f0 */
char __cdecl d3_InitializeSceneLevel(D3_UNIVERSE_VIEW_GOLD* level)
{
    char *camera, *slot;
    int i;
    if (!level || level->f_80.vp || level->f_a4) return 0;
    camera = fcn_0043c570(3, str_MegaCam);
    level->f_8c = 0;
    level->f_90 = 0;
    level->f_94 = -256.0f;
    d3_SetNodePosition(camera, (float*)(((char *) level) + 0x8c));
    level->f_9c = 0;
    level->f_98 = 0;
    level->f_a0 = 0;
    d3_SetObjectRotation(camera, (float*)(((char *) level) + 0x98));
    camera[0x210] |= 3;
    *(char**)(camera + 0x208) = (char *) level;
    *(void**)(camera + 0x1f0) = d3_SceneRootSentinel;
    *(void**)(camera + 0x1f4) = (void*)0xfc5100;
    level->f_88 = camera;
    level->f_84 = camera;
    level->f_80.p = camera;
    level->f_a4 = (void*)0xfb9280;
    level->f_a8 = (void*)0xfb95e0;
    level->f_3d8 = 0;
    level->f_3dc = *(char*)0x633450;
    level->f_bc = 200.0f;
    level->f_c0 = 200.0f;
    level->f_c4 = 200.0f;
    level->f_ac = 0;
    level->f_b8 = 0;
    level->f_b4 = 0;
    level->f_b0 = 0;
    level->f_c8 = 0;
    level->f_cc = 0;
    level->f_d0 = 0;
    level->f_d4 = 0;
    level->f_dc = 0;
    level->f_d8 = 0;
    for (i = 0; i < 6; ++i) memcpy(((char *) level) + 0xe0 + i * 12, ((char *) level) + 0xd4, 12);
    slot = ((char *) level) + 0x128;
    for (i = 0; i < 7; ++i, slot += 0x60) {
        memcpy(slot, ((char *) level) + 0xbc, 12);
        memcpy(slot + 12, ((char *) level) + 0xc8, 12);
        memcpy(slot + 24, ((char *) level) + 0xe0, 0x48);
    }
    level->f_3cc = 4;
    level->f_3d0 = 15;
    return 1;
}
