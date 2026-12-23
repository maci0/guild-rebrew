__declspec(dllimport) int __stdcall SystemParametersInfoA(int, void*, int, int);

/* ADDRESS: GOLDDETL 0x0051fed0 */
/* ADDRESS: GOLD 0x00531be0 */
/* ADDRESS: GOLDDE 0x00531b80 */
int main_SetScreensaverActive(void* p)
{
	return SystemParametersInfoA(0x11, p, 0, 2);
}
