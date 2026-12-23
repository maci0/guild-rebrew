/* SIZE 0x2 */
typedef struct {
	unsigned char textureMode : 5;
	unsigned char flag5 : 1;
	unsigned char flag6 : 1;
	unsigned char isTrigger : 1;
	unsigned char triggerOnce : 1;
} EMITTER_MODE_FLAGS;

extern char* evt_CurrentScript;
#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* Offset of the texture-mode bits in the emitter object. */
#if defined(REBREW_GOLD)
#define TEXTURE_MODE_BITS 0xcc
#else
#define TEXTURE_MODE_BITS 0xd4
#endif

/* ADDRESS: GOLD 0x0040f750 */
/* ADDRESS: GOLDTL 0x00410660 */
/* ADDRESS: GOLDDETL 0x0040f460 */
/* ADDRESS: GOLDDE 0x0040f750 */
int SetEmitterTextureMode(char** objectRef, unsigned char* textureMode)
{
	char* emitter;

	emitter = *objectRef;
	if (!m_is_tracked(emitter)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTextureMode: invalid handle..."
		);
		return 0;
	}
	((EMITTER_MODE_FLAGS*) (emitter + TEXTURE_MODE_BITS))->textureMode = *textureMode;
	return 0;
}
