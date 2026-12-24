#include "Develop/Units/d3/d3_particle_system.h"
void d3_UpdateDirectedEmitter();
char d3_UpdateDriftEmitter();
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

/* Offset of the emitter settings in a particle system */
#ifdef REBREW_GOLD
#define EMITTER_SETTINGS 0x2c
#else
#define EMITTER_SETTINGS 0x34
#endif

/* ADDRESS: GOLDTL 0x00454460 */
/* ADDRESS: GOLDDETL 0x00449d10 */
/* ADDRESS: GOLD 0x00457b20 */
/* ADDRESS: GOLDDE 0x00457b30 */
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
		textureFlags = (int*) ((char*) s + EMITTER_SETTINGS);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (textureFlags);
			const char* copy_src_ = (const char*) (emitterSettings);
			int copy_len_ = (int) (particleSetting);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, textureFlags    ; edi = destination
			mov esi, emitterSettings ; esi = source
			mov ebx, particleSetting ; ebx = byte count
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short copy_tail      ; too short for the aligned path: do it all bytewise
			rep movsb                ; copy one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep movsd                ; copy four bytes at a time
copy_tail:
			add ecx, ebx             ; ecx = remaining bytes
			rep movsb                ; copy one byte at a time
		}
		/* clang-format on */
#endif
		d3_SetEffectDirection(s, (char*) s + EMITTER_SETTINGS + 0x40, 0);
		if (((char*) s)[EMITTER_SETTINGS + 0xa1] & 1) {
			s->f_20 = 0;
			((char*) s)[EMITTER_SETTINGS + 0xa1] |= 2;
		}
	}
	return (int) s;
}
