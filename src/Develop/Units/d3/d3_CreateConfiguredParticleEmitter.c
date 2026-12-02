#include <string.h>
typedef struct EMITTER_CONFIG EMITTER_CONFIG;
void __cdecl d3_SetEffectPosition(char*, float*);
void __cdecl d3_SetEffectDirection(char*, int, int);

/* Inferred Gold factory; layout: configuration starts at 0x2c; callbacks are edition-specific. */
/* ADDRESS: GOLD 0x00457b20 */
int __cdecl d3_CreateConfiguredParticleEmitter(int owner, float* position, int count,
    int assetName, int textureFlags, float size, EMITTER_CONFIG* configuration)
{
    char* system;
    int callback;
    int kind;
    kind = *(int*)configuration;
    if (kind == 0) callback = 0x456340;
    else if (kind == 1) callback = 0x456b50;
    else if (kind == 2) callback = 0x457450;
    else return 0;
    system = ((char* (__cdecl*)(unsigned int, char*, int, float, int, int))0x455820)(
        count, (char*)assetName, textureFlags, size, owner, callback);
    if (system != 0) {
        d3_SetEffectPosition(system, position);
        memcpy(system + 0x2c, configuration, 0xa4);
        d3_SetEffectDirection(system, (int)(system + 0x6c), 0);
        if (system[0xcd] & 1) {
            *(int*)(system + 0x20) = 0;
            system[0xcd] |= 2;
        }
    }
    return (int)system;
}
