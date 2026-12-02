


#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_67998c[];
extern char g_679964[];
int __cdecl strncmp(const char* a, const char* b, unsigned int n);
#include "Develop/Units/Error/error_message.h"

/* ADDRESS: GOLDDE 0x00425c40 */
void __cdecl txt_ParseRandomText(char* s)
{
	int kind;

	if (strncmp(s, g_67998c, 2) == 0) {
		int v = s[2] - '1';
		if (v >= 0 && v <= 9) {
			kind = v + 9;
		} else {
			ReportClientMessage(g_679964);
		}
	}
	g_11bb000[txt_EntryCount] = kind;
}
