extern char evt_CurrentScript[];

#include "../command_internal.h"
#include "../../../Units/Error/error.h"

#include "Develop/Units/m_alloc/m_alloc_checks.h"
int d3_FreeMeshObject(int);
int evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDE 0x0040ead0 */
int ecmd_KillParticle(int cmd)
{
	void* e;
	e = m_is_tracked(*(int*) cmd);
	if (e != 0) {
		d3_FreeMeshObject(*(int*) cmd);
	} else {
		evt_LogScriptError(*(void**) &evt_CurrentScript, *(int*) ((char*) *(void**) &evt_CurrentScript + 0x118), "ecmd_KillParticle: invalid handle...");
	}
	return 0;
}
