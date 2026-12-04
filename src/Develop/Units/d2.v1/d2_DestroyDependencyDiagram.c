#include "Develop/Units/d2.v1/d2_gui.h"

void __cdecl d2_DestroyDependencyDiagram(void)
{
    extern int g_00770af0;
    d2_FreeWindowSlot(g_00770af0);
}
