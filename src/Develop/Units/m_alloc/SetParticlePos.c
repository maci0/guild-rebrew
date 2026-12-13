#include "Develop/Units/m_alloc/m_alloc.h"
extern char* evt_CurrentScript;
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLD 0x0040f8f0 */
/* ADDRESS: GOLDTL 0x00410800 */
/* ADDRESS: GOLDDE 0x0040f600 */
int SetParticlePos(char** a, int* x, int* y, int* z)
{
	float v[4];
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 0;
	}
	v[0] = *x;
	v[1] = *y;
	v[2] = *z;
	d3_SetEffectPosition(e, v);
	return 0;
}
