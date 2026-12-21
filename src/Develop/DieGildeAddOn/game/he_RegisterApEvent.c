#include "Develop/Units/Error/error_message.h"
#include "he_tables.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0052d4e0 */
/* ADDRESS: GOLDDE 0x0053eec0 */
HE_AP_EVENT* he_RegisterApEvent(int a, char* name, int b, int c)
{
	int i;
	HE_AP_EVENT* r;

	for (i = 0; i < 256; i++) {
		if (he_ApEvents[i].health_delta == 0 && he_ApEvents[i].currency_delta == 0 && he_ApEvents[i].name[0] == 0) {
			break;
		}
	}
	if (i >= 256) {
		ReportClientMessage("he_RegisterApEvent(): Too many ApEvents...");
		return 0;
	}
	r = &he_ApEvents[i];
	r->subject_slot_index = a;
	r->health_delta = b;
	r->currency_delta = c;
	r->lifetime = 2;
	strncpy(r->name, name, 0x3f);
	return r;
}
