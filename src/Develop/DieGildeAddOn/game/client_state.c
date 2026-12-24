__declspec(dllimport) void __stdcall SetCursorPos(int, int);
/* clang-format off */
extern int io_ActiveInputState[];
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Mouse and network input of one frame. */
typedef struct {
	short cursor[3];
	short sync_position[3];
	int left_clicked;
	int left_held;
	int left_double_clicked;
	int left_pressed;
	int left_drag_lock;
	int right_released;
	int right_held;
	int middle_held;
	int right_pressed;
	int sync_state[4];
	int wheel_up;
	int wheel_down;
	int pending;
} IO_INPUT_STATE;
extern IO_INPUT_STATE io_QueuedInputStates[32];

struct IO_CURSOR_STATE {
	int v[0x13];
};

/* ADDRESS: GOLD 0x004113f0 */
/* ADDRESS: GOLDTL 0x004125c0 */
/* ADDRESS: GOLDDETL 0x00411110 */
/* ADDRESS: GOLDDE 0x004113f0 */
void io_SetMouseCursorPos(int x, int y)
{
	((short*) io_PolledCursorState)[0] = x;
	((short*) io_PolledCursorState)[1] = y;
	((short*) io_ActiveInputState)[0] = x;
	((short*) io_ActiveInputState)[1] = y;
	(&io_ActiveCursorX)[0] = x;
	(&io_ActiveCursorX)[1] = y;
	if (CursorOsBypass == 0) {
		SetCursorPos(x, y);
	}
}

/* Resets the camera to its saved start state and reapplies it. */
/* ADDRESS: GOLDTL 0x00412610 */
void io_ResetInputToCursor(void)
{
	io_PollMouseInput();
	(*(struct IO_CURSOR_STATE*) &io_ActiveCursorX) = (*(struct IO_CURSOR_STATE*) io_PolledCursorState);
	io_PollKeyboardInput();
}

/* ADDRESS: GOLDTL 0x00412630 */
/* ADDRESS: GOLDDETL 0x00411160 */
/* ADDRESS: GOLDDE 0x00411440 */
void io_PopQueuedInputState(void)
{
	int i;

	if (CursorOsBypass != 0) {
		((IO_INPUT_STATE*) &io_ActiveCursorX)->cursor[0] = ((short*) io_PolledCursorState)[0];
		((IO_INPUT_STATE*) &io_ActiveCursorX)->cursor[1] = ((short*) io_PolledCursorState)[1];
		((IO_INPUT_STATE*) &io_ActiveCursorX)->cursor[2] = ((short*) io_PolledCursorState)[2];
	}
	i = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->left_clicked = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->left_pressed = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->right_released = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->right_pressed = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[0] = 0;
	((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[3] = 0;
	for (; i < 32; i++) {
		if (io_QueuedInputStates[i].pending != 0) {
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_clicked = io_QueuedInputStates[i].left_clicked;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_held = io_QueuedInputStates[i].left_held;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_double_clicked = io_QueuedInputStates[i].left_double_clicked;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_pressed = io_QueuedInputStates[i].left_pressed;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->left_drag_lock = io_QueuedInputStates[i].left_drag_lock;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->right_released = io_QueuedInputStates[i].right_released;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->right_held = io_QueuedInputStates[i].right_held;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->middle_held = io_QueuedInputStates[i].middle_held;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->right_pressed = io_QueuedInputStates[i].right_pressed;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[0] = io_QueuedInputStates[i].sync_state[0];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[1] = io_QueuedInputStates[i].sync_state[1];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[2] = io_QueuedInputStates[i].sync_state[2];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_state[3] = io_QueuedInputStates[i].sync_state[3];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->wheel_down = io_QueuedInputStates[i].wheel_down;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->wheel_up = io_QueuedInputStates[i].wheel_up;
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_position[0] = io_QueuedInputStates[i].sync_position[0];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_position[1] = io_QueuedInputStates[i].sync_position[1];
			((IO_INPUT_STATE*) &io_ActiveCursorX)->sync_position[2] = io_QueuedInputStates[i].sync_position[2];
			io_QueuedInputStates[i].pending = 0;
			io_PollKeyboardInput();
			return;
		}
	}
	io_PollKeyboardInput();
}
