


extern int io_MouseSensitivityLevel; /* 0x005f3234 */

/* ADDRESS: GOLDDE 0x00410320 */
void __cdecl io_SetMouseSensitivity(int value)
{
    io_MouseSensitivityLevel = value + 0x100;
}

