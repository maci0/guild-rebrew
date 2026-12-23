/* SIZE 0x2 */
typedef struct {
	unsigned char textureMode : 5;
	unsigned char flag5 : 1;
	unsigned char flag6 : 1;
	unsigned char isTrigger : 1;
	unsigned char triggerOnce : 1;
} EMITTER_MODE_FLAGS;

#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLDTL 0x00410710 */
/* ADDRESS: GOLDDETL 0x0040f510 */
int SetEmitterTriggerOnce(char** objectRef, unsigned char* triggerOnce)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTriggerOnce: invalid handle..."
		);
		return 0;
	}
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->triggerOnce = *triggerOnce;
	return 0;
}
