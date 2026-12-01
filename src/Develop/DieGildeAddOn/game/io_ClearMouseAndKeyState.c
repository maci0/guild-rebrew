#if defined(REBREW_GOLDDE)
#define INPUT_STATE_A_ADDR 0x14737e0
#define INPUT_STATE_B_ADDR 0x1474820
#define INPUT_STATE_C_ADDR 0x1473840
#elif defined(REBREW_GOLD)
#define INPUT_STATE_A_ADDR 0x14673a0
#define INPUT_STATE_B_ADDR 0x14683e0
#define INPUT_STATE_C_ADDR 0x1467400
#else
#define INPUT_STATE_A_ADDR 0x14ce8e0
#define INPUT_STATE_B_ADDR 0x14cf920
#define INPUT_STATE_C_ADDR 0x14ce940
#endif


/* ADDRESS: GOLD 0x00410690 */
/* ADDRESS: GOLDTL 0x00411740 */
/* ADDRESS: GOLDDE 0x004103a0 */
void __cdecl io_ClearMouseAndKeyState(void)
{
	*(int*) (INPUT_STATE_A_ADDR + 12) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 12) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 12) = 0;
	*(int*) (INPUT_STATE_A_ADDR + 0) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 0) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 0) = 0;
	*(int*) (INPUT_STATE_A_ADDR + 4) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 4) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 4) = 0;
	*(int*) (INPUT_STATE_A_ADDR + 8) = 0;
	*(int*) (INPUT_STATE_B_ADDR + 8) = 0;
	*(int*) (INPUT_STATE_C_ADDR + 8) = 0;
}
