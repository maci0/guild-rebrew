

extern char* evt_CurrentScript;
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void __cdecl evt_LogScriptError(char* g, int h, const char* msg);

#if defined(REBREW_GOLD)
#define EMITTER_AMPLITUDE_OFFSET 0x40
#else
#define EMITTER_AMPLITUDE_OFFSET 0x48
#endif

/* ADDRESS: GOLDDE 0x0040ee20 */
/* ADDRESS: GOLD 0x0040f110 */
int __cdecl SetEmitterAmplitude(char** a, int* x, int* y, int* z, int* w, int* v)
{
	char* e;
	float fx;
	float fy;
	float fz;
	float fw;
	float fv;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SetEmitterAmplitude: invalid handle...");
		return 0;
	}
	fx = *x * 0.01f;
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	fv = *v * 0.01f;
	fw = *w * 0.01f;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET) = fx;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 4) = fy;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 8) = fz;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 12) = fw;
	*(float*) (e + EMITTER_AMPLITUDE_OFFSET + 0x70) = fv;
	return 0;
}
