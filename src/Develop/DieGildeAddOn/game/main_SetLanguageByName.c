extern int main_LanguageId;
extern char str_GERMAN[5][64];




#include <string.h>

/* ADDRESS: GOLDDE 0x005072b0 */
int __cdecl main_SetLanguageByName(char* s)
{
	char buf[64];
	int i;

	strcpy(buf, s);
	_strupr(buf);
	main_LanguageId = 0xffff;
	for (i = 0; i < 5; i++) {
		if (strcmp(str_GERMAN[i], buf) == 0) {
			main_LanguageId = i;
			return i;
		}
	}
	return 0xffff;
}
