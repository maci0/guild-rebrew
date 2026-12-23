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

/* ADDRESS: GOLDTL 0x004104e0 */
/* ADDRESS: GOLDDETL 0x0040f2e0 */
int SetEmitterFlags(
	char** objectRef,
	int* scalePercent,
	unsigned char* textureMode,
	unsigned char* flag5,
	unsigned char* flag6,
	unsigned char* isTrigger,
	unsigned char* triggerOnce
)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterFlags: invalid handle..."
		);
		return 0;
	}
	*(float*) (emitter + 0xb4) = *scalePercent * 0.01f;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->textureMode = *textureMode;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->flag5 = *flag5;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->flag6 = *flag6;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->isTrigger = *isTrigger;
	((EMITTER_MODE_FLAGS*) (emitter + 0xd4))->triggerOnce = *triggerOnce;
	return 0;
}
