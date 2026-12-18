/* SIZE 0xc */
typedef struct {
	int a;
	int b;
	int c;
} Trip;
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
/* SIZE 0x60 */
typedef struct {
	int hdr[6];
	char data[0x48];
} Slot;

extern int d3_ActiveFogPaletteIndex;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern float d3_SceneFogStart;
extern float d3_SceneFogEnd;
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Pal_1041d20 d3_ActiveFogPalette[6];
extern char d3_CurrentLightingPreset[];

/* ADDRESS: GOLDTL 0x00445e40 */
void d3_SaveSceneLightingPreset(int idx)
{
	char* dst;
	int n;

	if (d3_ActiveFogPaletteIndex >= 0) {
		((Trip*) d3_ActiveFogPalette)[d3_ActiveFogPaletteIndex].a = d3_FogColor;
		((Trip*) d3_ActiveFogPalette)[d3_ActiveFogPaletteIndex].b = (*(int*) &d3_SceneFogStart);
		((Trip*) d3_ActiveFogPalette)[d3_ActiveFogPaletteIndex].c = (*(int*) &d3_SceneFogEnd);
	}
	n = 0x48;
	dst = (char*) ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[idx].pal;
	/*
	 * TODO: replace this inline-asm copy with proper C once a spelling is
	 * found; recorded C copy probes did not emit the prelude
	 * (archived docs/codegen-walls.md section 6b).
	 */
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dst);
		const char* copy_src_ = (const char*) (&d3_ActiveFogPalette);
		int copy_len_ = (int) (n);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
	 * the compiler saves the ebx, esi and edi it sees used. Asm because the
	 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
	 * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst                        ; edi = destination
		mov esi, offset d3_ActiveFogPalette ; esi = source
		mov ebx, n                          ; ebx = byte count
		lea ecx, [edi+edi*2]                ; ecx = 3 * destination
		and ecx, 3                          ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                        ; bytes left after the head
		jle short L1                        ; too short for the aligned path: do it all bytewise
		rep movsb                           ; copy one byte at a time
		mov ecx, ebx                        ; ecx = bytes after the head
		and ebx, 3                          ; ebx = tail bytes
		shr ecx, 2                          ; ecx = whole dwords
		rep movsd                           ; copy four bytes at a time
	L1:
		add ecx, ebx                        ; ecx = remaining bytes
		rep movsb                           ; copy one byte at a time
	}
	/* clang-format on */
#endif
}
