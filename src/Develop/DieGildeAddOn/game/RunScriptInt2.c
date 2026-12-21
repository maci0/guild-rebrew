/* clang-format off */
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
/* clang-format on */
extern char* evt_CurrentScript;
EVT_SCRIPT_RECORD* evt_LoadGfxScript(int id);
void evt_CallScriptFunction(char* o, int n, ...);

/* ADDRESS: GOLDDETL 0x0040b3b0 */
/* ADDRESS: GOLDDE 0x0040b610 */
char* RunScriptInt2(int* a, int* b, int* c)
{
	EVT_SCRIPT_RECORD* o;

	o = evt_LoadGfxScript(*a);
	if (o == 0) {
		return 0;
	}
	o->f_104 = *(int*) (evt_CurrentScript + 0x104);
	o->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	o->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) o, 2, *b, *c);
	return (char*) o;
}
