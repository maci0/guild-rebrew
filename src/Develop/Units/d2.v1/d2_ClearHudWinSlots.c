/* d2_CloseAllEntityStatusPopups -- for slots: if(*p!=-1){ d2_CloseWindow(*p); *p=-1; }. */

#include "Develop/Units/d2.v1/text_log_record.h"
extern TEXT_LOG_RECORD lb_ChatLogRecords[15];
extern int d2_EntityStatusPopupWinIds[0x20];
int d2_CloseWindow(int);

/* ADDRESS: GOLDDE 0x004cec00 */
void d2_CloseAllEntityStatusPopups(void)
{
	int p;
	for (p = ((int) d2_EntityStatusPopupWinIds); p < ((int) lb_ChatLogRecords); p += 4) {
		if (*(int*) p != -1) {
			d2_CloseWindow(*(int*) p);
			*(int*) p = 0xffffffff;
		}
	}
}
