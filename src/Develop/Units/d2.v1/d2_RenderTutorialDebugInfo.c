extern int* d2_TutorialState;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_TutorialExecStateNames[];
extern char* d2_TutorialAnimStateNames[];

int io_AppendText(char*, ...);

void d2_RenderTutorialDebugInfo(void)
{
	if (d2_TutorialActive == 0) {
		io_AppendText("Tutorial Framework is not running");
		return;
	}
	io_AppendText("Cur exec state     : %s$A", d2_TutorialExecStateNames[d2_TutorialState[0]]);
	io_AppendText("Cur exec goal state: %s$A", d2_TutorialExecStateNames[d2_TutorialState[1]]);
	io_AppendText("Cur anim           : %i$A", d2_TutorialState[21]);
	io_AppendText("Cur anim state     : %s$A", d2_TutorialAnimStateNames[d2_TutorialState[22]]);
	io_AppendText("Cur anim start time: %i$A", d2_TutorialState[23]);
	io_AppendText("Cur anim obj       : %i$A", d2_TutorialState[24]);
}
