extern char* evt_CurrentScript;


#include "Develop/Units/m_alloc/m_alloc_checks.h"
int d3_FreeMeshObject(int);
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDTL 0x0040ffd0 */
/* ADDRESS: GOLDDE 0x0040edd0 */
int KillEmitter(int* allocation)
{
	if (m_is_tracked((void*) *allocation) != 0) {
		d3_FreeMeshObject(*allocation);
	} else {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "KillEmitter: invalid handle...");
	}
	return 0;
}
