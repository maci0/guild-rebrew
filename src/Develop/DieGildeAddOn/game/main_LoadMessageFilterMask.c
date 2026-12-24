#include <string.h>
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);
extern char main_MessageFilterIniPath[256];
extern int main_MessageFilterMask;

#pragma intrinsic(strcpy)

/* ADDRESS: GOLDDETL 0x00563bf0 */
/* ADDRESS: GOLD 0x00575880 */
/* ADDRESS: GOLDDE 0x005755c0 */
void main_LoadMessageFilterMask(char* text)
{
	strcpy(main_MessageFilterIniPath, text);
	main_MessageFilterMask = GetPrivateProfileIntA("Game", "message_filter_mask", 0, main_MessageFilterIniPath);
}
