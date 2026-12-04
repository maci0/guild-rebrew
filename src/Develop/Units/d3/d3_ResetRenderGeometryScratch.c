/* Inferred from the scratch-buffer pointers, counters and UV triplets. */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLD 0x00455620 */
void __cdecl d3_ResetRenderGeometryScratch(void)
{
    *(void**) &d3_SceneRenderListHead = (void*)0xfb9280;
    *(int*)0xfb9594 = 0;
    *(int*)0xfb98f8 = 0;
    *(void**)0xfb9598 = (void*)0xfb95e0;
    *(float*)0xfb95a0 = 0.0f;
    *(float*)0xfb95a4 = 0.0f;
    *(float*)0xfb95a8 = 1.0f;
    *(float*)0xfb95ac = 1.0f;
    *(float*)0xfb95b0 = 0.0f;
    *(float*)0xfb95b4 = 1.0f;
    *(float*)0xfb95c0 = 0.0f;
    *(float*)0xfb95c4 = 0.0f;
    *(float*)0xfb95c8 = 1.0f;
    *(float*)0xfb95cc = 0.0f;
    *(float*)0xfb95d0 = 1.0f;
    *(float*)0xfb95d4 = 1.0f;
}
