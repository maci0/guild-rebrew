#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char *err_TraceStackEnd;


/* ADDRESS: GOLDTL 0x0042e120 */
void __cdecl PushErrorContext(char *msg, char *module, int line)
{
    if (err_TraceStackTop >= err_TraceStackEnd) {
        __asm { int 3 }
        return;
    }
    *(int *)(err_TraceStackTop + 0x70) = line;
    strncpy(err_TraceStackTop + 0xe, msg, 0x2f);
    strncpy(err_TraceStackTop + 0x3e, module, 0x2f);
    err_TraceStackTop = err_TraceStackTop + 0x84;
}
