/* Import-thunk forwarder. */
__declspec(dllimport) long __stdcall RegCloseKey(int);

/* ADDRESS: GOLD 0x00410430 */
/* ADDRESS: GOLDDE 0x00410430 */
/* ADDRESS: GOLDTL 0x00411340 */
/* ADDRESS: GOLDDETL 0x00410140 */
void io_CloseRegistryKey(int value)
{
	RegCloseKey(value);
}
