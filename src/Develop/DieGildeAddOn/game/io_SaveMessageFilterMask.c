


extern int main_MessageFilterMask;
extern char g_77df20[];

int __cdecl sprintf(char*, const char*, ...);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

/* ADDRESS: GOLDDE 0x00563c30 */
void __cdecl io_SaveMessageFilterMask(void)
{
	char buf[12];

	sprintf(buf, "%d", main_MessageFilterMask);
	WritePrivateProfileStringA("Game", "message_filter_mask", buf, g_77df20);
}
