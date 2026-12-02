#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc_checks.h"
extern char* evt_CurrentScript;
#define g_6b7e98 evt_CurrentScript
#define g_676b0c (*(char*) 0x5f2a8c)
#define g_662a2c (*(float*) 0x5eb90c)
#define m_is_tracked m_is_tracked
#define EMITTER_ACCELERATION_OFFSET 0x90
#else
extern char g_6b7e98[];
extern char g_676b0c[];
extern char g_662a2c[];
int __cdecl m_is_tracked(void*);
#define EMITTER_ACCELERATION_OFFSET 0x98
#endif
void __cdecl evt_LogScriptError(void*, int, char*);


/* ADDRESS: GOLDTL 0x004102a0 */
/* ADDRESS: GOLDDE 0x0040f0a0 */
/* ADDRESS: GOLD 0x0040f390 */
int __cdecl SetEmitterAcceleration(void** emitter, int* x, int* y, int* z)
{
    char* p;
    float scaledY, scaledZ, scaledX;

    p = (char*) *emitter;
    if (!m_is_tracked(p)) {
        evt_LogScriptError(*(void**) &g_6b7e98,
            *(int*) ((char*) *(void**) &g_6b7e98 + 0x118),
            (char*) &g_676b0c);
        return 0;
    }
    scaledY = (float) *y * *(float*) &g_662a2c;
    scaledZ = (float) *z * *(float*) &g_662a2c;
    scaledX = (float) *x * *(float*) &g_662a2c;
    *(float*) (p + EMITTER_ACCELERATION_OFFSET) = scaledX;
    *(float*) (p + EMITTER_ACCELERATION_OFFSET + 4) = scaledY;
    *(float*) (p + EMITTER_ACCELERATION_OFFSET + 8) = scaledZ;
    return 0;
}
