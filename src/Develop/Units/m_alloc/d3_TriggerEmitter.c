#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

typedef struct {
	char pad[0xcc];
	unsigned char fillKind : 5;
	unsigned char initFill : 1;
} EMITTER_INIT_FILL;
typedef struct {
	unsigned char textureMode : 5;
	unsigned char flag5 : 1;
	unsigned char flag6 : 1;
	unsigned char isTrigger : 1;
	unsigned char triggerOnce : 1;
} EMITTER_MODE_FLAGS;

extern char str_SetEmitterInitFill_invalid[];
extern char str_TriggerEmitter_invalid_handle[];

/* ADDRESS: GOLD 0x0040f690 */
/* ADDRESS: GOLDDE 0x0040f690 */
int evt_SetEmitterInitFill(EMITTER_INIT_FILL** emitterRef, char* initFillValue)
{
	EMITTER_INIT_FILL* emitter;

	emitter = *emitterRef;
	if (m_is_tracked(emitter) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), str_SetEmitterInitFill_invalid);
		return 0;
	}
	emitter->initFill = *initFillValue;
	return 0;
}

/* ADDRESS: GOLD 0x0040f800 */
/* ADDRESS: GOLDDE 0x0040f800 */
int evt_SetEmitterTriggerOnce(char** emitterRef, unsigned char* triggerOnce)
{
	char* emitter;

	emitter = *emitterRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTriggerOnce: invalid handle..."
		);
		return 0;
	}
	((EMITTER_MODE_FLAGS*) (emitter + 0xcc))->triggerOnce = *triggerOnce;
	return 0;
}

/* ADDRESS: GOLD 0x0040f8a0 */
/* ADDRESS: GOLDDE 0x0040f8a0 */
int d3_TriggerEmitter(char** emitterRef)
{
	char* emitter;

	emitter = *emitterRef;
	if (m_is_tracked(emitter) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), str_TriggerEmitter_invalid_handle);
		return 0;
	}
	emitter[0xcd] |= 2;
	return 0;
}
