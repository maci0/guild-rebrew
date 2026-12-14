extern char* evt_CurrentScript;
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDTL 0x00410400 */
/* ADDRESS: GOLDDE 0x0040f200 */
/* Emitter tail written below: time alpha at +0xc0, xyz at +0xc4. */
#pragma pack(push, 1)
typedef struct {
	char pad_0[0xc0];
	float time_alpha;
	int x;
	int y;
	int z;
} EMITTER_TIME_ALPHA;
#pragma pack(pop)

int SetEmitterTimeAndAlpha(char** a, int* x, int* y, int* z, int* w)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 0;
	}
	((EMITTER_TIME_ALPHA*) e)->x = *x;
	((EMITTER_TIME_ALPHA*) e)->y = *y;
	((EMITTER_TIME_ALPHA*) e)->z = *z;
	((EMITTER_TIME_ALPHA*) e)->time_alpha = *w;
	return 0;
}
