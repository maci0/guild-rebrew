

extern char* evt_CurrentScript;
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDTL 0x00410400 */
/* ADDRESS: GOLDDE 0x0040f200 */
int SetEmitterTimeAndAlpha(char** a, int* x, int* y, int* z, int* w)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 0;
	}
	*(int*) (e + 0xc4) = *x;
	*(int*) (e + 0xc8) = *y;
	*(int*) (e + 0xcc) = *z;
	*(float*) (e + 0xc0) = *w;
	return 0;
}
