extern char* evt_CurrentScript;
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* Emitter tail: time alpha at +0xc0, xyz at +0xc4. */
#pragma pack(push, 1)
typedef struct {
	char pad_0[0xc0];
	float time_alpha;
	int positionX;
	int positionY;
	int positionZ;
} EMITTER_TIME_ALPHA;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x00410400 */
/* ADDRESS: GOLDDETL 0x0040f200 */
int SetEmitterTimeAndAlpha(char** objectRef, int* positionX, int* positionY, int* positionZ, int* timeAlpha)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTimeAndAlpha: invalid handle..."
		);
		return 0;
	}
	((EMITTER_TIME_ALPHA*) emitter)->positionX = *positionX;
	((EMITTER_TIME_ALPHA*) emitter)->positionY = *positionY;
	((EMITTER_TIME_ALPHA*) emitter)->positionZ = *positionZ;
	((EMITTER_TIME_ALPHA*) emitter)->time_alpha = *timeAlpha;
	return 0;
}
