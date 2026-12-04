


#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_random_text_tag[];
extern char str_txt_ParseRandomText_Syntax_error[];
int __cdecl strncmp(const char* a, const char* b, unsigned int n);
#include "Develop/Units/Error/error_message.h"

/* ADDRESS: GOLDDE 0x00425c40 */
void __cdecl txt_ParseRandomText(char* s)
{
	int kind;

	if (strncmp(s, str_random_text_tag, 2) == 0) {
		int v = s[2] - '1';
		if (v >= 0 && v <= 9) {
			kind = v + 9;
		} else {
			ReportClientMessage(str_txt_ParseRandomText_Syntax_error);
		}
	}
	txt_EntryVariantKinds[txt_EntryCount] = kind;
}
