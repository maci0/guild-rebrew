/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern short io_ActiveInputCursorX;
/* clang-format on */
#if defined(REBREW_GOLDDETL)
#define INPUT_STATE_C_ADDR ((int) io_ActiveInputState + 0x20)
#elif defined(REBREW_GOLD)
#define INPUT_STATE_C_ADDR ((int) &io_ActiveInputCursorX + 0x20)
#else
#define INPUT_STATE_C_ADDR ((int) io_ActiveInputState + 0x20)
#endif

/* ADDRESS: GOLD 0x00410690 */
/* ADDRESS: GOLDTL 0x00411740 */
/* ADDRESS: GOLDDETL 0x004103a0 */
/* ADDRESS: GOLDDE 0x00410690 */
void io_ClearMouseAndKeyState(void)
{
	*(int*) ((char*) &io_RightButtonReleased + 12) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 12) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 12) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 0) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 0) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 0) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 4) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 4) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 4) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 8) = 0;
	*(int*) ((char*) &io_PolledRightButtonReleased + 8) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 8) = 0;
}
