#include "Develop/Units/d2.v1/text_log_record.h"

extern int d2_ChatLogReadCursor;
extern int lb_ChatLogWriteIndex;
extern TEXT_LOG_RECORD lb_ChatLogRecords[15];

/* ADDRESS: GOLD 0x004cd4c0 */
/* ADDRESS: GOLDDETL 0x004bb820 */
/* ADDRESS: GOLDDE 0x004cd4c0 */
char* d2_NextTextLogRecord(void)
{
	int n;
	int m;

	n = d2_ChatLogReadCursor;
	m = lb_ChatLogWriteIndex;
	if (n == m) {
		return 0;
	}
	n++;
	d2_ChatLogReadCursor = n;
	if (n == m) {
		return 0;
	}
	if (n == 0xf) {
		n = 0;
		d2_ChatLogReadCursor = n;
	}
	return (char*) lb_ChatLogRecords + n * 108;
}
