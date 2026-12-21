#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
typedef struct EMITTER_CONFIG EMITTER_CONFIG;
void d3_SetEffectDirection(char*, int, int);

/* Inferred Gold factory; layout: configuration starts at 0x2c; callbacks are edition-specific. */
/* ADDRESS: GOLD 0x00457b20 */
/* ADDRESS: GOLDDE 0x00457b30 */
int d3_CreateConfiguredParticleEmitter(
	int owner,
	float* position,
	int count,
	int assetName,
	int textureFlags,
	float size,
	EMITTER_CONFIG* configuration
)
{
	char* system;
	volatile char* dst;
	int kind;
	int callback;
	volatile int result;
	volatile int len;
	system = 0;
	kind = *(int*) configuration;
	if (kind == 0) {
		system = ((
			char* (*)(unsigned int, char*, int, float, int, int)
		) 0x455820)(count, (char*) assetName, textureFlags, size, owner, 0x456340);
		result = (int) system;
		goto ready;
	}
	else if (kind == 1) {
		callback = 0x456b50;
		result = (int) (system = ((
							char* (*)(unsigned int, char*, int, float, int, int)
						) 0x455820)(count, (char*) assetName, textureFlags, size, owner, callback));
	}
	else if (kind == 2) {
		callback = 0x457450;
		result = (int) (system = ((
							char* (*)(unsigned int, char*, int, float, int, int)
						) 0x455820)(count, (char*) assetName, textureFlags, size, owner, callback));
	}
	else {
		goto finish;
	}
ready:
	if (system != 0) {
		d3_SetEffectPosition(system, position);
		len = 0xa4;
		dst = (volatile char*) ((char*) result + 0x2c);
		memcpy(dst, configuration, len);
		system = (char*) result;
		d3_SetEffectDirection(system, (int) (system + 0x6c), 0);
		if (system[0xcd] & 1) {
			*(int*) (system + 0x20) = 0;
			system[0xcd] |= 2;
		}
	}
finish:
	return (int) system;
}
