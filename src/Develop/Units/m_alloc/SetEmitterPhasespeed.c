#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

#if defined(REBREW_GOLD)
#define EMITTER_PHASESPEED_OFFSET 0x50
#else
#define EMITTER_PHASESPEED_OFFSET 0x58
#endif

/* ADDRESS: GOLDTL 0x004100c0 */
/* ADDRESS: GOLDDE 0x0040eec0 */
/* ADDRESS: GOLD 0x0040f1b0 */
int SetEmitterPhasespeed(char** a, int* x, int* y, int* z, int* w, int* v)
{
	char* e;
	float fx;
	float fy;
	float fz;
	float fw;
	float fv;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterPhasespeed: invalid handle..."
		);
		return 0;
	}
	fx = *x * 0.01f;
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	fv = *v * 0.01f;
	fw = *w * 0.01f;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET) = fx;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 4) = fy;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 8) = fz;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 12) = fw;
	*(float*) (e + EMITTER_PHASESPEED_OFFSET + 0x64) = fv;
	return 0;
}
