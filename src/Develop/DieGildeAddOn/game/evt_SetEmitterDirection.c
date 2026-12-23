extern char* evt_CurrentScript;

#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLD 0x0040f250 */
/* ADDRESS: GOLDDE 0x0040f250 */
int evt_SetEmitterDirection(char** a, int* x, int* y, int* z)
{
	char* e;
	float fx;
	float fy;
	float fz;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterDirection: invalid handle..."
		);
		return 0;
	}
	fx = *x * 0.01f;
	fy = *y * 0.01f;
	fz = *z * 0.01f;
	*(float*) (e + 0x6c) = fx;
	*(float*) (e + 0x70) = fy;
	*(float*) (e + 0x74) = fz;
	return 0;
}
