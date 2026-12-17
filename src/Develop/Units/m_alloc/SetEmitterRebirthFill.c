/* SIZE 0xd5 */
typedef struct {
	char pad[0xd4];
	unsigned char b0 : 6;
	unsigned char rebirthFill : 1;
} EMITTER_REBIRTH_FILL;

#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLDTL 0x00410600 */
/* ADDRESS: GOLDDETL 0x0040f400 */
int SetEmitterRebirthFill(EMITTER_REBIRTH_FILL** emitter, char* value)
{
	EMITTER_REBIRTH_FILL* p;

	p = *emitter;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(unsigned int*) (evt_CurrentScript + 0x118),
			"SetEmitterRebirthFill: invalid handle..."
		);
		return 0;
	}
	p->rebirthFill = *value;
	return 0;
}
