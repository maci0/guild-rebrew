/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int io_SwapMouseButtonsFlag;

/* ADDRESS: GOLDDETL 0x004112d0 */
void io_ClearInputButtonFlags(unsigned char mask)
{
	if (io_SwapMouseButtonsFlag != 0) {
		if (mask & 0x1) {
			((int*) &io_ActiveCursorX)[11] = 0;
			io_PolledCursorState[11] = 0;
		}
		if (mask & 0x2) {
			((int*) &io_ActiveCursorX)[8] = 0;
			io_PolledCursorState[8] = 0;
		}
		if (mask & 0x4) {
			((int*) &io_ActiveCursorX)[9] = 0;
			io_PolledCursorState[9] = 0;
		}
		if (mask & 0x8) {
			((int*) &io_ActiveCursorX)[6] = 0;
			io_PolledCursorState[6] = 0;
		}
		if (mask & 0x10) {
			((int*) &io_ActiveCursorX)[3] = 0;
			io_PolledCursorState[3] = 0;
		}
		if (mask & 0x20) {
			((int*) &io_ActiveCursorX)[4] = 0;
			io_PolledCursorState[4] = 0;
		}
	}
	else {
		if (mask & 0x1) {
			((int*) &io_ActiveCursorX)[6] = 0;
			io_PolledCursorState[6] = 0;
		}
		if (mask & 0x2) {
			((int*) &io_ActiveCursorX)[3] = 0;
			io_PolledCursorState[3] = 0;
		}
		if (mask & 0x4) {
			((int*) &io_ActiveCursorX)[4] = 0;
			io_PolledCursorState[4] = 0;
		}
		if (mask & 0x8) {
			((int*) &io_ActiveCursorX)[11] = 0;
			io_PolledCursorState[11] = 0;
		}
		if (mask & 0x10) {
			((int*) &io_ActiveCursorX)[8] = 0;
			io_PolledCursorState[8] = 0;
		}
		if (mask & 0x20) {
			((int*) &io_ActiveCursorX)[9] = 0;
			io_PolledCursorState[9] = 0;
		}
	}
}
unsigned char _dpad_14cf736[458];
