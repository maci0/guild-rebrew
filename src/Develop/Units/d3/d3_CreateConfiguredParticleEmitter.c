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
	int kind;
	int callback;
	volatile int result;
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
		{
			char* dst;
			char* src;
			int n;
			n = 0xa4;
			src = (char*) configuration;
			dst = (char*) (((volatile char*) ((char*) result + 0x2c)));
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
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
