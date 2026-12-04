#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
extern int evt_ReturnValue;
extern int evt_ReturnValue;



extern char* evt_CurrentScript;

int evt_EvaluateExpression(int);
void evt_RequestScriptExit(int);

/* ADDRESS: GOLDDE 0x00421f90 */
void evt_ReturnFromFunction(void)
{
	int x;

	x = evt_EvaluateExpression(0);
	if (evt_PopCallFrame((*(int*)&evt_CurrentScript)) == 0) {
		evt_RequestScriptExit((*(int*)&evt_CurrentScript));
	}
	evt_ReturnValue = x;
}
