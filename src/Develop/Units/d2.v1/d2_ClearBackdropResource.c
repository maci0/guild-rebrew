#include "Develop/Units/d2.v1/d2_gui.h"
extern int g_0067d3cc;
extern int g_007725a8;

/* ADDRESS: GOLDTL 0x00469e70 */
/* ADDRESS: GOLDDE 0x0045d790 */
void __cdecl d2_ClearBackdropResource(void)
{
    if (g_0067d3cc != -1)
        d2_SubRefcount(g_0067d3cc);
    g_0067d3cc = -1;
    g_007725a8 = 0;
}
