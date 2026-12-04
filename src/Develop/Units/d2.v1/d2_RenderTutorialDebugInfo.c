

extern int* d2_TutorialState;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_TutorialExecStateNames[];
extern char* d2_TutorialAnimStateNames[];
extern char str_Tutorial_Framework_is_not_running[];
extern char str_Cur_exec_state_s_A[];
extern char str_Cur_exec_goal_state_s_A[];
extern char str_Cur_anim_i_A[];
extern char str_Cur_anim_state_s_A[];
extern char str_Cur_anim_start_time_i_A[];
extern char str_Cur_anim_obj_i_A[];

int __cdecl io_AppendText(char*, ...);

void __cdecl d2_RenderTutorialDebugInfo(void)
{
	if (d2_TutorialActive == 0) {
		io_AppendText(str_Tutorial_Framework_is_not_running);
		return;
	}
	io_AppendText(str_Cur_exec_state_s_A, d2_TutorialExecStateNames[d2_TutorialState[0]]);
	io_AppendText(str_Cur_exec_goal_state_s_A, d2_TutorialExecStateNames[d2_TutorialState[1]]);
	io_AppendText(str_Cur_anim_i_A, d2_TutorialState[21]);
	io_AppendText(str_Cur_anim_state_s_A, d2_TutorialAnimStateNames[d2_TutorialState[22]]);
	io_AppendText(str_Cur_anim_start_time_i_A, d2_TutorialState[23]);
	io_AppendText(str_Cur_anim_obj_i_A, d2_TutorialState[24]);
}
