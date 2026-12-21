#include "Develop/Units/d2.v1/text_log_record.h"

extern int lb_ChatLogCount;
extern int d2_ChatLogReadCursor;
extern int lb_ChatLogWriteIndex;
extern TEXT_LOG_RECORD lb_ChatLogRecords[15];

/* ADDRESS: GOLDDETL 0x004bb7e0 */
/* ADDRESS: GOLDDE 0x004cd480 */
char* d2_GetCurrentTextLogRecord(void)
{
	if (lb_ChatLogCount != 0) {
		d2_ChatLogReadCursor = lb_ChatLogWriteIndex - lb_ChatLogCount;
		if (d2_ChatLogReadCursor < 0) {
			d2_ChatLogReadCursor = lb_ChatLogWriteIndex + 1;
		}
		return (char*) lb_ChatLogRecords + d2_ChatLogReadCursor * 0x6c;
	}
	return 0;
}
