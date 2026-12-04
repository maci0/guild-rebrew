#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl m_is_tracked(void* pointer);
void __cdecl evt_LogScriptError(char* script, unsigned int position, const char* message);
extern char * evt_CurrentScript;
/* ADDRESS: GOLD 0x0040f320 */
int __cdecl fcn_0040f320(char **handle, int *x, int *y, int *z)
{
    char *p = *handle;
    float fy, fz;
    if (!m_is_tracked(p)) {
        char *script = evt_CurrentScript;
        evt_LogScriptError(script, *(unsigned int *)(script + 0x118), "SetEmitterVelocity: invalid handle...");
        return 0;
    }
    fy = *y * flt_0_01;
    fz = *z * flt_0_01;
    *(float *)(p + 0x78) = *x * flt_0_01;
    *(float *)(p + 0x7c) = fy;
    *(float *)(p + 0x80) = fz;
    return 0;
}
