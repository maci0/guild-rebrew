#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_6b7e98[];
extern char g_676b38[];
extern float flt_0_01;
int __cdecl m_is_tracked(void*);
void __cdecl evt_LogScriptError(void*, int, char*);

#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc_checks.h"
extern char* evt_CurrentScript;
#define g_6b7e98 evt_CurrentScript
#define g_676b38 (*(char*) 0x5f2ab8)
#define flt_0_01 g_662910
#define m_is_tracked m_is_tracked
#define EMITTER_RANDOM_VELOCITY 0x84
#else
#define EMITTER_RANDOM_VELOCITY 0x8c
#endif

/* ADDRESS: GOLDTL 0x00410310 */
/* ADDRESS: GOLDDE 0x0040f110 */
int __cdecl SetEmitterRndVelocity(void** emitter, int* a2, int* a3, int* a4)
{
	char* p;
	float x;
	float y;
	float z;

	p = *emitter;
	if (!m_is_tracked(p)) {
		evt_LogScriptError(*(void**) &g_6b7e98,
			*(int*) ((char*) *(void**) &g_6b7e98 + 0x118),
			(char*) &g_676b38);
		return 0;
	}
	x = (float) *a3 * *(float*) &flt_0_01;
	y = (float) *a4 * *(float*) &flt_0_01;
	z = (float) *a2 * *(float*) &flt_0_01;
	*(float*) (p + EMITTER_RANDOM_VELOCITY) = z;
	*(float*) (p + EMITTER_RANDOM_VELOCITY + 4) = x;
	*(float*) (p + EMITTER_RANDOM_VELOCITY + 8) = y;
	return 0;
}
