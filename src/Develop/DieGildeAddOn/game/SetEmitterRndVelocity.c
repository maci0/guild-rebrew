/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int m_is_tracked(void*);
void evt_LogScriptError(void*, int, char*);

extern char* evt_CurrentScript;
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc_checks.h"
/* clang-format on */
#define m_is_tracked m_is_tracked
#define EMITTER_RANDOM_VELOCITY 0x84
#else
#define EMITTER_RANDOM_VELOCITY 0x8c
#endif

/* ADDRESS: GOLDTL 0x00410310 */
/* ADDRESS: GOLDDETL 0x0040f110 */
/* ADDRESS: GOLDDE 0x0040f400 */
int SetEmitterRndVelocity(void** emitter, int* a2, int* a3, int* a4)
{
	char* p;
	float x;
	float y;
	float z;

	p = *emitter;
	if (!m_is_tracked(p)) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetEmitterRndVelocity: invalid handle..."
		);
		return 0;
	}
	x = (float) *a3 * 0.01f;
	y = (float) *a4 * 0.01f;
	z = (float) *a2 * 0.01f;
	*(float*) (p + EMITTER_RANDOM_VELOCITY) = z;
	*(float*) (p + EMITTER_RANDOM_VELOCITY + 4) = x;
	*(float*) (p + EMITTER_RANDOM_VELOCITY + 8) = y;
	return 0;
}
