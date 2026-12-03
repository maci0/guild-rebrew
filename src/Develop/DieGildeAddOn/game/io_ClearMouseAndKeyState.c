extern int io_RightButtonReleased;
#if defined(REBREW_GOLDDE)
#define INPUT_STATE_B_ADDR 0x1474820
#define INPUT_STATE_C_ADDR 0x1473840
#elif defined(REBREW_GOLD)
#define INPUT_STATE_B_ADDR 0x14683e0
#define INPUT_STATE_C_ADDR 0x1467400
#else
#define INPUT_STATE_B_ADDR 0x14cf920
#define INPUT_STATE_C_ADDR 0x14ce940
#endif


/* ADDRESS: GOLD 0x00410690 */
/* ADDRESS: GOLDTL 0x00411740 */
/* ADDRESS: GOLDDE 0x004103a0 */
void __cdecl io_ClearMouseAndKeyState(void)
{
	*(int*) ((char*) &io_RightButtonReleased + 12) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 12) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 12) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 0) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 0) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 0) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 4) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 4) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 4) = 0;
	*(int*) ((char*) &io_RightButtonReleased + 8) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 8) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 8) = 0;
}
