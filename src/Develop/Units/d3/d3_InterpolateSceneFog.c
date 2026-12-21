extern int d3_ActiveFogPaletteIndex;

/* SIZE 0x4 */
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
} Col;

/* SIZE 0xc */
typedef struct {
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;
	unsigned char c3;
	float f4;
	float f8;
} Pal;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Pal_1041d20 d3_ActiveFogPalette[6];
extern float d3_FogDistanceScale;

void d3_SetFog(float, float, Col);

/* ADDRESS: GOLDTL 0x004463f0 */
/* ADDRESS: GOLDDETL 0x0043de50 */
/* ADDRESS: GOLDDE 0x0044a170 */
char d3_InterpolateSceneFog(unsigned int slotA, unsigned int slotB, float t)
{
	Col col;

	if (slotA >= 6 || slotB >= 6 || !(t >= 0.0f) || !(t <= 1.0f)) {
		return 0;
	}
	col.c2 = (int) ((((Pal*) d3_ActiveFogPalette)[slotB].c2 - ((Pal*) d3_ActiveFogPalette)[slotA].c2) * t +
					((Pal*) d3_ActiveFogPalette)[slotA].c2);
	col.c1 = (int) ((((Pal*) d3_ActiveFogPalette)[slotB].c1 - ((Pal*) d3_ActiveFogPalette)[slotA].c1) * t +
					((Pal*) d3_ActiveFogPalette)[slotA].c1);
	col.c0 = (int) ((((Pal*) d3_ActiveFogPalette)[slotB].c0 - ((Pal*) d3_ActiveFogPalette)[slotA].c0) * t +
					((Pal*) d3_ActiveFogPalette)[slotA].c0);
	d3_SetFog(
		((((Pal*) d3_ActiveFogPalette)[slotB].f4 - ((Pal*) d3_ActiveFogPalette)[slotA].f4) * t +
		 ((Pal*) d3_ActiveFogPalette)[slotA].f4) *
			d3_FogDistanceScale,
		((((Pal*) d3_ActiveFogPalette)[slotB].f8 - ((Pal*) d3_ActiveFogPalette)[slotA].f8) * t +
		 ((Pal*) d3_ActiveFogPalette)[slotA].f8) *
			d3_FogDistanceScale,
		col
	);
	d3_ActiveFogPaletteIndex = slotA;
	return 1;
}
