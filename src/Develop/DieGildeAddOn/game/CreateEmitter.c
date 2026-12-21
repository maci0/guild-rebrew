typedef struct EMITTER_CONFIG EMITTER_CONFIG;

/* 0xa4 bytes at g_14cfb60. */
/* SIZE 0xa4 */
struct EMITTER_CONFIG {
	int head;
	char pad4[0x30];
	float f10;
	float f50;
	float f30;
	float v60;
	float v64;
	float v68;
	char pad4c[0x34];
	float one;
	char pad84[8];
	float f255;
	int n14;
	int na0;
	int nb4;
	unsigned char b9c;
	unsigned char b9d;
	unsigned char b9e;
	unsigned char b9f;
	unsigned char flags;
	unsigned char pada1[3];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

extern EMITTER_CONFIG evt_DefaultEmitterConfig;

void d3_CreateParticleEmitter(int a, float* b, int c, int d, int tag, float e, EMITTER_CONFIG* buf);

/* The 24-byte fill is the hand-written alignment prelude (lea ecx,[edi+edi*2]
 * / and 3 / sub ebx,ecx / jle / rep stosb / rep stosd / rep stosb). A plain
 * memset emits only two reps. Same block as m_init. */
union word4 {
	int* p;
	unsigned char b[4];
	int bits;
};

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x0040ef90 */
/* ADDRESS: GOLDTL 0x0040fea0 */
/* ADDRESS: GOLDDETL 0x0040eca0 */
/* ADDRESS: GOLDDE 0x0040ef90 */
void CreateEmitter(
	union word4 u,
	int* emitterKind,
	int* count,
	int* scale,
	int* parentNode,
	unsigned char* tagLow,
	unsigned char* tagFlag
)
{
	int len;

	len = 0xa4;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&evt_DefaultEmitterConfig);
		int fill_len_ = (int) (len);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset evt_DefaultEmitterConfig ; edi = destination
		mov ebx, len                             ; ebx = byte count
		xor eax, eax                             ; fill value 0
		lea ecx, [edi+edi*2]                     ; ecx = 3 * destination
		and ecx, 3                               ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                             ; bytes left after the head
		jle short fea0_aligned                   ; too short for the aligned path: do it all bytewise
		rep stosb                                ; fill one byte at a time
		mov ecx, ebx                             ; ecx = bytes after the head
		and ebx, 3                               ; ebx = tail bytes
		shr ecx, 2                               ; ecx = whole dwords
		rep stosd                                ; fill four bytes at a time
	fea0_aligned:
		add ecx, ebx                             ; ecx = remaining bytes
		rep stosb                                ; fill one byte at a time
	}
	/* clang-format on */
#endif
	evt_DefaultEmitterConfig.head = *u.p;
	evt_DefaultEmitterConfig.f10 = 10.0f;
	evt_DefaultEmitterConfig.f50 = 50.0f;
	evt_DefaultEmitterConfig.f30 = 30.0f;
	evt_DefaultEmitterConfig.v60 = d3_BasisUpX;
	evt_DefaultEmitterConfig.v64 = d3_BasisUpY;
	evt_DefaultEmitterConfig.v68 = d3_BasisUpZ;
	evt_DefaultEmitterConfig.one = 1.0f;
	evt_DefaultEmitterConfig.f255 = 255.0f;
	evt_DefaultEmitterConfig.n14 = 0x14;
	evt_DefaultEmitterConfig.na0 = 0xa0;
	evt_DefaultEmitterConfig.nb4 = 0xb4;
	evt_DefaultEmitterConfig.b9e = 0xff;
	evt_DefaultEmitterConfig.b9d = 0xff;
	evt_DefaultEmitterConfig.b9c = 0xff;
	evt_DefaultEmitterConfig.b9f = 0;
	evt_DefaultEmitterConfig.flags |= 0x20;
	/* Blend bit 0 of byte 2 with *tagFlag, then set bit 1. The xor form keeps
	 * the old byte in al so it cannot rise above the 0xff stores. */
	u.b[2] = (((u.b[2] ^ *tagFlag) & 1) ^ u.b[2]);
	u.b[2] = (u.b[2] | 2);
	u.b[0] = *tagLow;
	d3_CreateParticleEmitter(*emitterKind, d3_ZeroVec4, *count, *parentNode, u.bits, *scale, &evt_DefaultEmitterConfig);
}
#pragma optimize("", on)
