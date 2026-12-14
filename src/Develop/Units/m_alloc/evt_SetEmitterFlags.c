#include "Develop/DieGildeAddOn/game/ch_motion.h"

/* SIZE 0x2 */
typedef struct {
	unsigned char kind : 5;
	unsigned char flag5 : 1;
	unsigned char flag6 : 1;
	unsigned char flag7 : 1;
	unsigned char flag8 : 1;
} EVT_EMITTER_FLAGS;

#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLD 0x0040f5d0 */
int evt_SetEmitterFlags(
	char** objectRef,
	int* scale,
	unsigned char* kind,
	unsigned char* flag5,
	unsigned char* flag6,
	unsigned char* flag7,
	unsigned char* flag8
)
{
	char* allocation;

	allocation = *objectRef;
	if (!m_is_tracked(allocation)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 0;
	}
	*(float*) (allocation + 0xac) = *scale * 0.01f;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->kind = *kind;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag5 = *flag5;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag6 = *flag6;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag7 = *flag7;
	((EVT_EMITTER_FLAGS*) (allocation + 0xcc))->flag8 = *flag8;
	return 0;
}
