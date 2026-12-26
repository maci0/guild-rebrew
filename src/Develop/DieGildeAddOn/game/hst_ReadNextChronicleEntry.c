#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char hst_HistoryTextActive;
int hst_ParseDate(int key, int flags, int* out, char* text);
int hst_ParseTextPasses(char*, int, int);

#if defined(REBREW_GOLD)
#define gm_GameTime (*(pos14_7f4c00*) &gm_CurrentYear)
#endif

/* ADDRESS: GOLDTL 0x004b3720 */
/* ADDRESS: GOLDDETL 0x004a1a40 */
/* ADDRESS: GOLDDE 0x004b35e0 */
int hst_ReadNextChronicleEntry(char* text, char* outputText, int parse_commandline)
{
	int pos;
	int result = 0;
	int diff;
	int slot[4];
	unsigned char active;

	pos = hst_HistoryTextCursor;
	do {
		active = hst_HistoryTextActive;
		if (active != 0 && hst_ParseDate(pos, 3, slot, text)) {
			diff = gm_GameTime.a - slot[0];
			if (diff == 1) {
				result = 1;
			}
			else if (diff <= 1) {
				result = 2;
				break;
			}
			else {
				result = 0;
			}
			if (diff == 1) {
				pos = hst_ParseTextPasses(outputText, hst_HistoryTextCursor, parse_commandline);
				if (pos == 0) {
					result = 5;
				}
			}
			if (result == 1 && *outputText == 0) {
				result = 6;
			}
			pos = hst_HistoryTextCursor + 3;
			hst_HistoryTextCursor = pos;
			if (hst_HistoryTextSize < pos) {
				hst_HistoryTextActive = 0;
			}
		}
		else if (active == 0) {
			return 3;
		}
		else {
			hst_HistoryTextActive = 0;
			return 4;
		}
	} while (result == 0 || result == 6 || result == 5);
	return result;
}
