extern int io_MouseSensitivityLevel; /* 0x005f3234 */

/* ADDRESS: GOLDDETL 0x00410320 */
/* ADDRESS: GOLDDE 0x00410610 */
void io_SetMouseSensitivity(int value)
{
	io_MouseSensitivityLevel = value + 0x100;
}
