/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
/* clang-format on */
extern int evt_ReturnValue;

int evt_EvaluateExpression(int);
void evt_RequestScriptExit(int);

/* ADDRESS: GOLDDETL 0x00421f90 */
/* ADDRESS: GOLDDE 0x00428ca0 */
void evt_ReturnFromFunction(void)
{
	int x;

	x = evt_EvaluateExpression(0);
	if (evt_PopCallFrame((struct script_427b40*) (*(int*) &evt_CurrentScript)) == 0) {
		evt_RequestScriptExit((*(int*) &evt_CurrentScript));
	}
	evt_ReturnValue = x;
}
