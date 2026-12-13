#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
typedef struct EMITTER_CONFIG EMITTER_CONFIG;
void d3_SetEffectDirection(char*, int, int);

/* Inferred Gold factory; layout: configuration starts at 0x2c; callbacks are edition-specific. */
/* ADDRESS: GOLD 0x00457b20 */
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
	int kind;
	struct EMITTER_CONFIG {
		char data[164];
	};
	owner = 0;
	kind = *(int*) configuration;
	if (kind == 0) {
		owner = (int) ((char* (*) (unsigned int, char*, int, float, int, int
		) ) 0x455820)(count, (char*) assetName, textureFlags, size, owner, 0x456340);
	}
	else if (kind == 1) {
		owner = (int) ((char* (*) (unsigned int, char*, int, float, int, int
		) ) 0x455820)(count, (char*) assetName, textureFlags, size, owner, 0x456b50);
	}
	else if (kind == 2) {
		owner = (int) ((char* (*) (unsigned int, char*, int, float, int, int
		) ) 0x455820)(count, (char*) assetName, textureFlags, size, owner, 0x457450);
	}
	if (owner != 0) {
		d3_SetEffectPosition((char*) owner, position);
		*(volatile int*) &size = 0xa4;
		textureFlags = (int) ((char*) owner + 0x2c);
		*(struct EMITTER_CONFIG*) (char*) *(volatile int*) &textureFlags =
			*(struct EMITTER_CONFIG*) *(EMITTER_CONFIG* volatile*) &configuration;
		owner = *(volatile int*) &owner;
		d3_SetEffectDirection((char*) owner, (int) ((char*) owner + 0x6c), 0);
		if (((char*) owner)[0xcd] & 1) {
			*(int*) ((char*) owner + 0x20) = 0;
			((char*) owner)[0xcd] |= 2;
		}
	}
	return owner;
}
