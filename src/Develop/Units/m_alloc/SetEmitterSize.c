

#include "Develop/Units/m_alloc/m_alloc_checks.h"
extern char * evt_CurrentScript;
void __cdecl evt_LogScriptError(void*, int, char*);

int __cdecl SetEmitterSize(char** objectRef, int* firstValue, int* secondValue, int* thirdValue)
{
	char* p;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(*(void**) &evt_CurrentScript, *(int*) ((char*) *(void**) &evt_CurrentScript + 0x118), (char*) 0x5f2a40);
		return 0;
	}
	*(float*) (p + 0x60) = (float) *firstValue;
	*(float*) (p + 0x64) = (float) *secondValue;
	*(float*) (p + 0x68) = (float) *thirdValue;
	return 0;
}
