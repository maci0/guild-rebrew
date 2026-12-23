#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void d3_FreeMeshObject(int);
void evt_LogScriptError(int, int, int);

extern char* evt_CurrentScript;
/* ADDRESS: GOLD 0x0040edc0 */
/* ADDRESS: GOLDDE 0x0040edc0 */
int ecmd_KillParticle(int* p)
{
	int g;

	if (m_is_tracked((void*) *p) != 0) {
		d3_FreeMeshObject(*p);
		return 0;
	}
	g = *(int*) &evt_CurrentScript;
	/* GOLD string at 0x5f2908: "ecmd_KillParticle: invalid handle..."; no named data row yet. */
	evt_LogScriptError(g, *(int*) (g + 0x118), ((int) "ecmd_KillParticle: invalid handle..."));
	return 0;
}
#else
extern char* evt_CurrentScript;

#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
int d3_FreeMeshObject(int);
int evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDTL 0x0040fcd0 */
/* ADDRESS: GOLDDETL 0x0040ead0 */
int ecmd_KillParticle(int cmd)
{
	void* e;
	e = m_is_tracked(*(int*) cmd);
	if (e != 0) {
		d3_FreeMeshObject(*(int*) cmd);
	}
	else {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"ecmd_KillParticle: invalid handle..."
		);
	}
	return 0;
}
#endif
