#include "Develop/DieGildeAddOn/game/client_script_runtime.h"

/* ADDRESS: GOLDTL 0x0042a020 */
int __cdecl evt_GetLoadAndRunGfxScriptFunc(void)
{
    return (int) evt_LoadAndRunGfxScript;
}
