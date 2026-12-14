#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"
void d3_ResetSkyDomeVertices(char *sky, char flags);
extern volatile int gm_GameTicks;

/* ADDRESS: GOLD 0x0045da20 */
int *d3_CreateSky(float a, float b, float c)
{
    char *p = m_alloc(0xacc, "d3_sky:Create");
    if (p) {
        *(int *)(p + 0xaa4) = -1;
        *(int *)(p + 0xac0) = 0;
        *(float *)(p + 0xab4) = a;
        *(unsigned int *)(p + 0xac4) = *(unsigned int *) &gm_GameTicks;
        *(int *)(p + 0xac8) = 0;
        *(float *)(p + 0xab8) = b;
        *(float *)(p + 0xabc) = c;
        d3_ResetSkyDomeVertices(p, 1);
    }
    return (int*) p;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d3/d3_sky_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void d3_CreateSkyDomeBuffers(char* p);
void d3_ResetSkyDomeNormals(char* p, int a);

/* ADDRESS: GOLDTL 0x00459ae0 */
/* ADDRESS: GOLDDE 0x0044f2a0 */
char* d3_CreateSky(int a, int b, int c)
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
#endif
