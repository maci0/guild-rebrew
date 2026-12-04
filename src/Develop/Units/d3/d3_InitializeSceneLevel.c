#include <string.h>
extern char d3_SceneRootSentinel[];
char* __cdecl fcn_0043c570(int, char*);
void __cdecl d3_SetNodePosition(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);

/* Inferred Gold level initialization; object and effect lists start at sentinels. */
/* ADDRESS: GOLD 0x004475f0 */
char __cdecl d3_InitializeSceneLevel(char* level)
{
    char *camera, *slot;
    int i;
    if (!level || *(void**)(level + 0x80) || *(void**)(level + 0xa4)) return 0;
    camera = fcn_0043c570(3, (char*)0x5fbd8c);
    *(int*)(level + 0x8c) = 0;
    *(int*)(level + 0x90) = 0;
    *(float*)(level + 0x94) = -256.0f;
    d3_SetNodePosition(camera, (float*)(level + 0x8c));
    *(int*)(level + 0x9c) = 0;
    *(int*)(level + 0x98) = 0;
    *(int*)(level + 0xa0) = 0;
    d3_SetObjectRotation(camera, (float*)(level + 0x98));
    camera[0x210] |= 3;
    *(char**)(camera + 0x208) = level;
    *(void**)(camera + 0x1f0) = (void*) d3_SceneRootSentinel;
    *(void**)(camera + 0x1f4) = (void*)0xfc5100;
    *(char**)(level + 0x88) = camera;
    *(char**)(level + 0x84) = camera;
    *(char**)(level + 0x80) = camera;
    *(void**)(level + 0xa4) = (void*)0xfb9280;
    *(void**)(level + 0xa8) = (void*)0xfb95e0;
    *(int*)(level + 0x3d8) = 0;
    level[0x3dc] = *(char*)0x633450;
    *(float*)(level + 0xbc) = 200.0f;
    *(float*)(level + 0xc0) = 200.0f;
    *(float*)(level + 0xc4) = 200.0f;
    *(int*)(level + 0xac) = 0;
    *(int*)(level + 0xb8) = 0;
    *(int*)(level + 0xb4) = 0;
    *(int*)(level + 0xb0) = 0;
    *(int*)(level + 0xc8) = 0;
    *(int*)(level + 0xcc) = 0;
    *(int*)(level + 0xd0) = 0;
    *(int*)(level + 0xd4) = 0;
    *(int*)(level + 0xdc) = 0;
    *(int*)(level + 0xd8) = 0;
    for (i = 0; i < 6; ++i) memcpy(level + 0xe0 + i * 12, level + 0xd4, 12);
    slot = level + 0x128;
    for (i = 0; i < 7; ++i, slot += 0x60) {
        memcpy(slot, level + 0xbc, 12);
        memcpy(slot + 12, level + 0xc8, 12);
        memcpy(slot + 24, level + 0xe0, 0x48);
    }
    *(int*)(level + 0x3cc) = 4;
    *(int*)(level + 0x3d0) = 15;
    return 1;
}
