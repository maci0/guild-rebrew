#include "Develop/Units/d3/d3_particle_system.h"
void d3_UpdateDirectedEmitter();
void d3_UpdateDriftEmitter();
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

#pragma optimize("y", off)

D3_PARTICLE_SYSTEM* d3_CreateParticleSystem(int, int, int, int, int, int);
void d3_SetEffectPosition(void*, int);
void d3_SetEffectDirection(void*, void*, int);

enum {
	D3_EMITTER_MODE_DIRECTED = 0,
	D3_EMITTER_MODE_DRIFT = 1,
	D3_EMITTER_MODE_STEPPED = 2
};

/* ADDRESS: GOLDTL 0x00454460 */
/* ADDRESS: GOLDDETL 0x00449d10 */
int d3_CreateParticleEmitter(
	int particleParameter,
	int effectPosition,
	int entryCount,
	int assetName,
	int* textureFlags,
	int particleSetting,
	int* emitterSettings
)
{
	D3_PARTICLE_SYSTEM* s;
	int v;

	s = 0;
	v = *emitterSettings;
	if (v == D3_EMITTER_MODE_DIRECTED) {
		s = d3_CreateParticleSystem(
			entryCount,
			assetName,
			(int) textureFlags,
			particleSetting,
			particleParameter,
			(int) d3_UpdateDirectedEmitter
		);
	}
	else if (v == D3_EMITTER_MODE_DRIFT) {
		s = d3_CreateParticleSystem(
			entryCount,
			assetName,
			(int) textureFlags,
			particleSetting,
			particleParameter,
			(int) d3_UpdateDriftEmitter
		);
	}
	else if (v == D3_EMITTER_MODE_STEPPED) {
		s = d3_CreateParticleSystem(
			entryCount,
			assetName,
			(int) textureFlags,
			particleSetting,
			particleParameter,
			(int) d3_StepParticleEmitter
		);
	}
	if (s != 0) {
		d3_SetEffectPosition(s, effectPosition);
		particleSetting = 0xa4;
		textureFlags = (int*) ((char*) s + 0x34);
		__asm {
			mov edi, textureFlags
			mov esi, emitterSettings
			mov ebx, particleSetting
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short copy_tail
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
copy_tail:
			add ecx, ebx
			rep movsb
		}
		d3_SetEffectDirection(s, (char*) s + 0x74, 0);
		if (s->f_d5 & 1) {
			s->f_20 = 0;
			s->f_d5 |= 2;
		}
	}
	return (int) s;
}
