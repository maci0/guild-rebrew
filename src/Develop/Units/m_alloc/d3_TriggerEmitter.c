#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"

typedef struct {
	char pad[0xcc];
	unsigned char b0 : 5;
	unsigned char b5 : 1;
} S4105a0;
typedef struct {
	unsigned char kind : 5;
	unsigned char f5 : 1;
	unsigned char f6 : 1;
	unsigned char f7 : 1;
	unsigned char g0 : 1;
} Bits;

extern char str_SetEmitterInitFill_invalid[];
extern char str_TriggerEmitter_invalid_handle[];

/* ADDRESS: GOLD 0x0040f690 */
int evt_SetEmitterInitFill(S4105a0** object, char* flag)
{
	S4105a0* p;

	p = *object;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), str_SetEmitterInitFill_invalid);
		return 0;
	}
	p->b5 = *flag;
	return 0;
}

/* ADDRESS: GOLD 0x0040f800 */
int evt_SetEmitterTriggerOnce(char** a, unsigned char* v)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 0;
	}
	((Bits*) (e + 0xcc))->g0 = *v;
	return 0;
}

/* ADDRESS: GOLD 0x0040f8a0 */
int d3_TriggerEmitter(char** objectRef)
{
	char* p;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), str_TriggerEmitter_invalid_handle);
		return 0;
	}
	p[0xcd] |= 2;
	return 0;
}
