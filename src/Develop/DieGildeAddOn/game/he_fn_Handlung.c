#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/client_types.h"
extern HE_ACTION* he_HandlungSearchCursor;
#include "Develop/DieGildeAddOn/game/game_data.h"

void ReportMessage(const char* msg);

/* ADDRESS: GOLDTL 0x005462a0 */
/* ADDRESS: GOLDDETL 0x0052c920 */
/* ADDRESS: GOLDDE 0x0053e300 */
HE_ACTION* he_fn_Handlung(void)
{
	char matched = 0;
	HE_ACTION* base = 0;

	if (he_LastEventSlot >= 0 && he_LastEventSlot < 0x400) {
		base = (HE_ACTION*) ((char*) he_ActionSlots + he_LastEventSlot * sizeof(HE_ACTION));
	}
	else {
		ReportMessage("he_fn_Handlung(): invalid Handlungen_LAST");
	}
	if (!he_HandlungSearchCursor || he_HandlungSearchCursor == base || he_HandlungSearchCursor > base) {
		return 0;
	}
	if (he_HandlungSearchInitFlag) {
		he_HandlungSearchInitFlag = 0;
	}
	else {
		he_HandlungSearchCursor++;
	}
	while (1) {
		if (he_HandlungSearchCursor->kind != 0) {
			if (he_HandlungFilterKind[0] != 0xff) {
				if (he_HandlungSearchCursor->kind == he_HandlungFilterKind[0]) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
			if (he_HandlungFilterId != -1) {
				if (*(int*) ((char*) he_HandlungSearchCursor + 4) == he_HandlungFilterId) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
			if (he_HandlungFilterHouse != 0xffff) {
				if (*(unsigned short*) ((char*) he_HandlungSearchCursor + 8) == he_HandlungFilterHouse) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
			if (he_HandlungFilterTarget != -1) {
				if (*(int*) ((char*) he_HandlungSearchCursor + 0x10) == he_HandlungFilterTarget) {
					matched = 1;
				}
				else {
					matched = 0;
					goto next;
				}
			}
		}
		if (matched) {
			break;
		}
	next:
		if (he_HandlungSearchCursor >= base) {
			he_HandlungSearchCursor = 0;
			break;
		}
		he_HandlungSearchCursor++;
	}
	return he_HandlungSearchCursor;
}
