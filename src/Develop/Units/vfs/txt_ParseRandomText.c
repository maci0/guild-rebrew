/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_random_text_tag[];
extern char str_txt_ParseRandomText_Syntax_error[];
int strncmp(const char* a, const char* b, unsigned int n);
/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00425c40 */
/* ADDRESS: GOLDDE 0x0042c950 */
void txt_ParseRandomText(char* s)
{
	int kind;

	if (strncmp(s, str_random_text_tag, 2) == 0) {
		int v = s[2] - '1';
		if (v >= 0 && v <= 9) {
			kind = v + 9;
		}
		else {
			ReportClientMessage(str_txt_ParseRandomText_Syntax_error);
		}
	}
	txt_EntryVariantKinds[txt_EntryCount] = kind;
}
