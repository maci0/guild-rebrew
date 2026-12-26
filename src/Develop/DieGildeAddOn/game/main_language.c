#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

static const char main_LanguageNames[5][64] = {"GERMAN", "ENGLISH", "FRENCH", "ITALIAN", "SPANISH"};

int main_LanguageId = 65535;

/* clang-format on */

/* ADDRESS: GOLDDETL 0x005072b0 */
/* ADDRESS: GOLDDE 0x00519010 */
/* ADDRESS: GOLD 0x00519040 */
/* ADDRESS: GOLDTL 0x0051dfe0 */
int main_SetLanguageByName(char* s)
{
	char buf[64];
	int i;

	strcpy(buf, s);
	strupr(buf);
	main_LanguageId = 0xffff;
	for (i = 0; i < 5; i++) {
		if (strcmp(main_LanguageNames[i], buf) == 0) {
			main_LanguageId = i;
			return i;
		}
	}
	return 0xffff;
}

/* ADDRESS: GOLDTL 0x0051e070 */
/* ADDRESS: GOLDDETL 0x00507340 */
/* ADDRESS: GOLD 0x005190d0 */
/* ADDRESS: GOLDDE 0x005190a0 */
int main_GetLanguage(void)
{
	return main_LanguageId;
}
