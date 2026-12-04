

extern int (__stdcall *imp_SystemParametersInfoA)(int, void*, int, int);

/* ADDRESS: GOLDDE 0x0051fed0 */
/* ADDRESS: GOLD 0x00531be0 */
int __cdecl main_SetScreensaverActive(void* p)
{
	return imp_SystemParametersInfoA(0x11, p, 0, 2);
}
