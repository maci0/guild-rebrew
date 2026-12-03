#include "Develop/DieGildeAddOn/game/evt_script_record.h"
EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(int id);
extern int __cdecl fcn_00429ab0(char *, int, int);
extern char * evt_CurrentScript;
/* ADDRESS: GOLD 0x0040b680 */
char *__cdecl fcn_0040b680(int *name, int *value)
{
    EVT_SCRIPT_RECORD* p;
    p = evt_LoadGfxScript(*name);
    if (!p)
        return 0;
    p->f_104 = *(int *)(evt_CurrentScript + 0x104);
    p->f_c8c = *(int *)(evt_CurrentScript + 0xc8c);
    p->f_c90 = *(int *)(evt_CurrentScript + 0xc90);
    fcn_00429ab0((char *) p, 1, *value);
    return (char *) p;
}
