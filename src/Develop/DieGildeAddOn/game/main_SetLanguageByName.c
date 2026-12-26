#include "Develop/DieGildeAddOn/game/game_data.h"
static const char main_LanguageNames[5][64] = {"GERMAN", "ENGLISH", "FRENCH", "ITALIAN", "SPANISH"};

/* clang-format off */
#include <string.h>
/* clang-format on */

/* ADDRESS: GOLDDETL 0x005072b0 */
/* ADDRESS: GOLDDE 0x00519010 */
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
