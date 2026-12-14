

#include "Develop/Units/m_alloc/m_alloc_checks.h"
extern char * evt_CurrentScript;
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLD 0x0040f2c0 */
int SetEmitterSize(char** objectRef, int* firstValue, int* secondValue, int* thirdValue)
{
	char* p;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(*(void**) &evt_CurrentScript, *(int*) ((char*) *(void**) &evt_CurrentScript + 0x118), "SetEmitterSize: invalid handle...");
		return 0;
	}
	*(float*) (p + 0x60) = *firstValue;
	*(float*) (p + 0x64) = *secondValue;
	*(float*) (p + 0x68) = *thirdValue;
	return 0;
}
