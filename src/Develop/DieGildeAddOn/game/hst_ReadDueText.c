#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char hst_HistoryTextActive;
extern int gm_GameTime;

int hst_ParseDate(int key, int flags, int* out, char* text);
void hst_ParseText_Real(int out, int src);

#if defined(REBREW_GOLD)
#define gm_GameTime gm_CurrentYear
#endif

/* ADDRESS: GOLD 0x004b3280 */
/* ADDRESS: GOLDTL 0x004b33c0 */
/* ADDRESS: GOLDDETL 0x004a16e0 */
/* ADDRESS: GOLDDE 0x004b3280 */
int hst_ReadDueText(int date_text, char* textOut)
{
	int result;
	int parsed_date[4];
	int diff;

	do {
		if (hst_HistoryTextActive == 0) {
			goto inactive;
		}
		if (((int (*)(int pos, int flags, int* out, int date_text))
				 hst_ParseDate)(hst_HistoryTextCursor, 3, parsed_date, date_text) == 0) {
			goto parse_err;
		}
		diff = gm_GameTime - parsed_date[0];
		if (diff == 1) {
			result = 1;
			hst_ParseText_Real((int) textOut, hst_HistoryTextCursor + 1);
		}
		else {
			if (diff <= 1) {
				result = 2;
				continue;
			}
			result = 0;
		}
		if (diff == 1 && *textOut == 0) {
			result = 6;
		}
		hst_HistoryTextCursor += 3;
		if (hst_HistoryTextSize < hst_HistoryTextCursor) {
			hst_HistoryTextActive = 0;
		}
	} while (result == 0 || result == 6);
	return result;
inactive:
	return 3;
parse_err:
	hst_HistoryTextActive = 0;
	return 4;
}
