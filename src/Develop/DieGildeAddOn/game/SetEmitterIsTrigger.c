extern char str_SetEmitterIsTrigger_invalid_handle[];
extern char* evt_CurrentScript;
#ifdef REBREW_GOLD
#define EMITTER_FLAGS_OFFSET 0xcc
#else
#define EMITTER_FLAGS_OFFSET 0xd4
#endif
typedef struct {
	unsigned char pad_000[EMITTER_FLAGS_OFFSET];
	unsigned char rest : 7;
	unsigned char f7 : 1;
} H_4106b0;

#include "Develop/Units/m_alloc/m_alloc_checks.h"
int evt_LogScriptError(void*, int, int);

/* ADDRESS: GOLDTL 0x004106b0 */
/* ADDRESS: GOLDDETL 0x0040f4b0 */
/* ADDRESS: GOLD 0x0040f7a0 */
/* ADDRESS: GOLDDE 0x0040f7a0 */
int SetEmitterIsTrigger(int* o, unsigned char* p)
{
	H_4106b0* h;
	int* g;

	h = (H_4106b0*) o[0];
	if (m_is_tracked(h) == 0) {
		g = (int*) evt_CurrentScript;
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), (int) &str_SetEmitterIsTrigger_invalid_handle);
		return 0;
	}
	h->f7 = p[0];
	return 0;
}
