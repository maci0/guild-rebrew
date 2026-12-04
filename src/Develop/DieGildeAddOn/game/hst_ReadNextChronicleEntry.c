#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_67fca4;
extern unsigned char hst_HistoryTextActive;
int __cdecl hst_ParseDate(int, int, int*, int);
int __cdecl hst_ParseTextPasses(char*, int, int);

#if defined(REBREW_GOLD)
extern int hst_HistoryTextCursor;
#define g_67fca8 hst_HistoryTextCursor
extern int hst_HistoryTextSize;
#define g_67fca4 hst_HistoryTextSize
#define gm_GameTime (*(pos14_7f4c00*) &g_current_year)
#endif

/* ADDRESS: GOLDTL 0x004b3720 */
/* ADDRESS: GOLDDE 0x004a1a40 */
int __cdecl hst_ReadNextChronicleEntry(int a0, char* outputText, int a2)
{
	int pos;
	int result;
	int diff;
	int slot[4];

	pos = g_67fca8;
	do {
		if (hst_HistoryTextActive == 0) {
			return 3;
		}
		if (!hst_ParseDate(pos, 3, slot, a0)) {
			hst_HistoryTextActive = 0;
			return 4;
		}
		diff = gm_GameTime.a - slot[0];
		if (diff == 1) {
			pos = hst_ParseTextPasses(outputText, g_67fca8, a2);
			result = 1;
			if (pos == 0) {
				result = 5;
			} else if (*outputText == 0) {
				result = 6;
			}
		} else {
			if (diff <= 1) {
				result = 2;
				break;
			}
			result = 0;
		}
		pos = g_67fca8 + 3;
		g_67fca8 = pos;
		if (g_67fca4 < pos) {
			hst_HistoryTextActive = 0;
		}
	} while (result == 0 || result == 6 || result == 5);
	return result;
}
