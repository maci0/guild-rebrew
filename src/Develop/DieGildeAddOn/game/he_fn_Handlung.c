#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/client_types.h"
extern HE_ACTION* he_HandlungSearchCursor;
extern char he_HandlungSearchInitFlag;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_he_fn_Handlung_invalid_Handlungen_LAST[42];
extern unsigned char he_HandlungFilterKind[4];
extern int he_HandlungFilterId;
extern unsigned short he_HandlungFilterHouse;
extern int he_HandlungFilterTarget;

void ReportClientMessage(const char* msg);

/* ADDRESS: GOLDTL 0x005462a0 */
/* ADDRESS: GOLDDETL 0x0052c920 */
HE_ACTION* he_fn_Handlung(void)
{
	unsigned char _mk_86 = 0xff;
	char _pad_99[8];
	int _cond_325;
	short _dummy_77;
	HE_ACTION* base;
	register char matched;
	unsigned char kind;
	HE_ACTION* e;
	int id;
	register unsigned short house;
	int target;

	matched ^= matched;
	base = 0;
	if (0) {
	}
	e = he_HandlungSearchCursor;
	if (((he_LastEventSlot) >= 0) && ((he_LastEventSlot) < 0x400)) {
		base = (HE_ACTION*) ((char*) he_ActionSlots + (he_LastEventSlot) * sizeof(HE_ACTION));
	}
	else {
		ReportClientMessage((const char*) str_he_fn_Handlung_invalid_Handlungen_LAST);
	}
	if ((!e || e == base) || ((unsigned int) e > base)) {
		return 0;
	}
	if (he_HandlungSearchInitFlag != 0) {
		he_HandlungSearchInitFlag = 0;
	}
	else {
		e++;
		he_HandlungSearchCursor = e;
	}
	kind = *(he_HandlungFilterKind + 0);
	id = he_HandlungFilterId;
	house = he_HandlungFilterHouse;
	target = he_HandlungFilterTarget;
	for (;;) {
		if (e->kind != 0) {
			if ((kind != 0xff) && (e->kind != kind)) {
				goto nomatch;
			}
			if (id != -1) {
				if (*(int*) ((char*) e + 4) != id) {
					goto nomatch;
				}
				matched = 1;
			}
			if (house != 0xffff) {
				if (*(unsigned short*) ((char*) e + 8) != house) {
					goto nomatch;
				}
				matched = 1;
			}
			if (target != -1) {
				if (!(*(int*) ((char*) e + 0x10) == target)) {
					goto nomatch;
				}
				else {
					break;
				}
			}
		}
		if (matched) {
			break;
		}
		goto next;
	nomatch:
		matched = 0;
	next:
		if ((unsigned int) e >= (unsigned int) base) {
			e = 0;
			he_HandlungSearchCursor = e;
			break;
		}
		e++;
		he_HandlungSearchCursor = e;
	}
	return e;
}
