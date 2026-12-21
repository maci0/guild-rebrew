#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* SetEmitterVelocity: sets a particle emitter's velocity in hundredths. */
/* ADDRESS: GOLD 0x0040f320 */
/* ADDRESS: GOLDDE 0x0040f320 */
int SetEmitterVelocity(char** handle, int* x, int* y, int* z)
{
	char* p;
	char* script;
	float fy, fz;

	p = *handle;
	if (!m_is_tracked(p)) {
		script = evt_CurrentScript;
		evt_LogScriptError(script, *(unsigned int*) (script + 0x118), "SetEmitterVelocity: invalid handle...");
		return 0;
	}
	fy = *y * flt_0_01;
	fz = *z * flt_0_01;
	*(float*) (p + 0x78) = *x * flt_0_01;
	*(float*) (p + 0x7c) = fy;
	*(float*) (p + 0x80) = fz;
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* SetEmitterVelocity: sets a particle emitter's velocity in hundredths. */
/* ADDRESS: GOLDTL 0x00410230 */
/* ADDRESS: GOLDDETL 0x0040f030 */
int SetEmitterVelocity(char** obj, int* x, int* y, int* z)
{
	char* o;
	float vx;
	float vy;
	float vz;

	o = *obj;
	if (!m_is_tracked(o)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(unsigned int*) (evt_CurrentScript + 0x118),
			"SetEmitterVelocity: invalid handle..."
		);
		return 0;
	}
	vy = *y * 0.01f;
	vz = *z * 0.01f;
	vx = *x * 0.01f;
	*(float*) (o + 0x80) = vx;
	*(float*) (o + 0x84) = vy;
	*(float*) (o + 0x88) = vz;
	return 0;
}
#endif
