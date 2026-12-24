#ifdef REBREW_GOLD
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
#else
extern int d2_EntityStatusPopupWinIds[0x20];

void d2_CloseWindow(int);

/* ADDRESS: GOLDDETL 0x004bcf60 */
void d2_CloseAllEntityStatusPopups(void)
{
	int a;
	int v;

	for (a = (int) &d2_EntityStatusPopupWinIds; a < ((int) &d2_EntityStatusPopupWinIds + 0x80); a += 4) {
		v = *(int*) a;
		if (v != -1) {
			d2_CloseWindow(v);
			*(int*) a = -1;
		}
	}
}
#endif
