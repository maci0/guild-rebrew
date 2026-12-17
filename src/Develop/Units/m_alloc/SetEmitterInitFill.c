/* SIZE 0xd5 */
typedef struct {
	char pad[0xd4];
	unsigned char b0 : 5;
	unsigned char initFill : 1;
} EMITTER_INIT_FILL;

#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLDTL 0x004105a0 */
/* ADDRESS: GOLDDETL 0x0040f3a0 */
int SetEmitterInitFill(EMITTER_INIT_FILL** emitterHandle, char* fillValue)
{
	EMITTER_INIT_FILL* emitter;

	emitter = *emitterHandle;
	if (m_is_tracked(emitter) == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetEmitterInitFill: invalid handle..."
		);
		return 0;
	}
	emitter->initFill = *fillValue;
	return 0;
}
