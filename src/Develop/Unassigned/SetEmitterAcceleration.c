#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc_checks.h"
extern char* evt_CurrentScript;
#define str_SetEmitterAcceleration_invalid_handle (*(char*) 0x5f2a8c)
#define flt_0_001 (*(float*) 0x5eb90c)
#define m_is_tracked m_is_tracked
#define EMITTER_ACCELERATION_OFFSET 0x90
#else
extern char evt_CurrentScript[];
extern char str_SetEmitterAcceleration_invalid_handle[];
extern float flt_0_001;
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

    p = *emitter;
    if (!m_is_tracked(p)) {
        evt_LogScriptError(*(void**) &evt_CurrentScript,
            *(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
            (char*) &str_SetEmitterAcceleration_invalid_handle);
        return 0;
    }
    scaledY = (float) *y * *(float*) &flt_0_001;
    scaledZ = (float) *z * *(float*) &flt_0_001;
    scaledX = (float) *x * *(float*) &flt_0_001;
    *(float*) (p + EMITTER_ACCELERATION_OFFSET) = scaledX;
    *(float*) (p + EMITTER_ACCELERATION_OFFSET + 4) = scaledY;
    *(float*) (p + EMITTER_ACCELERATION_OFFSET + 8) = scaledZ;
    return 0;
}
