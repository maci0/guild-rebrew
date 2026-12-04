#include "Develop/Units/m_alloc/m_alloc.h"
void d3_ResetSkyDomeVertices(char *sky, char flags);
extern int gm_GameTicks;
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
