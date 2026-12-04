#include "Develop/DieGildeAddOn/game/game_data.h"
extern int hst_HistoryTextCursor;
extern int hst_HistoryTextSize;
extern unsigned char hst_HistoryTextActive;
extern int gm_GameTime;
extern int g_current_year;

int hst_ParseDate(int pos, int n, int* out, int a1);
void hst_ParseText_Real(char* out, int pos);

#if defined(REBREW_GOLD)
#define gm_GameTime gm_CurrentYear
#endif

/* ADDRESS: GOLDTL 0x004b33c0 */
/* ADDRESS: GOLDDE 0x004a16e0 */
int hst_ReadDueText(int a0, char* textOut)
{
	int v5;
	int v4[4];
	int diff;

	do {
		if (hst_HistoryTextActive == 0)
			goto inactive;
		if (hst_ParseDate(hst_HistoryTextCursor, 3, v4, a0) == 0)
			goto parse_err;
		diff = gm_GameTime - v4[0];
		if (diff == 1) {
			v5 = 1;
			hst_ParseText_Real(textOut, hst_HistoryTextCursor + 1);
			if (*textOut == 0)
				v5 = 6;
		} else {
			if (diff <= 1) {
				v5 = 2;
				return v5;
			}
			v5 = 0;
		}
		hst_HistoryTextCursor += 3;
		if (hst_HistoryTextSize < hst_HistoryTextCursor)
			hst_HistoryTextActive = 0;
	} while (v5 == 0 || v5 == 6);
	return v5;
inactive:
	return 3;
parse_err:
	hst_HistoryTextActive = 0;
	return 4;
}
