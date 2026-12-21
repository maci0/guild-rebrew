#include "Develop/Units/d2.v1/text_log_record.h"
#include "Develop/Units/d3/d3_object.h"

#include <stdio.h>
#include <string.h>

extern TEXT_LOG_RECORD lb_ChatLogRecords[15];
extern int lb_ChatLogWriteIndex;
extern int lb_ChatLogCount;

/* ADDRESS: GOLD 0x004cd3c0 */
/* ADDRESS: GOLDTL 0x004cdf40 */
/* ADDRESS: GOLDDETL 0x004bb720 */
/* ADDRESS: GOLDDE 0x004cd3c0 */
void lb_AppendChatLog(int a, int b, char* s)
{
	char* r;

	r = d3_GetSceneEntry(a);
	if (r != 0) {
		sprintf(lb_ChatLogRecords[lb_ChatLogWriteIndex].text, "%s %s", r + 0x12, r + 0x22);
	}
	else {
		strcpy(lb_ChatLogRecords[lb_ChatLogWriteIndex].text, "???????");
	}
	lb_ChatLogRecords[lb_ChatLogWriteIndex].scene_entry_id = a;
	lb_ChatLogRecords[lb_ChatLogWriteIndex].b = b;
	strcpy(lb_ChatLogRecords[lb_ChatLogWriteIndex].name, s);
	lb_ChatLogWriteIndex++;
	if (lb_ChatLogWriteIndex >= 15) {
		lb_ChatLogWriteIndex = 0;
	}
	if (lb_ChatLogCount < 15) {
		lb_ChatLogCount++;
	}
}
