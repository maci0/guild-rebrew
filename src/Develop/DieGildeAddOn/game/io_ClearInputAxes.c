#include "Develop/DieGildeAddOn/game/game_data.h"
extern int io_SwapMouseButtonsFlag;
extern int io_LeftButtonClicked;
extern int io_LeftButtonHeld;
extern int io_LeftButtonPressed;
extern int io_RightButtonHeld;
extern int io_RightButtonPressed;
extern int io_PolledLeftButtonClicked;
extern int io_PolledLeftButtonHeld;
extern int io_PolledLeftButtonPressed;
extern int io_PolledRightButtonHeld;
extern int io_PolledRightButtonPressed;
/* ADDRESS: GOLD 0x004115b0 */
void io_ClearInputAxes(unsigned char flags)
{
    if (io_SwapMouseButtonsFlag) {
        if (flags & 1) {
            io_RightButtonPressed = 0;
            io_PolledRightButtonPressed = 0;
        }
        if (flags & 2) {
            io_RightButtonReleased = 0;
            io_PolledRightButtonReleased = 0;
        }
        if (flags & 4) {
            io_RightButtonHeld = 0;
            io_PolledRightButtonHeld = 0;
        }
        if (flags & 8) {
            io_LeftButtonPressed = 0;
            io_PolledLeftButtonPressed = 0;
        }
        if (flags & 16) {
            io_LeftButtonClicked = 0;
            io_PolledLeftButtonClicked = 0;
        }
        if (flags & 32) {
            io_LeftButtonHeld = 0;
            io_PolledLeftButtonHeld = 0;
        }
    } else {
        if (flags & 1) {
            io_LeftButtonPressed = 0;
            io_PolledLeftButtonPressed = 0;
        }
        if (flags & 2) {
            io_LeftButtonClicked = 0;
            io_PolledLeftButtonClicked = 0;
        }
        if (flags & 4) {
            io_LeftButtonHeld = 0;
            io_PolledLeftButtonHeld = 0;
        }
        if (flags & 8) {
            io_RightButtonPressed = 0;
            io_PolledRightButtonPressed = 0;
        }
        if (flags & 16) {
            io_RightButtonReleased = 0;
            io_PolledRightButtonReleased = 0;
        }
        if (flags & 32) {
            io_RightButtonHeld = 0;
            io_PolledRightButtonHeld = 0;
        }
    }
}
