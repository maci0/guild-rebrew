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
	/* clang-format off */
	__asm {
		mov edi, dst
		mov esi, offset d3_ActiveFogPalette
		mov ebx, n
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep movsb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep movsd
	L1:
		add ecx, ebx
		rep movsb
	}
	/* clang-format on */
}
