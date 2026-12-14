#include "Develop/DieGildeAddOn/game/ch_motion.h"

/* SIZE 0x2 */
typedef struct {
	unsigned char kind : 5;
	unsigned char flag5 : 1;
	unsigned char flag6 : 1;
	unsigned char flag7 : 1;
	unsigned char flag8 : 1;
} EMITTER_FLAGS;

#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLD 0x0040f5d0 */
int evt_SetEmitterFlags(
	char** a,
	int* s,
	unsigned char* k,
	unsigned char* b5,
	unsigned char* b6,
	unsigned char* b7,
	unsigned char* c0
)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 0;
	}
	*(float*) (e + 0xac) = *s * 0.01f;
	((EMITTER_FLAGS*) (e + 0xcc))->kind = *k;
	((EMITTER_FLAGS*) (e + 0xcc))->flag5 = *b5;
	((EMITTER_FLAGS*) (e + 0xcc))->flag6 = *b6;
	((EMITTER_FLAGS*) (e + 0xcc))->flag7 = *b7;
	((EMITTER_FLAGS*) (e + 0xcc))->flag8 = *c0;
	return 0;
}
