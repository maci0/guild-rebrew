extern int main_MessageFilterMask;
extern char g_77df20[];

int sprintf(char*, const char*, ...);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

/* ADDRESS: GOLDDETL 0x00563c30 */
/* ADDRESS: GOLDDE 0x00575600 */
void io_SaveMessageFilterMask(void)
{
	char buf[12];

	sprintf(buf, "%d", main_MessageFilterMask);
	WritePrivateProfileStringA("Game", "message_filter_mask", buf, g_77df20);
}
