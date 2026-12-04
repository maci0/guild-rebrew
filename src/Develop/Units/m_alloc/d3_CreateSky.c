#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d3/d3_sky_record.h"
void* __cdecl m_alloc(int size, char* tag);
void __cdecl d3_CreateSkyDomeBuffers(char* p);
void __cdecl d3_ResetSkyDomeNormals(char* p, int a);

/* ADDRESS: GOLDTL 0x00459ae0 */
/* ADDRESS: GOLDDE 0x0044f2a0 */
char* __cdecl d3_CreateSky(int a, int b, int c)
{
	D3_SKY_RECORD* p;

	p = m_alloc(0x390, "d3_sky:Create");
	if (p != 0) {
		p->f_8 = -1;
		p->f_24 = 0;
		p->f_18 = a;
		p->f_28 = gm_GameTicks;
		p->f_2c = 0;
		p->f_1c = b;
		p->f_20 = c;
		d3_CreateSkyDomeBuffers((char *) p);
		d3_ResetSkyDomeNormals((char *) p, 1);
	}
	return (char *) p;
}
